#ifndef DISCO_H
#define DISCO_H

#include <vector>

using namespace std;

struct Bloque {
    bool ocupado;
    int id_archivo;
};

class Disco { 
    private:
        int total_bloques;
        int bloque_size_kb;
        vector<Bloque> bloques;

    public:
        Disco(int disco_size_mb, int bloque_size_kb);

        int getTotalBloques() const;
        int getTamanoBloque() const;
        int getBloquesLibres() const;
        int getBloquesOcupados() const;

        bool OcuparBloque(int indice_bloque, int id_archivo);
        bool LiberarBloques(int indice_bloque);

        void mostrarDisco() const;
};

#endif