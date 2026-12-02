#include "asignacion.h"
#include "archivo.h"
#include "disco.h"

#include <limits>
#include <stdexcept>
#include <utility>

PoliticaContigua elegirPoliticaContigua(size_t bloques) {
    constexpr size_t umbralBestFit = 4096;
    return bloques <= umbralBestFit ? PoliticaContigua::BestFit : PoliticaContigua::FirstFit;
}

ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo, PoliticaContigua politica) {
    if (archivo.getTamanoBytes() == 0 || archivo.getCantidadBloquesAsignados() != 0) {
        throw invalid_argument("La asignación requiere un archivo nuevo de tamaño positivo.");
    }

    const uint64_t tamanoArchivo = archivo.getTamanoBytes();
    const uint64_t bloqueBytes = disco.getTamanoBloque();
    const uint64_t bloquesNecesarios = tamanoArchivo / bloqueBytes + (tamanoArchivo % bloqueBytes != 0);

    size_t libres = 0;
    size_t longitud = 0;
    size_t inicio = 0;
    size_t mejorLongitud = 0;
    const size_t total = disco.getTotalBloques();
    for (size_t indice = 0; indice < total; indice++) {
        if (disco.estaOcupado(indice)) {
            longitud = 0;
            continue;
        }
        ++libres;
        ++longitud;
        if (longitud < bloquesNecesarios) {
            continue;
        }

        if (politica == PoliticaContigua::FirstFit) {
            inicio = indice + 1 - longitud;
            mejorLongitud = longitud;
            break;
        }
        if (indice + 1 == total || disco.estaOcupado(indice + 1)) {
            if (mejorLongitud == 0 || longitud < mejorLongitud) {
                inicio = indice + 1 - longitud;
                mejorLongitud = longitud;
            }
        }
    }

    if (mejorLongitud == 0) {
        return libres < bloquesNecesarios ? ResultadoAsignacion::FaltaEspacio
                                  : ResultadoAsignacion::FragmentacionExterna;
    }

    const size_t fin = inicio + static_cast<size_t>(bloquesNecesarios);
    Archivo asignado(archivo.getIdArchivo(), tamanoArchivo);
    for (size_t bloque = inicio; bloque < fin; bloque++) {
        asignado.registrarBloque(bloque);
    }

    for (size_t bloque = inicio; bloque < fin; bloque++) {
        if (!disco.ocuparBloque(bloque, archivo.getIdArchivo())) {
            for (size_t reservado = inicio; reservado < bloque; reservado++) {
                disco.liberarBloque(reservado);
            }
            throw logic_error("El tramo seleccionado dejó de estar disponible.");
        }
    }
    archivo = move(asignado);
    return ResultadoAsignacion::Exito;
}

optional<size_t> localizarBloqueContiguo(const Disco& disco, const Archivo& archivo,
                                         uint64_t posicion) {
    const uint64_t desplazamiento = posicion / disco.getTamanoBloque();
    if (posicion >= archivo.getTamanoBytes() ||
        desplazamiento >= archivo.getCantidadBloquesAsignados()) {
        return nullopt;
    }
    return archivo.getBloquesAsignados().front() + static_cast<size_t>(desplazamiento);
}

namespace {

constexpr uint64_t bytesPuntero = 4;
constexpr uint32_t finCadena = numeric_limits<uint32_t>::max();

}

void validarGeometriaEnlazada(uint64_t bloqueBytes, uint64_t bloques) {
    if (bloqueBytes <= bytesPuntero) {
        throw invalid_argument("Enlazada requiere bloques de más de 4 bytes.");
    }
    if (bloques > finCadena) {
        throw invalid_argument("Los índices del disco exceden los punteros de 32 bits de enlazada.");
    }
}

AsignacionEnlazada::AsignacionEnlazada(Disco& disco) : disco(disco) {
    validarGeometriaEnlazada(disco.getTamanoBloque(), disco.getTotalBloques());
    capacidadUtil = disco.getTamanoBloque() - bytesPuntero;
    siguientes.resize(disco.getTotalBloques(), finCadena);
}

ResultadoAsignacion AsignacionEnlazada::asignar(Archivo& archivo) {
    const uint64_t tamanoArchivo = archivo.getTamanoBytes();
    if (tamanoArchivo == 0 || archivo.getCantidadBloquesAsignados() != 0) {
        throw invalid_argument("La asignación requiere un archivo nuevo de tamaño positivo.");
    }
    const uint64_t bloquesNecesarios = tamanoArchivo / capacidadUtil + (tamanoArchivo % capacidadUtil != 0);
    if (bloquesNecesarios > disco.getTotalBloques()) {
        return ResultadoAsignacion::FaltaEspacio;
    }

    // Reúne los bloques libres antes de modificar el disco.
    Archivo asignado(archivo.getIdArchivo(), tamanoArchivo);
    for (size_t indice = 0; indice < disco.getTotalBloques(); indice++) {
        if (!disco.estaOcupado(indice)) {
            asignado.registrarBloque(indice);
            if (asignado.getCantidadBloquesAsignados() == bloquesNecesarios) {
                break;
            }
        }
    }
    const auto& bloques = asignado.getBloquesAsignados();
    if (bloques.size() != bloquesNecesarios) {
        return ResultadoAsignacion::FaltaEspacio;
    }

    for (size_t bloque : bloques) {
        if (!disco.ocuparBloque(bloque, archivo.getIdArchivo())) {
            for (size_t reservado : bloques) {
                if (reservado == bloque) {
                    break;
                }
                disco.liberarBloque(reservado);
            }
            throw logic_error("Un bloque seleccionado dejó de estar disponible.");
        }
    }
    for (size_t indice = 0; indice + 1 < bloques.size(); indice++) {
        siguientes[bloques[indice]] = static_cast<uint32_t>(bloques[indice + 1]);
    }
    siguientes[bloques.back()] = finCadena;
    archivo = move(asignado);
    return ResultadoAsignacion::Exito;
}

optional<AccesoBloque> AsignacionEnlazada::localizar(const Archivo& archivo, uint64_t posicion) const {
    const auto& bloques = archivo.getBloquesAsignados();
    if (posicion >= archivo.getTamanoBytes() || bloques.empty()) {
        return nullopt;
    }

    size_t bloque = bloques.front();
    const uint64_t pasos = posicion / capacidadUtil;
    for (uint64_t paso = 0; paso <= pasos; paso++) {
        if (bloque >= siguientes.size() || !disco.estaOcupado(bloque)) {
            return nullopt;
        }
        if (paso == pasos) {
            return AccesoBloque{bloque, paso + 1};
        }
        bloque = siguientes[bloque];
    }
    return nullopt;
}

void AsignacionEnlazada::liberar(Archivo& archivo) {
    for (size_t bloque : archivo.getBloquesAsignados()) {
        siguientes.at(bloque) = finCadena;
        disco.liberarBloque(bloque);
    }
    archivo.limpiarBloques();
}
