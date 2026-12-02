#include "simulacion.h"
#include "disco.h"
#include "terminal.h"

#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <thread>

using namespace std;
using namespace std::chrono;

SimulacionContigua::SimulacionContigua(Disco& disco, const Configuracion& config,
                                       uint64_t semilla, ostream& salida)
    : disco(disco), salida(salida), politica(elegirPoliticaContigua(disco.getTotalBloques())),
      generador(semilla), tamanos(config.minimoBytes, config.maximoBytes) {
    resumen.registrarFragmentacion(disco);
    salida << "Política contigua: " << (politica == PoliticaContigua::BestFit ? "best fit" : "first fit")
           << endl;
}

seconds SimulacionContigua::proximoEvento() const {
    return min(proximaCreacion, proximoMantenimiento);
}

ResultadoAsignacion SimulacionContigua::resultado() const {
    return motivo;
}

const Estadisticas& SimulacionContigua::estadisticas() const {
    return resumen;
}

void SimulacionContigua::avanzarHasta(seconds tiempo) {
    while (motivo == ResultadoAsignacion::Exito && proximoEvento() <= tiempo) {
        const seconds evento = proximoEvento();
        if (evento == proximaCreacion) {
            crearArchivo();
            proximaCreacion += seconds{2};
            if (motivo != ResultadoAsignacion::Exito) {
                resumen.mostrar(salida, disco.getTotalBloques());
                salida.flush();
                return;
            }
        }
        if (evento == proximoMantenimiento) {
            eliminarArchivo();
            accederArchivo();
            proximoMantenimiento += seconds{5};
        }
    }
}

void SimulacionContigua::crearArchivo() {
    if (resumen.creados == numeric_limits<int>::max()) {
        throw overflow_error("Se agotaron los ID de archivo.");
    }
    archivos.emplace_back(static_cast<int>(resumen.creados) + 1, tamanos(generador));
    Archivo& archivo = archivos.back();
    try {
        motivo = asignarContigua(disco, archivo, politica);
    } catch (...) {
        archivos.pop_back();
        throw;
    }

    salida << "t=" << proximaCreacion.count() << " s | ";
    if (motivo != ResultadoAsignacion::Exito) {
        salida << "No se pudo crear el archivo de " << archivo.getTamanoBytes() << " B: "
               << (motivo == ResultadoAsignacion::FaltaEspacio ? "falta de espacio total"
                                                               : "fragmentación externa")
               << endl;
        archivos.pop_back();
        return;
    }

    ++resumen.creados;
    resumen.registrarFragmentacion(disco);
    const auto& bloques = archivo.getBloquesAsignados();
    salida << "Creado archivo " << archivo.getIdArchivo() << " de " << archivo.getTamanoBytes()
           << " B, bloques " << bloques.front() << " a " << bloques.back() << endl;
}

size_t SimulacionContigua::elegirArchivo() {
    return uniform_int_distribution<size_t>(0, archivos.size() - 1)(generador);
}

void SimulacionContigua::eliminarArchivo() {
    if (archivos.empty()) {
        return;
    }
    const size_t indice = elegirArchivo();
    const Archivo& archivo = archivos[indice];
    const int id = archivo.getIdArchivo();
    for (size_t bloque : archivo.getBloquesAsignados()) {
        disco.liberarBloque(bloque);
    }
    archivos.erase(archivos.begin() + indice);
    ++resumen.eliminados;
    resumen.registrarFragmentacion(disco);
    salida << "t=" << proximoMantenimiento.count() << " s | Eliminado archivo " << id << endl;
}

void SimulacionContigua::accederArchivo() {
    if (archivos.empty()) {
        return;
    }
    const Archivo& archivo = archivos[elegirArchivo()];
    const uint64_t posicion = uniform_int_distribution<uint64_t>(
        0, archivo.getTamanoBytes() - 1)(generador);
    if (auto bloque = localizarBloqueContiguo(disco, archivo, posicion)) {
        constexpr uint64_t costo = 1;
        ++resumen.accesos;
        resumen.costoTotal += costo;
        salida << "t=" << proximoMantenimiento.count() << " s | Acceso a archivo "
               << archivo.getIdArchivo() << ", posición " << posicion << " B, bloque físico "
               << *bloque << ", costo " << costo << endl;
    }
}

void ejecutarSimulacionContigua(const Configuracion& config, ostream& salida) {
    Disco disco(config.discoBytes, config.bloqueBytes);
    SimulacionContigua simulacion(disco, config, random_device{}(), salida);
    const auto inicio = steady_clock::now();
    while (simulacion.resultado() == ResultadoAsignacion::Exito) {
        this_thread::sleep_until(inicio + simulacion.proximoEvento());
        simulacion.avanzarHasta(duration_cast<seconds>(steady_clock::now() - inicio));
    }
}
