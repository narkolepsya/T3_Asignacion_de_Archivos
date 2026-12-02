#include "disco.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>

Disco::Disco(uint64_t discoBytes, uint64_t bloqueBytes) : bloqueBytes(bloqueBytes) {
    if (bloqueBytes == 0 || bloqueBytes > discoBytes) {
        throw invalid_argument("El bloque debe ser positivo y caber en el disco.");
    }
    uint64_t cantidadBloques = discoBytes / bloqueBytes;
    bytesSobrantes = discoBytes % bloqueBytes;
    if (cantidadBloques > bitmap.max_size() || cantidadBloques > propietarios.max_size()) {
        throw length_error("Demasiados bloques.");
    }
    bitmap.resize(cantidadBloques, false);
    propietarios.resize(cantidadBloques);
}

size_t Disco::getTotalBloques() const {
    return bitmap.size();
}

uint64_t Disco::getTamanoBloque() const {
    return bloqueBytes;
}

uint64_t Disco::getBytesSobrantes() const {
    return bytesSobrantes;
}

size_t Disco::getBloquesLibres() const {
    return bitmap.size() - getBloquesOcupados();
}

size_t Disco::getBloquesOcupados() const {
    return count(bitmap.begin(), bitmap.end(), true);
}

bool Disco::estaOcupado(size_t indiceBloque) const {
    return bitmap.at(indiceBloque);
}

bool Disco::ocuparBloque(size_t indiceBloque, int idArchivo) {
    if (indiceBloque >= bitmap.size() || bitmap[indiceBloque]) {
        return false;
    }
    propietarios[indiceBloque] = idArchivo;
    bitmap[indiceBloque] = true;
    return true;
}

bool Disco::liberarBloque(size_t indiceBloque) {
    if (indiceBloque >= bitmap.size() || !bitmap[indiceBloque]) {
        return false;
    }
    bitmap[indiceBloque] = false;
    return true;
}

void Disco::mostrarDisco() const {
    mostrarDisco(cout);
}

void Disco::mostrarDisco(ostream& salida) const {
    salida << "ESTADO DEL DISCO\n";
    for (size_t indiceBloque = 0; indiceBloque < bitmap.size(); indiceBloque++) {
        salida << "[";
        if (bitmap[indiceBloque]) {
            salida << propietarios[indiceBloque];
        } else {
            salida << "LIBRE";
        }
        salida << "]";
        if ((indiceBloque + 1) % 10 == 0 || indiceBloque + 1 == bitmap.size()) {
            salida << '\n';
        }
    }
}
