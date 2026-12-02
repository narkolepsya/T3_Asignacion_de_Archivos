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
#include <stdexcept>
#include <thread>

using namespace std;
using namespace std::chrono;

Simulacion::Simulacion(Disco& disco, const Configuracion& configuracion,
                       uint64_t semilla, ostream& salida)
    : disco(disco), salida(salida), politica(elegirPoliticaContigua(disco.getTotalBloques())),
      generador(semilla), tamanos(configuracion.minimoBytes, configuracion.maximoBytes) {
    resumen.registrarFragmentacion(disco);
    if (configuracion.metodo == "enlazada") {
        enlazada.emplace(disco);
        return;
    }
    if (configuracion.metodo == "indexada") {
        indexada.emplace(disco);
        return;
    }
    salida << "Política contigua: " << (politica == PoliticaContigua::BestFit ? "best fit" : "first fit")
           << endl;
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
           << " B, bloques";
    if (indexada) {
        salida << " índice:";
        for (size_t bloque : bloques) {
            if (indexada->esBloqueIndice(bloque)) {
                salida << ' ' << bloque;
            }
        }
        salida << "; bloques de datos:";
        for (size_t bloque : bloques) {
            if (!indexada->esBloqueIndice(bloque)) {
                salida << ' ' << bloque;
            }
        }
    } else if (enlazada) {
        salida << ' ' << bloques.front();
        for (size_t indice = 1; indice < bloques.size(); indice++) {
            salida << " -> " << bloques[indice];
        }
    } else {
        salida << ' ' << bloques.front() << " a " << bloques.back();
    }
    salida << endl;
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
    resumen.registrarFragmentacion(disco);
    salida << "t=" << proximoMantenimiento.count() << " s | Eliminado archivo " << id << endl;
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
        salida << "t=" << proximoMantenimiento.count() << " s | Acceso a archivo "
               << archivo.getIdArchivo() << ", posición " << posicion << " B, bloque físico "
               << acceso->bloque << ", costo " << acceso->costo << endl;
    }
}

void ejecutarSimulacion(const Configuracion& configuracion, ostream& salida) {
    if (configuracion.metodo == "enlazada" && configuracion.bloqueBytes != 0) {
        validarGeometriaEnlazada(configuracion.bloqueBytes, configuracion.discoBytes / configuracion.bloqueBytes);
    }
    if (configuracion.metodo == "indexada" && configuracion.bloqueBytes != 0) {
        validarGeometriaIndexada(configuracion.bloqueBytes, configuracion.discoBytes / configuracion.bloqueBytes);
    }
    Disco disco(configuracion.discoBytes, configuracion.bloqueBytes);
    Simulacion simulacion(disco, configuracion, random_device{}(), salida);
    const auto inicio = steady_clock::now();
    while (simulacion.resultado() == ResultadoAsignacion::Exito) {
        this_thread::sleep_until(inicio + simulacion.proximoEvento());
        simulacion.avanzarHasta(duration_cast<seconds>(steady_clock::now() - inicio));
    }
}
