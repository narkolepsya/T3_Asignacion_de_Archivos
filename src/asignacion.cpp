#include "asignacion.h"
#include "archivo.h"
#include "disco.h"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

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

void ocuparBloques(Disco& disco, const vector<size_t>& bloques, int idArchivo) {
    for (size_t bloque : bloques) {
        if (!disco.ocuparBloque(bloque, idArchivo)) {
            for (size_t reservado : bloques) {
                if (reservado == bloque) {
                    break;
                }
                disco.liberarBloque(reservado);
            }
            throw logic_error("Un bloque seleccionado dejó de estar disponible.");
        }
    }
}

}

void validarGeometriaEnlazada(uint64_t bloqueBytes, uint64_t bloques) {
    if (bloqueBytes <= bytesPuntero) {
        throw invalid_argument("Enlazada requiere bloques de más de 4 bytes.");
    }
    if (bloques > finCadena) {
        throw invalid_argument("Los índices del disco exceden los punteros de 32 bits de enlazada.");
    }
}

uint64_t capacidadEnlazada(uint64_t bloqueBytes, uint64_t bloques) {
    validarGeometriaEnlazada(bloqueBytes, bloques);
    return bloques * (bloqueBytes - bytesPuntero);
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

    ocuparBloques(disco, bloques, archivo.getIdArchivo());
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

void validarGeometriaIndexada(uint64_t bloqueBytes, uint64_t bloques) {
    if (bloqueBytes / bytesPuntero < 2) {
        throw invalid_argument("Indexada requiere bloques que admitan al menos dos referencias de 4 bytes.");
    }
    if (bloques > uint64_t{numeric_limits<uint32_t>::max()} + 1) {
        throw invalid_argument("Los índices del disco exceden las referencias de 32 bits de indexada.");
    }
}

uint64_t capacidadIndexada(uint64_t bloqueBytes, uint64_t bloques) {
    validarGeometriaIndexada(bloqueBytes, bloques);
    if (bloques < 2) {
        return 0;
    }
    const uint64_t entradas = bloqueBytes / bytesPuntero;
    // Un índice aporta entradas - 1 bloques de datos y el último aporta uno más.
    const uint64_t indices = 1 + (bloques - 2) / entradas;
    return (bloques - indices) * bloqueBytes;
}

AsignacionIndexada::AsignacionIndexada(Disco& disco)
    : disco(disco), entradasPorIndice(disco.getTamanoBloque() / bytesPuntero) {
    validarGeometriaIndexada(disco.getTamanoBloque(), disco.getTotalBloques());
}

ResultadoAsignacion AsignacionIndexada::asignar(Archivo& archivo) {
    const uint64_t tamanoArchivo = archivo.getTamanoBytes();
    if (tamanoArchivo == 0 || archivo.getCantidadBloquesAsignados() != 0) {
        throw invalid_argument("La asignación requiere un archivo nuevo de tamaño positivo.");
    }

    const uint64_t bloqueBytes = disco.getTamanoBloque();
    const uint64_t datos = tamanoArchivo / bloqueBytes + (tamanoArchivo % bloqueBytes != 0);
    // Cada índice adicional aporta entradasPorIndice - 1 referencias a datos.
    const uint64_t datosRestantes = datos > entradasPorIndice ? datos - entradasPorIndice : 0;
    const uint64_t capacidadIntermedia = entradasPorIndice - 1;
    const uint64_t indicesNecesarios = 1 + datosRestantes / capacidadIntermedia +
                                      (datosRestantes % capacidadIntermedia != 0);
    const uint64_t total = disco.getTotalBloques();
    if (datos > total || indicesNecesarios > total - datos) {
        return ResultadoAsignacion::FaltaEspacio;
    }

    Archivo asignado(archivo.getIdArchivo(), tamanoArchivo);
    const uint64_t bloquesNecesarios = datos + indicesNecesarios;
    for (size_t bloque = 0; bloque < total && asignado.getCantidadBloquesAsignados() < bloquesNecesarios;
         bloque++) {
        if (!disco.estaOcupado(bloque)) {
            asignado.registrarBloque(bloque);
        }
    }
    const auto& bloques = asignado.getBloquesAsignados();
    if (bloques.size() != bloquesNecesarios) {
        return ResultadoAsignacion::FaltaEspacio;
    }

    // Prepara las referencias antes de ocupar bloques, incluidas todas las reservas de memoria.
    map<size_t, BloqueIndice> nuevosIndices;
    size_t siguienteDato = static_cast<size_t>(indicesNecesarios);
    for (size_t indice = 0; indice < indicesNecesarios; indice++) {
        const bool tieneSucesor = indice + 1 < indicesNecesarios;
        BloqueIndice tabla{{}, tieneSucesor};
        const uint64_t cantidadDatos = tieneSucesor ? entradasPorIndice - 1 : bloques.size() - siguienteDato;
        for (uint64_t entrada = 0; entrada < cantidadDatos; entrada++) {
            tabla.referencias.push_back(static_cast<uint32_t>(bloques[siguienteDato++]));
        }
        if (tieneSucesor) {
            tabla.referencias.push_back(static_cast<uint32_t>(bloques[indice + 1]));
        }
        nuevosIndices.emplace(bloques[indice], move(tabla));
    }

    ocuparBloques(disco, bloques, archivo.getIdArchivo());
    indices.merge(nuevosIndices);
    archivo = move(asignado);
    return ResultadoAsignacion::Exito;
}

optional<AccesoBloque> AsignacionIndexada::localizar(const Archivo& archivo, uint64_t posicion) const {
    const auto& bloques = archivo.getBloquesAsignados();
    if (posicion >= archivo.getTamanoBytes() || bloques.empty()) {
        return nullopt;
    }

    uint64_t bloqueLogico = posicion / disco.getTamanoBloque();
    uint64_t lecturas = 0;
    size_t indice = bloques.front();
    while (true) {
        const auto encontrado = indices.find(indice);
        if (encontrado == indices.end()) {
            return nullopt;
        }
        lecturas++;
        const BloqueIndice& tabla = encontrado->second;
        const size_t cantidadDatos = tabla.referencias.size() - tabla.tieneSucesor;
        if (bloqueLogico < cantidadDatos) {
            return AccesoBloque{tabla.referencias[bloqueLogico], lecturas + 1};
        }
        if (!tabla.tieneSucesor) {
            return nullopt;
        }
        bloqueLogico -= cantidadDatos;
        indice = tabla.referencias.back();
    }
}

bool AsignacionIndexada::esBloqueIndice(size_t bloque) const {
    return indices.count(bloque) != 0;
}

void AsignacionIndexada::liberar(Archivo& archivo) {
    for (size_t bloque : archivo.getBloquesAsignados()) {
        indices.erase(bloque);
        disco.liberarBloque(bloque);
    }
    archivo.limpiarBloques();
}
