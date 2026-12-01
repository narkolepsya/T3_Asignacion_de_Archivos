#include "../include/disco.h"

#include <iostream>

Disco::Disco(int disco_size_mb, int bloque_size_kb) {

    long long tamano_total_kb = static_cast<long long> (disco_size_mb) * 1024;

    total_bloques = tamano_total_kb / bloque_size_kb;

    this->bloque_size_kb = bloque_size_kb;

    bloques.resize(total_bloques, {false, -1});
}

int Disco::getTotalBloques() const {
    return total_bloques;
}

int Disco::getTamanoBloque() const {
    return bloque_size_kb;
}

int Disco::getBloquesLibres() const {

    int  bloques_libres = 0;
    
    for (const Bloque& bloque : bloques) {
        if (!bloque.ocupado) {
            bloques_libres++;
        }
    }

    return bloques_libres;
}

int Disco::getBloquesOcupados() const{
    return total_bloques - getBloquesLibres();
}

bool Disco::OcuparBloque(int indice_bloque, int id_archivo) {

    if (indice_bloque < 0 || indice_bloque >= total_bloques){
        return false;
    }

    if (bloques[indice_bloque].ocupado){
        return false;
    }

    bloques[indice_bloque].ocupado = true;
    bloques[indice_bloque].id_archivo = id_archivo;

    return true;
}

bool Disco::LiberarBloques(int indice_bloque) {

    if (indice_bloque < 0 || indice_bloque >= total_bloques) {
        return false;
    }

    if (!bloques[indice_bloque].ocupado) {
        return false;
    }

    bloques[indice_bloque].ocupado = false; 
    bloques[indice_bloque].id_archivo = -1;

    return true;
}

void Disco::mostrarDisco() const {
    
    cout << "ESTADO DEL DISCO";

    for (int i = 0; i < total_bloques; i++){

        cout << "[";

        if (bloques[i].ocupado) {
            cout << bloques[i].id_archivo;
        }else {
            cout << "LIBRE";
        }

        cout << "]";

        if ((i + 1) % 10 == 0) {
            cout << "\n";
        }
    }

    cout << " ";
}