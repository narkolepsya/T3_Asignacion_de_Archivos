#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include <cstddef>
#include <cstdint>
#include <iosfwd>

class Disco;

struct Estadisticas {
    std::uint64_t creados = 0;
    std::uint64_t eliminados = 0;
    std::uint64_t accesos = 0;
    std::uint64_t costoTotal = 0;
    std::size_t libres = 0;
    std::size_t mayorTramo = 0;
    double fragmentacionMaxima = 0;

    double fragmentacion() const;
    void registrarFragmentacion(const Disco& disco);
    void mostrar(std::ostream& salida, std::size_t totalBloques) const;
};

#endif
