#include "../include/disco.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

Disco::Disco(uint64_t disco_bytes, uint64_t bloque_bytes) : bloque_bytes(bloque_bytes) {
    if (bloque_bytes == 0 || bloque_bytes > disco_bytes) {
        throw invalid_argument("El bloque debe ser positivo y caber en el disco.");
    }
    uint64_t cantidad = disco_bytes / bloque_bytes;
    bytes_sobrantes = disco_bytes % bloque_bytes;
    if (cantidad > bitmap.max_size() || cantidad > propietarios.max_size()) {
        throw length_error("Demasiados bloques.");
    }
    bitmap.resize(cantidad, false);
    propietarios.resize(cantidad);
}

size_t Disco::getTotalBloques() const {
    return bitmap.size();
}

uint64_t Disco::getTamanoBloque() const {
    return bloque_bytes;
}

uint64_t Disco::getBytesSobrantes() const {
    return bytes_sobrantes;
}

size_t Disco::getBloquesLibres() const {
    return bitmap.size() - getBloquesOcupados();
}

size_t Disco::getBloquesOcupados() const {
    return count(bitmap.begin(), bitmap.end(), true);
}

bool Disco::OcuparBloque(size_t indice_bloque, int id_archivo) {
    if (indice_bloque >= bitmap.size() || bitmap[indice_bloque]) {
        return false;
    }
    propietarios[indice_bloque] = id_archivo;
    bitmap[indice_bloque] = true;
    return true;
}

bool Disco::LiberarBloques(size_t indice_bloque) {
    if (indice_bloque >= bitmap.size() || !bitmap[indice_bloque]) {
        return false;
    }
    bitmap[indice_bloque] = false;
    return true;
}

void Disco::mostrarDisco() const {
    cout << "ESTADO DEL DISCO\n";
    for (size_t i = 0; i < bitmap.size(); i++) {
        cout << "[";
        if (bitmap[i]) {
            cout << propietarios[i];
        } else {
            cout << "LIBRE";
        }
        cout << "]";
        if ((i + 1) % 10 == 0 || i + 1 == bitmap.size()) {
            cout << '\n';
        }
    }
}
