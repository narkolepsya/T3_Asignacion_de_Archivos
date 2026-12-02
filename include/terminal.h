#ifndef TERMINAL_H
#define TERMINAL_H

#include <cstdint>
#include <string>

using namespace std;

struct Configuracion {
    uint64_t discoBytes;
    uint64_t bloqueBytes;
    string metodo;
    uint64_t minimoBytes;
    uint64_t maximoBytes;
};

bool leerConfiguracion(Configuracion& configuracion);

#endif
