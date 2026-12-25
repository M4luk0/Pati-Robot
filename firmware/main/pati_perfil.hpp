// Configuración editable desde el panel, sin recompilar: la personalidad y
// las herramientas propias. Se guarda en NVS y se tiene copia en RAM.
//
// perfil_cargar() y perfil_guardar() tocan la flash: llamarlas solo desde
// tareas con la pila en RAM interna (arranque y panel), nunca desde la tarea
// de consultas (pati_tiempo).

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace pati {

enum class Perfil { Personalidad, Herramientas };

inline constexpr std::size_t PERSONALIDAD_MAXIMO = 5000;  // bytes
inline constexpr std::size_t HERRAMIENTAS_MAXIMO = 2000;

// Se puede llamar varias veces.
void perfil_cargar();

// Vacío = no hay nada propio (se usa lo de fábrica).
std::string perfil_leer(Perfil campo);

// Vacío = borrar. false = demasiado largo o no se pudo guardar.
bool perfil_guardar(Perfil campo, const std::string& valor);

void perfil_borrar_todo();

// Cambia cada vez que se guarda algo: sirve para abrir una sesión nueva.
std::uint32_t perfil_version();

}  // namespace pati
