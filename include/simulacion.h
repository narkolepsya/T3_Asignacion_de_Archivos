#ifndef SIMULACION_H
#define SIMULACION_H

#include "archivo.h"
#include "asignacion.h"
#include "estadisticas.h"

#include <chrono>
#include <cstdint>
#include <iosfwd>
#include <random>
#include <vector>

class Disco;
struct Configuracion;

class SimulacionContigua {
public:
    SimulacionContigua(Disco& disco, const Configuracion& config, std::uint64_t semilla,
                       std::ostream& salida);
    std::chrono::seconds proximoEvento() const;
    void avanzarHasta(std::chrono::seconds tiempo);
    ResultadoAsignacion resultado() const;
    const Estadisticas& estadisticas() const;

private:
    void crearArchivo();
    void eliminarArchivo();
    void accederArchivo();
    std::size_t elegirArchivo();

    Disco& disco;
    std::ostream& salida;
    PoliticaContigua politica;
    std::mt19937_64 generador;
    std::uniform_int_distribution<std::uint64_t> tamanos;
    std::vector<Archivo> archivos;
    Estadisticas resumen;
    ResultadoAsignacion motivo = ResultadoAsignacion::Exito;
    std::chrono::seconds proximaCreacion{2};
    std::chrono::seconds proximoMantenimiento{30};
};

void ejecutarSimulacionContigua(const Configuracion& config, std::ostream& salida);

#endif
