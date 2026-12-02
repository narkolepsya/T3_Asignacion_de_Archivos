#ifndef TERMINAL_H
#define TERMINAL_H

#include <cstdint>
#include <string>

struct Configuracion {
    std::uint64_t discoBytes;
    std::uint64_t bloqueBytes;
    std::string metodo;
    std::uint64_t minimoBytes;
    std::uint64_t maximoBytes;
};

bool leerConfiguracion(Configuracion& configuracion);

#endif
