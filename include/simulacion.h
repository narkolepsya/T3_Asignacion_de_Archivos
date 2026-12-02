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
#include <string>
#include <vector>

using namespace std;

class Disco;
struct Configuracion;

class Simulacion {
public:
    Simulacion(Disco& disco, const Configuracion& configuracion, uint64_t semilla,
               ostream& salida, ostream* registro = nullptr);
    chrono::seconds proximoEvento() const;
    void avanzarHasta(chrono::seconds tiempo);
    ResultadoAsignacion resultado() const;
    const Estadisticas& estadisticas() const;

private:
    Disco& disco;
    ostream& salida;
    ostream* registro;
    PoliticaContigua politica;
    optional<AsignacionEnlazada> enlazada;
    optional<AsignacionIndexada> indexada;
    mt19937_64 generador;
    uniform_int_distribution<uint64_t> tamanos;
    vector<Archivo> archivos;
    Estadisticas resumen;
    ResultadoAsignacion motivo = ResultadoAsignacion::Exito;
    chrono::seconds proximaCreacion{2};
    chrono::seconds proximoMantenimiento{30};

    void publicar(const string& texto);
    void registrarEstado();
    bool esContigua() const;
    void crearArchivo();
    void eliminarArchivo();
    void accederArchivo();
    size_t elegirArchivo();
};

void ejecutarSimulacion(const Configuracion& configuracion, ostream& salida, ostream* registro = nullptr);

#endif
