#include "terminal.h"

#include <charconv>
#include <iostream>
#include <limits>
#include <string_view>

using namespace std;

namespace {
string_view recortar(string_view texto) {
    const char* espacios = " \t\r\n\f\v";
    auto inicio = texto.find_first_not_of(espacios);
    if (inicio == string_view::npos) {
        return {};
    }
    return texto.substr(inicio, texto.find_last_not_of(espacios) - inicio + 1);
}

const char* convertirTamano(string_view texto, string_view unidadPorDefecto, uint64_t& bytes) {
    texto = recortar(texto);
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

    auto unidad = recortar(texto.substr(resultado.ptr - texto.data()));
    if (unidad.empty()) {
        unidad = unidadPorDefecto;
    }
    uint64_t factor = 1;
    if (unidad == "KB") {
        factor = 1024;
    } else if (unidad == "MB") {
        factor = 1024 * 1024;
    } else if (unidad == "GB") {
        factor = 1024 * 1024 * 1024;
    } else if (unidad != "B") {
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
}

bool leerConfiguracion(Configuracion& config) {
    if (!pedirTamano("Tamaño del disco", "MB", config.discoBytes)) {
        return false;
    }
    do {
        if (!pedirTamano("Tamaño de bloque", "KB", config.bloqueBytes)) {
            return false;
        }
        if (config.bloqueBytes <= config.discoBytes) {
            break;
        }
        cout << "Error: el bloque debe caber en el disco.\n";
    } while (true);

    string linea;
    do {
        cout << "Método de asignación (contigua, enlazada o indexada): ";
        if (!getline(cin, linea)) {
            return false;
        }
        config.metodo = recortar(linea);
        if (config.metodo == "contigua" || config.metodo == "enlazada" || config.metodo == "indexada") {
            break;
        }
        cout << "Error: método de asignación desconocido.\n";
    } while (true);

    if (!pedirTamano("Tamaño mínimo de archivo", "KB", config.minimoBytes)) {
        return false;
    }
    while (pedirTamano("Tamaño máximo de archivo", "KB", config.maximoBytes)) {
        if (config.maximoBytes >= config.minimoBytes) {
            return true;
        }
        cout << "Error: el máximo debe ser mayor o igual al mínimo.\n";
    }
    return false;
}
