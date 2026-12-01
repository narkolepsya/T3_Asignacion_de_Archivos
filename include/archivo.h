#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <vector>

using namespace std;

class Archivo {
    private:
        int id_archivo;
        int tamano_kb;
        int cantidad_bloques;
        vector<int> bloques_asignados;

    public:
        Archivo(int id_archivo, int tamano_kb, int bloque_size_kb);

        int getIdArchivo() const;
        int getTamanoKB() const;
        int getCantidadBloques() const;
        int getCantidadBloquesAsignados() const;

        vector<int> getBloquesAsignados() const;

        void RegistrarBloque(int numero_bloque);
        void LimpiarBloques();
};

#endif