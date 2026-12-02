#include "terminal.h"
#include "asignacion.h"

#include <cctype>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

using namespace std;

namespace {

string_view recortarEspacios(string_view texto) {
    const char* espacios = " \t\r\n\f\v";
    auto inicio = texto.find_first_not_of(espacios);
    if (inicio == string_view::npos) {
        return {};
    }
    return texto.substr(inicio, texto.find_last_not_of(espacios) - inicio + 1);
}

string aMinusculas(string_view texto) {
    string resultado(texto);
    for (char& caracter : resultado) {
        caracter = static_cast<char>(tolower(static_cast<unsigned char>(caracter)));
    }
    return resultado;
}

const char* convertirTamano(string_view texto, string_view unidadPorDefecto, uint64_t& bytes) {
    texto = recortarEspacios(texto);
    if (texto.empty() || texto.front() < '0' || texto.front() > '9') {
        return "ingrese un entero positivo, por ejemplo 256 KB.";
    }

    uint64_t cantidad;
    auto fin = texto.data() + texto.size();
    auto resultado = from_chars(texto.data(), fin, cantidad);
    if (resultado.ec == errc::result_out_of_range) {
        return "la cantidad excede el tamaño máximo representable.";
    }
    if (cantidad == 0) {
        return "el tamaño debe ser mayor que cero.";
    }

    const string_view sufijo = recortarEspacios(texto.substr(resultado.ptr - texto.data()));
    const string unidad = aMinusculas(sufijo.empty() ? unidadPorDefecto : sufijo);
    uint64_t factor = 1;
    if (unidad == "kb") {
        factor = 1024;
    } else if (unidad == "mb") {
        factor = 1024 * 1024;
    } else if (unidad == "gb") {
        factor = 1024 * 1024 * 1024;
    } else if (unidad != "b") {
        return "unidad o texto inválido. Use B, KB, MB o GB.";
    }

    if (cantidad > numeric_limits<uint64_t>::max() / factor) {
        return "la conversión a bytes excede el tamaño máximo representable.";
    }
    bytes = cantidad * factor;
    return nullptr;
}

bool pedirTamano(const char* campo, const char* unidad, uint64_t& bytes) {
    string linea;
    while (cout << campo << " (" << unidad << " por defecto): " && getline(cin, linea)) {
        const char* error = convertirTamano(linea, unidad, bytes);
        if (!error) {
            return true;
        }
        cout << "Error: " << error << '\n';
    }
    return false;
}

bool pedirBloque(Configuracion& configuracion) {
    while (pedirTamano("Tamaño de bloque", "KB", configuracion.bloqueBytes)) {
        if (configuracion.bloqueBytes <= configuracion.discoBytes) {
            return true;
        }
        cout << "Error: el bloque debe caber en el disco.\n";
    }
    return false;
}

bool pedirMetodo(Configuracion& configuracion) {
    string linea;
    while (cout << "Método de asignación (contigua, enlazada o indexada): " && getline(cin, linea)) {
        configuracion.metodo = aMinusculas(recortarEspacios(linea));
        if (configuracion.metodo == "contigua" || configuracion.metodo == "enlazada" ||
            configuracion.metodo == "indexada") {
            if (configuracion.metodo == "enlazada" && configuracion.discoBytes < 5) {
                cout << "Error: enlazada requiere un disco de al menos 5 B. Elija otro método.\n";
            } else if (configuracion.metodo == "indexada" && configuracion.discoBytes < 16) {
                cout << "Error: indexada requiere al menos 16 B para un bloque índice y uno de datos. Elija otro método.\n";
            } else {
                return true;
            }
        } else {
            cout << "Error: método de asignación desconocido.\n";
        }
    }
    return false;
}

uint64_t capacidadArchivo(const Configuracion& configuracion) {
    const uint64_t bloque = configuracion.bloqueBytes;
    const uint64_t bloques = configuracion.discoBytes / bloque;
    if (configuracion.metodo == "enlazada") {
        return capacidadEnlazada(bloque, bloques);
    }
    if (configuracion.metodo == "indexada") {
        const uint64_t capacidad = capacidadIndexada(bloque, bloques);
        if (capacidad == 0) {
            throw invalid_argument("Indexada requiere espacio para un bloque índice y uno de datos.");
        }
        return capacidad;
    }
    return bloques * bloque;
}

}

bool leerConfiguracion(Configuracion& configuracion) {
    if (!pedirTamano("Tamaño del disco", "MB", configuracion.discoBytes) ||
        !pedirBloque(configuracion) || !pedirMetodo(configuracion)) {
        return false;
    }

    uint64_t capacidad;
    while (true) {
        try {
            capacidad = capacidadArchivo(configuracion);
            break;
        } catch (const invalid_argument& error) {
            cout << "Error: " << error.what() << '\n';
            if (!pedirBloque(configuracion)) {
                return false;
            }
        }
    }

    do {
        if (!pedirTamano("Tamaño mínimo de archivo", "KB", configuracion.minimoBytes)) {
            return false;
        }
        if (configuracion.minimoBytes > capacidad) {
            cout << "Error: el mínimo supera la capacidad útil del disco vacío (" << capacidad << " B).\n";
        }
    } while (configuracion.minimoBytes > capacidad);

    while (pedirTamano("Tamaño máximo de archivo", "KB", configuracion.maximoBytes)) {
        if (configuracion.maximoBytes >= configuracion.minimoBytes) {
            return true;
        }
        cout << "Error: el máximo debe ser mayor o igual al mínimo.\n";
    }
    return false;
}
