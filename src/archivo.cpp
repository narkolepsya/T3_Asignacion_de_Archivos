#include "../include/archivo.h"

Archivo::Archivo(int id_archivo, int tamano_kb, int bloque_size_kb){

    this->id_archivo = id_archivo;
    this->tamano_kb = tamano_kb;

    cantidad_bloques = (tamano_kb + bloque_size_kb - 1) / bloque_size_kb;
}

int Archivo::getIdArchivo() const {
    return id_archivo;
}

int Archivo::getTamanoKB() const {
    return tamano_kb;
}

int Archivo::getCantidadBloques() const {
    return cantidad_bloques;
}

int Archivo::getCantidadBloquesAsignados() const {
    return bloques_asignados.size();
}

vector<int> Archivo::getBloquesAsignados() const{
    return bloques_asignados;
}

void Archivo::RegistrarBloque(int numero_bloque) {
    bloques_asignados.push_back(numero_bloque);
}

void Archivo::LimpiarBloques() {
    bloques_asignados.clear();
}