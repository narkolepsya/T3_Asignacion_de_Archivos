#ifndef DISCO_H
#define DISCO_H

#include <cstddef>
#include <cstdint>
#include <vector>

using namespace std;

class Disco {
    private:
        uint64_t bloque_bytes;
        uint64_t bytes_sobrantes;
        vector<bool> bitmap;
        vector<int> propietarios;

    public:
        Disco(uint64_t disco_bytes, uint64_t bloque_bytes);

        size_t getTotalBloques() const;
        uint64_t getTamanoBloque() const;
        uint64_t getBytesSobrantes() const;
        size_t getBloquesLibres() const;
        size_t getBloquesOcupados() const;

        bool OcuparBloque(size_t indice_bloque, int id_archivo);
        bool LiberarBloques(size_t indice_bloque);

        void mostrarDisco() const;
};

#endif
