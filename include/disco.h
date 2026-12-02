#ifndef DISCO_H
#define DISCO_H

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <vector>

using namespace std;

class Disco {
public:
    Disco(uint64_t discoBytes, uint64_t bloqueBytes);

    size_t getTotalBloques() const;
    uint64_t getTamanoBloque() const;
    uint64_t getBytesSobrantes() const;
    size_t getBloquesLibres() const;
    size_t getBloquesOcupados() const;

    bool estaOcupado(size_t indiceBloque) const;
    bool ocuparBloque(size_t indiceBloque, int idArchivo);
    bool liberarBloque(size_t indiceBloque);

    void mostrarDisco() const;
    void mostrarDisco(ostream& salida) const;

private:
    uint64_t bloqueBytes;
    uint64_t bytesSobrantes;
    vector<bool> bitmap;
    vector<int> propietarios;
};

#endif
