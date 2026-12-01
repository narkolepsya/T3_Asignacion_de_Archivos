#ifndef TERMINAL_H
#define TERMINAL_H

#include <cstdint>
#include <string>

struct Configuracion {
    std::uint64_t disco_bytes;
    std::uint64_t bloque_bytes;
    std::string metodo;
    std::uint64_t minimo_bytes;
    std::uint64_t maximo_bytes;
};

bool leerConfiguracion(Configuracion& config);

#endif
