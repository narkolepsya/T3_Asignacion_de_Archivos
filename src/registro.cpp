#include "registro.h"

#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <vector>

filesystem::path crearRutaRegistro(const string& metodo) {
    const filesystem::path base = "registros";
    filesystem::create_directories(base);

    const time_t ahora = time(nullptr);
    tm fecha{};
    if (!localtime_r(&ahora, &fecha)) {
        throw runtime_error("No se pudo obtener la fecha del registro.");
    }
    ostringstream nombre;
    nombre << metodo << '_' << put_time(&fecha, "%Y%m%d_%H%M%S") << "_XXXXXX";

    const string patron = (base / nombre.str()).string();
    vector<char> directorio(patron.begin(), patron.end());
    directorio.push_back('\0');
    const char* creado = mkdtemp(directorio.data());
    if (!creado) {
        throw system_error(errno, generic_category(), "No se pudo crear el directorio del registro");
    }
    return filesystem::absolute(creado) / "ejecucion.txt";
}
