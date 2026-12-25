// Contraseña del panel web.
//
// Sin contraseña guardada el panel queda abierto, como antes. Con ella, el
// navegador la pide (HTTP Basic; el usuario puede ser cualquiera).
//
// SI SE OLVIDA: cuando el robot no encuentra tu Wi-Fi abre su propia red, y
// ahí el panel no pide contraseña. Basta apagar el router un momento.
//
// OJO: viaja por HTTP sin cifrar. Protege de curiosos en casa, no de alguien
// que esté espiando la red.

#pragma once

#include <string>

#include <esp_http_server.h>

namespace pati {

bool clave_activa();

// Vacía = quitarla. false = longitud no válida (4 a 64) o no se pudo guardar.
bool clave_yaz(const std::string& nueva);

// true si la petición puede pasar. Si no, ya ha respondido 401.
bool clave_comprobar(httpd_req_t* r);

}  // namespace pati
