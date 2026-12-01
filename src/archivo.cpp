#include "../include/archivo.h"

Archivo::Archivo(int id_archivo, uint64_t tamano_bytes)
    : id_archivo(id_archivo), tamano_bytes(tamano_bytes) {
}

int Archivo::getIdArchivo() const {
    return id_archivo;
}

uint64_t Archivo::getTamanoBytes() const {
    return tamano_bytes;
}

size_t Archivo::getCantidadBloquesAsignados() const {
    return bloques_asignados.size();
}

vector<size_t> Archivo::getBloquesAsignados() const {
    return bloques_asignados;
}

void Archivo::RegistrarBloque(size_t numero_bloque) {
    bloques_asignados.push_back(numero_bloque);
}

void Archivo::LimpiarBloques() {
    bloques_asignados.clear();
}
