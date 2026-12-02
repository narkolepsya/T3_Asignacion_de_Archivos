#include "archivo.h"

Archivo::Archivo(int idArchivo, uint64_t tamanoBytes)
    : idArchivo(idArchivo), tamanoBytes(tamanoBytes) {
}

int Archivo::getIdArchivo() const {
    return idArchivo;
}

uint64_t Archivo::getTamanoBytes() const {
    return tamanoBytes;
}

size_t Archivo::getCantidadBloquesAsignados() const {
    return bloquesAsignados.size();
}

const vector<size_t>& Archivo::getBloquesAsignados() const {
    return bloquesAsignados;
}

void Archivo::RegistrarBloque(size_t numeroBloque) {
    bloquesAsignados.push_back(numeroBloque);
}

void Archivo::LimpiarBloques() {
    bloquesAsignados.clear();
}
