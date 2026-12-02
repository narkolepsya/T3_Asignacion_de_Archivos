#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <cstddef>
#include <cstdint>
#include <vector>

using namespace std;

class Archivo {
public:
    Archivo(int idArchivo, uint64_t tamanoBytes);

    int getIdArchivo() const;
    uint64_t getTamanoBytes() const;
    size_t getCantidadBloquesAsignados() const;

    const vector<size_t>& getBloquesAsignados() const;

    void RegistrarBloque(size_t numeroBloque);
    void LimpiarBloques();

private:
    int idArchivo;
    uint64_t tamanoBytes;
    vector<size_t> bloquesAsignados;
};

#endif
