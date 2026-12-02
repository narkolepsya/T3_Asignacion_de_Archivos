#include "archivo.h"
#include "asignacion.h"
#include "disco.h"
#include "terminal.h"

#include <iostream>
#include <new>
#include <random>
#include <stdexcept>

using namespace std;

int main() {
    Configuracion config{};
    if (!leerConfiguracion(config)) {
        cout << "\nEntrada cerrada.\n";
        return 0;
    }

    try {
        Disco disco(config.discoBytes, config.bloqueBytes);
        cout << "\nINFORMACION DEL DISCO\n";
        cout << "Método: " << config.metodo << '\n';
        cout << "Rango de archivos: " << config.minimoBytes << " B a " << config.maximoBytes << " B\n";
        if (config.metodo == "contigua") {
            uint64_t tamano = config.minimoBytes;
            if (config.minimoBytes != config.maximoBytes) {
                mt19937_64 generador(random_device{}());
                uniform_int_distribution<uint64_t> distribucion(config.minimoBytes, config.maximoBytes);
                tamano = distribucion(generador);
            }

            Archivo archivo(1, tamano);
            cout << "Tamaño del archivo: " << archivo.getTamanoBytes() << " B\n";
            switch (asignarContigua(disco, archivo)) {
                case ResultadoAsignacion::Exito:
                    cout << "Bloques físicos asignados:";
                    for (size_t bloque : archivo.getBloquesAsignados()) {
                        cout << ' ' << bloque;
                    }
                    cout << '\n';
                    break;
                case ResultadoAsignacion::FaltaEspacio:
                    cout << "Asignación fallida por falta de espacio total.\n";
                    break;
                case ResultadoAsignacion::FragmentacionExterna:
                    cout << "Asignación fallida por fragmentación externa.\n";
                    break;
            }
        }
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
