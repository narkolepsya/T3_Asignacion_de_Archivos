#include "estadisticas.h"
#include "disco.h"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <ostream>
#include <sstream>

double Estadisticas::fragmentacion() const {
    return libres == 0 ? 0.0 : 100.0 * (1.0 - static_cast<double>(mayorTramo) / libres);
}

void Estadisticas::registrarFragmentacion(const Disco& disco) {
    libres = 0;
    mayorTramo = 0;
    size_t tramoActual = 0;
    for (size_t indice = 0; indice < disco.getTotalBloques(); indice++) {
        if (disco.estaOcupado(indice)) {
            tramoActual = 0;
        } else {
            libres++;
            tramoActual++;
            mayorTramo = std::max(mayorTramo, tramoActual);
        }
    }
    fragmentacionMaxima = std::max(fragmentacionMaxima, fragmentacion());
}

void Estadisticas::mostrar(std::ostream& salida, size_t totalBloques) const {
    const size_t ocupados = totalBloques - libres;
    std::ostringstream resumen;
    resumen << std::fixed << std::setprecision(2);
    resumen << "\nEstadísticas finales\n"
            << "Utilización del disco: " << 100.0 * ocupados / totalBloques << " % ("
            << ocupados << '/' << totalBloques << " bloques)\n"
            << "Archivos creados: " << creados << '\n'
            << "Archivos eliminados: " << eliminados << '\n'
            << "Fragmentación externa: " << fragmentacion() << " % (" << libres
            << (libres == 1 ? " bloque libre" : " bloques libres")
            << ", mayor tramo " << mayorTramo << ")\n"
            << "Fragmentación externa máxima: " << fragmentacionMaxima << " %\n";
    if (accesos == 0) {
        resumen << "Sin accesos exitosos.\n";
    } else {
        resumen << "Promedio de accesos a bloques: " << static_cast<double>(costoTotal) / accesos
                << " (" << accesos << (accesos == 1 ? " búsqueda exitosa)" : " búsquedas exitosas)") << '\n';
    }
    salida << resumen.str();
}
