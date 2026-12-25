// Módulos: cada función que Gemini puede usar (nombre, descripción,
// parámetros y acción).
//
// AÑADIR UNA FUNCIÓN EN C++: escribir su módulo (como pati_buscar) y añadir
// una entrada en modulos_catalogo() y en modulos_ejecutar().
//
// SIN PROGRAMAR: las herramientas que solo llaman a una dirección web se
// definen en el panel, en JSON:
//
//   [{"nombre": "luz_salon",
//     "descripcion": "Enciende o apaga la luz del salón",
//     "url": "http://192.168.1.50/luz?estado={estado}",
//     "parametros": {"estado": "on u off"}}]

#pragma once

#include <string>
#include <vector>

namespace pati {

struct Modulo {
    std::string nombre;
    std::string descripcion;
    std::string esquema;  // JSON Schema de los parámetros
};

struct Catalogo {
    std::vector<Modulo> modulos;
    std::string prompt;  // lo que se añade a las instrucciones
};

// Los módulos disponibles ahora mismo.
Catalogo modulos_catalogo();

bool modulos_tiene(const std::string& nombre);

// BLOQUEA (hace peticiones web): llamar solo desde la tarea de consultas.
std::string modulos_ejecutar(const std::string& nombre,
                             const std::string& argumentos_json);

// nullptr si el JSON de herramientas vale; si no, qué está mal.
const char* modulos_revisar(const std::string& json);

}  // namespace pati
