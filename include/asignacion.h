#ifndef ASIGNACION_H
#define ASIGNACION_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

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

PoliticaContigua elegirPoliticaContigua(std::size_t bloques);
ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo,
                                    PoliticaContigua politica = PoliticaContigua::FirstFit);
std::optional<std::size_t> localizarBloqueContiguo(const Disco& disco, const Archivo& archivo,
                                                   std::uint64_t posicion);

struct AccesoBloque {
    std::size_t bloque;
    std::uint64_t costo;
};

void validarGeometriaEnlazada(std::uint64_t bloqueBytes, std::uint64_t bloques);

class AsignacionEnlazada {
public:
    explicit AsignacionEnlazada(Disco& disco);
    ResultadoAsignacion asignar(Archivo& archivo);
    std::optional<AccesoBloque> localizar(const Archivo& archivo, std::uint64_t posicion) const;
    void liberar(Archivo& archivo);

private:
    Disco& disco;
    std::uint64_t capacidadUtil;
    std::vector<std::uint32_t> siguientes;
};

void validarGeometriaIndexada(std::uint64_t bloqueBytes, std::uint64_t bloques);

class AsignacionIndexada {
public:
    explicit AsignacionIndexada(Disco& disco);
    ResultadoAsignacion asignar(Archivo& archivo);
    std::optional<AccesoBloque> localizar(const Archivo& archivo, std::uint64_t posicion) const;
    bool esBloqueIndice(std::size_t bloque) const;
    void liberar(Archivo& archivo);

private:
    struct BloqueIndice {
        std::vector<std::uint32_t> referencias;
        bool tieneSucesor;
    };

    Disco& disco;
    std::uint64_t entradasPorIndice;
    std::map<std::size_t, BloqueIndice> indices;
};

#endif
