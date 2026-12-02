#include "asignacion.h"
#include "archivo.h"
#include "disco.h"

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

    const uint64_t tamano = archivo.getTamanoBytes();
    const uint64_t bloqueBytes = disco.getTamanoBloque();
    const uint64_t necesarios = tamano / bloqueBytes + (tamano % bloqueBytes != 0);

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
        if (longitud < necesarios) {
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
        return libres < necesarios ? ResultadoAsignacion::FaltaEspacio
                                  : ResultadoAsignacion::FragmentacionExterna;
    }

    const size_t fin = inicio + static_cast<size_t>(necesarios);
    Archivo asignado(archivo.getIdArchivo(), tamano);
    for (size_t bloque = inicio; bloque < fin; bloque++) {
        asignado.RegistrarBloque(bloque);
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
