#include "simulacion.h"
#include "terminal.h"

#include <exception>
#include <iostream>

using namespace std;

int main() {
    Configuracion configuracion{};
    if (!leerConfiguracion(configuracion)) {
        cout << "\nEntrada cerrada.\n";
        return 0;
    }

    try {
        cout << "\nMétodo: " << configuracion.metodo << '\n';
        cout << "Rango de archivos: " << configuracion.minimoBytes << " B a " << configuracion.maximoBytes << " B\n";
        if (configuracion.metodo == "contigua" || configuracion.metodo == "enlazada") {
            ejecutarSimulacion(configuracion, cout);
        } else {
            cout << "Implementación pendiente para asignación " << configuracion.metodo << ".\n";
        }
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
