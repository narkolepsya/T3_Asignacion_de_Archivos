#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <cstddef>
#include <cstdint>
#include <vector>

using namespace std;

class Archivo {
    private:
        int id_archivo;
        uint64_t tamano_bytes;
        vector<size_t> bloques_asignados;

    public:
        Archivo(int id_archivo, uint64_t tamano_bytes);

        int getIdArchivo() const;
        uint64_t getTamanoBytes() const;
        size_t getCantidadBloquesAsignados() const;

        vector<size_t> getBloquesAsignados() const;

        void RegistrarBloque(size_t numero_bloque);
        void LimpiarBloques();
};

#endif
