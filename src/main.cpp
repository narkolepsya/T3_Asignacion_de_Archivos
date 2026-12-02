#include "simulacion.h"
#include "terminal.h"

#include <exception>
#include <iostream>

using namespace std;

int main() {
    Configuracion config{};
    if (!leerConfiguracion(config)) {
        cout << "\nEntrada cerrada.\n";
        return 0;
    }

    try {
        cout << "\nMétodo: " << config.metodo << '\n';
        cout << "Rango de archivos: " << config.minimoBytes << " B a " << config.maximoBytes << " B\n";
        if (config.metodo == "contigua") {
            ejecutarSimulacionContigua(config, cout);
        } else {
            cout << "Implementación pendiente para asignación " << config.metodo << ".\n";
        }
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
