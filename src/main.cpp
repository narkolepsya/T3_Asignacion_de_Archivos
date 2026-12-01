#include "../include/disco.h"
#include "../include/terminal.h"

#include <iostream>
#include <new>
#include <stdexcept>

using namespace std;

int main() {
    Configuracion config{};
    if (!leerConfiguracion(config)) {
        cout << "\nEntrada cerrada.\n";
        return 0;
    }

    try {
        Disco disco(config.disco_bytes, config.bloque_bytes);
        cout << "\nINFORMACION DEL DISCO\n";
        cout << "Método: " << config.metodo << '\n';
        cout << "Rango de archivos: " << config.minimo_bytes << " B a " << config.maximo_bytes << " B\n";
        cout << "Bloques totales: " << disco.getTotalBloques() << '\n';
        cout << "Bloques libres: " << disco.getBloquesLibres() << '\n';
        cout << "Bloques ocupados: " << disco.getBloquesOcupados() << '\n';
        cout << "Bytes sobrantes: " << disco.getBytesSobrantes() << '\n';
    } catch (const length_error&) {
        cerr << "Error: demasiados bloques para representar el disco.\n";
        return 1;
    } catch (const bad_alloc&) {
        cerr << "Error: memoria insuficiente para los metadatos del disco.\n";
        return 1;
    }
    return 0;
}
