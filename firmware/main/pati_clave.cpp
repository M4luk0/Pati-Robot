#include "pati_clave.hpp"

#include <cstring>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <mbedtls/base64.h>
#include <nvs.h>

#include "pati_ag.hpp"

namespace pati {
namespace {

constexpr const char* ESPACIO = "panel";
constexpr const char* CAMPO = "clave";
constexpr std::size_t MINIMO = 4;
constexpr std::size_t MAXIMO = 64;

std::string leer()
{
    nvs_handle_t h = 0;
    if (nvs_open(ESPACIO, NVS_READONLY, &h) != ESP_OK) return {};
    char texto[MAXIMO + 1] = {};
    std::size_t n = sizeof(texto);
    const esp_err_t e = nvs_get_str(h, CAMPO, texto, &n);
    nvs_close(h);
    return e == ESP_OK ? std::string(texto) : std::string();
}

// Compara sin cortar en la primera diferencia, para que el tiempo de
// respuesta no vaya revelando la contraseña letra a letra.
bool iguales(const std::string& a, const std::string& b)
{
    unsigned char dif = a.size() == b.size() ? 0 : 1;
    for (std::size_t i = 0; i < a.size(); ++i) {
        dif |= static_cast<unsigned char>(a[i] ^ (i < b.size() ? b[i] : 0));
    }
    return dif == 0;
}

bool coincide(httpd_req_t* r, const std::string& clave, bool& enviada)
{
    char cabecera[200] = {};
    if (httpd_req_get_hdr_value_str(r, "Authorization", cabecera,
                                    sizeof(cabecera)) != ESP_OK) {
        return false;
    }
    enviada = true;
    if (std::strncmp(cabecera, "Basic ", 6) != 0) return false;

    unsigned char plano[160] = {};
    std::size_t n = 0;
    if (mbedtls_base64_decode(plano, sizeof(plano), &n,
            reinterpret_cast<const unsigned char*>(cabecera + 6),
            std::strlen(cabecera + 6)) != 0) {
        return false;
    }
    const std::string par(reinterpret_cast<const char*>(plano), n);
    const auto dos_puntos = par.find(':');
    if (dos_puntos == std::string::npos) return false;
    return iguales(par.substr(dos_puntos + 1), clave);
}

}  // namespace

bool clave_activa()
{
    return !leer().empty();
}

bool clave_yaz(const std::string& nueva)
{
    if (!nueva.empty() && (nueva.size() < MINIMO || nueva.size() > MAXIMO)) {
        return false;
    }
    nvs_handle_t h = 0;
    if (nvs_open(ESPACIO, NVS_READWRITE, &h) != ESP_OK) return false;
    esp_err_t e = nueva.empty() ? nvs_erase_key(h, CAMPO)
                                : nvs_set_str(h, CAMPO, nueva.c_str());
    if (e == ESP_ERR_NVS_NOT_FOUND) e = ESP_OK;   // no había nada que borrar
    if (e == ESP_OK) e = nvs_commit(h);
    nvs_close(h);
    return e == ESP_OK;
}

bool clave_comprobar(httpd_req_t* r)
{
    // En la red propia del robot no se pide: es la salida si se olvida.
    if (ag_durumu() == AgDurumu::Kurulum) return true;

    const std::string clave = leer();
    if (clave.empty()) return true;

    bool enviada = false;
    if (coincide(r, clave, enviada)) return true;

    // Frena el probar contraseñas una tras otra.
    if (enviada) vTaskDelay(pdMS_TO_TICKS(1000));

    httpd_resp_set_status(r, "401 Unauthorized");
    httpd_resp_set_hdr(r, "WWW-Authenticate",
                       "Basic realm=\"Robot\", charset=\"UTF-8\"");
    httpd_resp_send(r, nullptr, 0);
    return false;
}

}  // namespace pati
