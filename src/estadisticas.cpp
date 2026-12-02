#include "estadisticas.h"
#include "disco.h"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>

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

void Estadisticas::mostrarOcupacion(ostream& salida, size_t totalBloques) const {
    const size_t ocupados = totalBloques - libres;
    salida << ocupados << (ocupados == 1 ? " bloque ocupado, " : " bloques ocupados, ")
           << libres << (libres == 1 ? " bloque libre\n" : " bloques libres\n");
}

void Estadisticas::mostrarFragmentacion(ostream& salida) const {
    std::ostringstream linea;
    linea << std::fixed << std::setprecision(2)
          << "Fragmentación externa: " << fragmentacion() << " % (" << libres
          << (libres == 1 ? " bloque libre" : " bloques libres")
          << ", mayor tramo " << mayorTramo << ")\n";
    salida << linea.str();
}

void Estadisticas::mostrar(std::ostream& salida, size_t totalBloques, bool contigua) const {
    const size_t ocupados = totalBloques - libres;
    const double proporcion = static_cast<double>(ocupados) / totalBloques;
    constexpr size_t anchoBarra = 20;
    const size_t llenos = static_cast<size_t>(proporcion * anchoBarra);
    const uint64_t presentes = creados - eliminados;

    std::ostringstream resumen;
    resumen << std::fixed << std::setprecision(2);
    resumen << "\n=== Estadísticas finales ===\n"
            << "Utilización del disco: " << 100.0 * proporcion << " % ["
            << std::string(llenos, '#') << std::string(anchoBarra - llenos, '-') << "]\n";
    mostrarOcupacion(resumen, totalBloques);
    resumen << "Archivos creados: " << creados << '\n'
            << "Archivos eliminados: " << eliminados << '\n'
            << presentes << (presentes == 1 ? " archivo presente\n" : " archivos presentes\n");
    if (contigua) {
        mostrarFragmentacion(resumen);
        resumen << "Fragmentación externa máxima: " << fragmentacionMaxima << " %\n";
    } else {
        resumen << "Fragmentación externa: N/A (el método puede usar bloques libres separados).\n";
    }
    if (accesos == 0) {
        resumen << "Sin accesos exitosos.\n";
    } else {
        resumen << "Promedio de accesos a bloques: " << static_cast<double>(costoTotal) / accesos
                << " (" << accesos << (accesos == 1 ? " búsqueda exitosa)" : " búsquedas exitosas)") << '\n';
    }
    salida << resumen.str();
}
