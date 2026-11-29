#include "../include/disco.h" 
#include "../include/archivo.h"

#include <iostream> 

using namespace std; 

int main() {

    int disco_size_mb = 1;
    int bloque_size_kb = 1;

    if (disco_size_mb <= 0 || bloque_size_kb <= 0) {
        cout << "Error: los tamaños deben ser positivos" << endl;
        return 1; 
    }

    Disco disco(disco_size_mb, bloque_size_kb);

    cout << "INFORMACION DEL DISCO";
    cout << "Bloques Totales: " << disco.getTotalBloques() << "\n"; 
    cout << "Bloques libres: " << disco.getBloquesLibres() << " \n";

    disco.OcuparBloque(0, 1);
    disco.OcuparBloque(1, 1);
    disco.OcuparBloque(5, 2);

    cout << "Bloques ocupados: " << disco.getBloquesOcupados() << "\n";
    cout << "Bloques Libre: " << disco.getBloquesLibres() << "\n";

    disco.LiberarBloques(1);

    cout << "Despues de liberar el bloque 1:\n";

    disco.mostrarDisco();

    cout << "Bloques ocupados: " << disco.getBloquesOcupados() << "\n";
    cout << "Bloques Libres: " << disco.getBloquesLibres() << "\n";

    Archivo archivo(1, 5, bloque_size_kb);

    cout << "ID del archivo: " << archivo.getIdArchivo() << endl;
    cout << "Tamaño del archivo: " << archivo.getTamanoKB() << "KB" << endl;
    cout << "Bloques necesarios: " << archivo.getCantidadBloques() << endl;

    disco.OcuparBloque(10, archivo.getCantidadBloques());

    for (int i = 0; i < archivo.getCantidadBloques(); i++) {
        archivo.RegistrarBloque(10 + i);
    }

    cout << "Bloques asignados al archivo: " << archivo.getCantidadBloquesAsignados() << endl;

    cout << "Numeros de bloques: ";

    vector<int> bloques = archivo.getBloquesAsignados();

    for (int bloque : bloques) {
        cout << bloque << " ";
    }

    cout << "ESTADO FINAL DEL DISCO";

    disco.mostrarDisco();

    cout << "bloques ocupados: " << disco.getBloquesOcupados() << "\n";
    cout << "bloques libres: " << disco.getBloquesLibres() << "\n";

    return 0; 
}