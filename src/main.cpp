#include "registro.h"
#include "simulacion.h"
#include "terminal.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

int main() {
    Configuracion configuracion{};
    if (!leerConfiguracion(configuracion)) {
        cout << "\nEntrada cerrada.\n";
        return 0;
    }

    ofstream registro;
    try {
        const auto ruta = crearRutaRegistro(configuracion.metodo);
        registro.exceptions(ios::failbit | ios::badbit);
        registro.open(ruta);
        cout << "\nRegistro: " << ruta.string() << endl;

        ostringstream parametros;
        parametros << "Método: " << configuracion.metodo << '\n'
                   << "Tamaño del disco: " << configuracion.discoBytes << " B\n"
                   << "Tamaño de bloque: " << configuracion.bloqueBytes << " B\n"
                   << "Rango de archivos: " << configuracion.minimoBytes << " B a "
                   << configuracion.maximoBytes << " B\n";
        cout << parametros.str();
        registro << parametros.str();
        ejecutarSimulacion(configuracion, cout, &registro);
        registro.close();
    } catch (const exception& error) {
        if (registro.is_open() && registro.good()) {
            registro.exceptions(ios::goodbit);
            registro << "Motivo de cierre: " << error.what() << endl;
        }
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
