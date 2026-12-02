#include "simulacion.h"
#include "disco.h"
#include "terminal.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <ostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <thread>

using namespace std;
using namespace std::chrono;

namespace {

constexpr size_t limiteBloquesMapaRegistro = 4096;

const char* describirFallo(ResultadoAsignacion motivo) {
    return motivo == ResultadoAsignacion::FaltaEspacio ? "falta de espacio total" : "fragmentación externa";
}

}

Simulacion::Simulacion(Disco& disco, const Configuracion& configuracion,
                       uint64_t semilla, ostream& salida, ostream* registro)
    : disco(disco), salida(salida), registro(registro),
      politica(elegirPoliticaContigua(disco.getTotalBloques())),
      generador(semilla), tamanos(configuracion.minimoBytes, configuracion.maximoBytes) {
    if (configuracion.metodo == "enlazada") {
        enlazada.emplace(disco);
    } else if (configuracion.metodo == "indexada") {
        indexada.emplace(disco);
    }

    if (esContigua()) {
        publicar(politica == PoliticaContigua::BestFit ? "Política contigua: best fit\n"
                                                      : "Política contigua: first fit\n");
        resumen.registrarFragmentacion(disco);
    } else {
        publicar("Fragmentación externa: N/A (el método puede usar bloques libres separados).\n");
        resumen.libres = disco.getBloquesLibres();
    }
    if (registro) {
        *registro << "t=0 s | Estado inicial\n";
        if (disco.getTotalBloques() <= limiteBloquesMapaRegistro) {
            disco.mostrarDisco(*registro);
        } else {
            *registro << "Mapa ASCII omitido: el disco supera " << limiteBloquesMapaRegistro
                      << " bloques.\n";
            resumen.mostrarOcupacion(*registro, disco.getTotalBloques());
        }
        registro->flush();
    }
}

bool Simulacion::esContigua() const {
    return !enlazada && !indexada;
}

void Simulacion::publicar(const string& texto) {
    salida << texto << flush;
    if (registro) {
        *registro << texto << flush;
    }
}

void Simulacion::registrarEstado() {
    if (esContigua()) {
        resumen.registrarFragmentacion(disco);
    } else {
        resumen.libres = disco.getBloquesLibres();
    }

    ostringstream estado;
    resumen.mostrarOcupacion(estado, disco.getTotalBloques());
    if (esContigua()) {
        resumen.mostrarFragmentacion(estado);
    }
    publicar(estado.str());
    if (registro && disco.getTotalBloques() <= limiteBloquesMapaRegistro) {
        disco.mostrarDisco(*registro);
        registro->flush();
    }
}

seconds Simulacion::proximoEvento() const {
    return min(proximaCreacion, proximoMantenimiento);
}

ResultadoAsignacion Simulacion::resultado() const {
    return motivo;
}

const Estadisticas& Simulacion::estadisticas() const {
    return resumen;
}

