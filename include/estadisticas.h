#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include <cstddef>
#include <cstdint>
#include <iosfwd>

using namespace std;

class Disco;

struct Estadisticas {
    uint64_t creados = 0;
    uint64_t eliminados = 0;
    uint64_t accesos = 0;
    uint64_t costoTotal = 0;
    size_t libres = 0;
    size_t mayorTramo = 0;
    double fragmentacionMaxima = 0;

    double fragmentacion() const;
    void registrarFragmentacion(const Disco& disco);
    void mostrarOcupacion(ostream& salida, size_t totalBloques) const;
    void mostrarFragmentacion(ostream& salida) const;
    void mostrar(ostream& salida, size_t totalBloques, bool contigua = true) const;
};

#endif
