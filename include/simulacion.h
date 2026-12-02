#ifndef SIMULACION_H
#define SIMULACION_H

#include "archivo.h"
#include "asignacion.h"
#include "estadisticas.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <optional>
#include <random>
#include <vector>

class Disco;
struct Configuracion;

class Simulacion {
public:
    Simulacion(Disco& disco, const Configuracion& configuracion, std::uint64_t semilla,
               std::ostream& salida);
    std::chrono::seconds proximoEvento() const;
    void avanzarHasta(std::chrono::seconds tiempo);
    ResultadoAsignacion resultado() const;
    const Estadisticas& estadisticas() const;

private:
    Disco& disco;
    std::ostream& salida;
    PoliticaContigua politica;
    std::optional<AsignacionEnlazada> enlazada;
    std::optional<AsignacionIndexada> indexada;
    std::mt19937_64 generador;
    std::uniform_int_distribution<std::uint64_t> tamanos;
    std::vector<Archivo> archivos;
    Estadisticas resumen;
    ResultadoAsignacion motivo = ResultadoAsignacion::Exito;
    std::chrono::seconds proximaCreacion{2};
    std::chrono::seconds proximoMantenimiento{30};

    void crearArchivo();
    void eliminarArchivo();
    void accederArchivo();
    std::size_t elegirArchivo();
};

void ejecutarSimulacion(const Configuracion& configuracion, std::ostream& salida);

#endif