void Simulacion::avanzarHasta(seconds tiempo) {
    while (motivo == ResultadoAsignacion::Exito && proximoEvento() <= tiempo) {
        const seconds evento = proximoEvento();
        // Las creaciones tienen prioridad cuando coinciden los vencimientos.
        if (evento == proximaCreacion) {
            crearArchivo();
            proximaCreacion += seconds{2};
            if (motivo != ResultadoAsignacion::Exito) {
                ostringstream cierre;
                cierre << "Motivo de cierre: " << describirFallo(motivo) << '\n';
                resumen.mostrar(cierre, disco.getTotalBloques(), esContigua());
                publicar(cierre.str());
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

void Simulacion::crearArchivo() {
    if (resumen.creados == numeric_limits<int>::max()) {
        throw overflow_error("Se agotaron los ID de archivo.");
    }
    archivos.emplace_back(static_cast<int>(resumen.creados) + 1, tamanos(generador));
    Archivo& archivo = archivos.back();
    try {
        if (indexada) {
            motivo = indexada->asignar(archivo);
        } else if (enlazada) {
            motivo = enlazada->asignar(archivo);
        } else {
            motivo = asignarContigua(disco, archivo, politica);
        }
    } catch (...) {
        archivos.pop_back();
        throw;
    }

    ostringstream evento;
    evento << "t=" << proximaCreacion.count() << " s | ";
    if (motivo != ResultadoAsignacion::Exito) {
        evento << "No se pudo crear el archivo de " << archivo.getTamanoBytes() << " B: "
               << describirFallo(motivo) << '\n';
        archivos.pop_back();
        publicar(evento.str());
        return;
    }

    ++resumen.creados;
    const auto& bloques = archivo.getBloquesAsignados();
    evento << "Creado archivo " << archivo.getIdArchivo() << " de " << archivo.getTamanoBytes()
           << " B, bloques";
    if (indexada) {
        evento << " índice:";
        for (size_t bloque : bloques) {
            if (indexada->esBloqueIndice(bloque)) {
                evento << ' ' << bloque;
            }
        }
        evento << "; bloques de datos:";
        for (size_t bloque : bloques) {
            if (!indexada->esBloqueIndice(bloque)) {
                evento << ' ' << bloque;
            }
        }
    } else if (enlazada) {
        evento << ' ' << bloques.front();
        for (size_t indice = 1; indice < bloques.size(); indice++) {
            evento << " -> " << bloques[indice];
        }
    } else {
        evento << ' ' << bloques.front() << " a " << bloques.back();
    }
    evento << '\n';
    publicar(evento.str());
    registrarEstado();
}

size_t Simulacion::elegirArchivo() {
    return uniform_int_distribution<size_t>(0, archivos.size() - 1)(generador);
}

void Simulacion::eliminarArchivo() {
    if (archivos.empty()) {
        return;
    }
    const size_t indice = elegirArchivo();
    Archivo& archivo = archivos[indice];
    const int id = archivo.getIdArchivo();
    if (indexada) {
        indexada->liberar(archivo);
    } else if (enlazada) {
        enlazada->liberar(archivo);
    } else {
        for (size_t bloque : archivo.getBloquesAsignados()) {
            disco.liberarBloque(bloque);
        }
    }
    archivos.erase(archivos.begin() + indice);
    ++resumen.eliminados;
    ostringstream evento;
    evento << "t=" << proximoMantenimiento.count() << " s | Eliminado archivo " << id << '\n';
    publicar(evento.str());
    registrarEstado();
}

void Simulacion::accederArchivo() {
    if (archivos.empty()) {
        return;
    }
    const Archivo& archivo = archivos[elegirArchivo()];
    const uint64_t posicion = uniform_int_distribution<uint64_t>(
        0, archivo.getTamanoBytes() - 1)(generador);
    optional<AccesoBloque> acceso;
    if (indexada) {
        acceso = indexada->localizar(archivo, posicion);
    } else if (enlazada) {
        acceso = enlazada->localizar(archivo, posicion);
    } else if (auto bloque = localizarBloqueContiguo(disco, archivo, posicion)) {
        acceso = AccesoBloque{*bloque, 1};
    }
    if (acceso) {
        ++resumen.accesos;
        resumen.costoTotal += acceso->costo;
        ostringstream evento;
        evento << "t=" << proximoMantenimiento.count() << " s | Acceso a archivo "
               << archivo.getIdArchivo() << ", posición " << posicion << " B, bloque físico "
               << acceso->bloque << ", costo " << acceso->costo << '\n';
        publicar(evento.str());
    }
}

void ejecutarSimulacion(const Configuracion& configuracion, ostream& salida, ostream* registro) {
    if (configuracion.metodo == "enlazada" && configuracion.bloqueBytes != 0) {
        validarGeometriaEnlazada(configuracion.bloqueBytes, configuracion.discoBytes / configuracion.bloqueBytes);
    }
    if (configuracion.metodo == "indexada" && configuracion.bloqueBytes != 0) {
        validarGeometriaIndexada(configuracion.bloqueBytes, configuracion.discoBytes / configuracion.bloqueBytes);
    }
    Disco disco(configuracion.discoBytes, configuracion.bloqueBytes);
    Simulacion simulacion(disco, configuracion, random_device{}(), salida, registro);
    const auto inicio = steady_clock::now();
    while (simulacion.resultado() == ResultadoAsignacion::Exito) {
        this_thread::sleep_until(inicio + simulacion.proximoEvento());
        simulacion.avanzarHasta(duration_cast<seconds>(steady_clock::now() - inicio));
    }
}
