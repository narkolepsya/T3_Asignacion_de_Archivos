#include "asignacion.h"
#include "archivo.h"
#include "disco.h"

#include <stdexcept>
#include <utility>

ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo) {
    if (archivo.getTamanoBytes() == 0 || archivo.getCantidadBloquesAsignados() != 0) {
        throw invalid_argument("La asignación requiere un archivo nuevo de tamaño positivo.");
    }

    const uint64_t tamano = archivo.getTamanoBytes();
    const uint64_t bloqueBytes = disco.getTamanoBloque();
    const uint64_t necesarios = tamano / bloqueBytes + (tamano % bloqueBytes != 0);

    if (necesarios > disco.getBloquesLibres()) {
        return ResultadoAsignacion::FaltaEspacio;
    }

    size_t longitud = 0;
    for (size_t indiceBloque = 0; indiceBloque < disco.getTotalBloques(); indiceBloque++) {
        if (disco.estaOcupado(indiceBloque)) {
            longitud = 0;
            continue;
        }

        if (++longitud == necesarios) {
            const size_t inicio = indiceBloque + 1 - longitud;
            const size_t fin = indiceBloque + 1;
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
    }
    return ResultadoAsignacion::FragmentacionExterna;
}
