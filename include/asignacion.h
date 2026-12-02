#ifndef ASIGNACION_H
#define ASIGNACION_H

#include <cstddef>
#include <cstdint>
#include <optional>

class Archivo;
class Disco;

enum class ResultadoAsignacion {
    Exito,
    FaltaEspacio,
    FragmentacionExterna
};

enum class PoliticaContigua { FirstFit, BestFit };

PoliticaContigua elegirPoliticaContigua(std::size_t bloques);
ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo,
                                    PoliticaContigua politica = PoliticaContigua::FirstFit);
std::optional<std::size_t> localizarBloqueContiguo(const Disco& disco, const Archivo& archivo,
                                                   std::uint64_t posicion);

#endif
