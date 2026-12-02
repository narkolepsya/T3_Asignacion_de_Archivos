#ifndef ASIGNACION_H
#define ASIGNACION_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

using namespace std;

class Archivo;
class Disco;

enum class ResultadoAsignacion {
    Exito,
    FaltaEspacio,
    FragmentacionExterna
};

enum class PoliticaContigua {
    FirstFit,
    BestFit
};

PoliticaContigua elegirPoliticaContigua(size_t bloques);
ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo,
                                    PoliticaContigua politica = PoliticaContigua::FirstFit);
optional<size_t> localizarBloqueContiguo(const Disco& disco, const Archivo& archivo,
                                                   uint64_t posicion);

struct AccesoBloque {
    size_t bloque;
    uint64_t costo;
};

uint64_t capacidadEnlazada(uint64_t bloqueBytes, uint64_t bloques);
void validarGeometriaEnlazada(uint64_t bloqueBytes, uint64_t bloques);

class AsignacionEnlazada {
public:
    explicit AsignacionEnlazada(Disco& disco);
    ResultadoAsignacion asignar(Archivo& archivo);
    optional<AccesoBloque> localizar(const Archivo& archivo, uint64_t posicion) const;
    void liberar(Archivo& archivo);

private:
    Disco& disco;
    uint64_t capacidadUtil;
    vector<uint32_t> siguientes;
};

uint64_t capacidadIndexada(uint64_t bloqueBytes, uint64_t bloques);
void validarGeometriaIndexada(uint64_t bloqueBytes, uint64_t bloques);

class AsignacionIndexada {
public:
    explicit AsignacionIndexada(Disco& disco);
    ResultadoAsignacion asignar(Archivo& archivo);
    optional<AccesoBloque> localizar(const Archivo& archivo, uint64_t posicion) const;
    bool esBloqueIndice(size_t bloque) const;
    void liberar(Archivo& archivo);

private:
    struct BloqueIndice {
        vector<uint32_t> referencias;
        bool tieneSucesor;
    };

    Disco& disco;
    uint64_t entradasPorIndice;
    map<size_t, BloqueIndice> indices;
};

#endif
