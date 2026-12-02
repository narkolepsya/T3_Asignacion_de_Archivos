#ifndef ASIGNACION_H
#define ASIGNACION_H

class Archivo;
class Disco;

enum class ResultadoAsignacion {
    Exito,
    FaltaEspacio,
    FragmentacionExterna
};

ResultadoAsignacion asignarContigua(Disco& disco, Archivo& archivo);

#endif
