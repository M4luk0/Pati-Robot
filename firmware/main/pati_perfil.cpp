#include "pati_perfil.hpp"

#include <atomic>
#include <mutex>

#include <nvs.h>

namespace pati {
namespace {

constexpr const char* ESPACIO = "perfil";

std::mutex g_cerrojo;
std::string g_valor[2];
std::atomic<std::uint32_t> g_version{0};
bool g_cargado = false;

const char* clave_de(Perfil c)
{
    return c == Perfil::Personalidad ? "personalidad" : "herramientas";
}

std::string leer_nvs(nvs_handle_t h, Perfil c)
{
    std::size_t n = 0;
    if (nvs_get_blob(h, clave_de(c), nullptr, &n) != ESP_OK || n == 0) {
        return {};
    }
    std::string s(n, '\0');
    if (nvs_get_blob(h, clave_de(c), s.data(), &n) != ESP_OK) return {};
    return s;
}

}  // namespace

void perfil_cargar()
{
    std::lock_guard<std::mutex> k(g_cerrojo);
    if (g_cargado) return;
    g_cargado = true;
    nvs_handle_t h = 0;
    if (nvs_open(ESPACIO, NVS_READONLY, &h) != ESP_OK) return;
    g_valor[0] = leer_nvs(h, Perfil::Personalidad);
    g_valor[1] = leer_nvs(h, Perfil::Herramientas);
    nvs_close(h);
}

std::string perfil_leer(Perfil campo)
{
    std::lock_guard<std::mutex> k(g_cerrojo);
    return g_valor[static_cast<int>(campo)];
}

bool perfil_guardar(Perfil campo, const std::string& valor)
{
    const std::size_t maximo = campo == Perfil::Personalidad
                                   ? PERSONALIDAD_MAXIMO
                                   : HERRAMIENTAS_MAXIMO;
    if (valor.size() > maximo) return false;

    std::lock_guard<std::mutex> k(g_cerrojo);
    nvs_handle_t h = 0;
    if (nvs_open(ESPACIO, NVS_READWRITE, &h) != ESP_OK) return false;
    esp_err_t e = valor.empty()
                      ? nvs_erase_key(h, clave_de(campo))
                      : nvs_set_blob(h, clave_de(campo), valor.data(),
                                     valor.size());
    if (e == ESP_ERR_NVS_NOT_FOUND) e = ESP_OK;  // no había nada que borrar
    if (e == ESP_OK) e = nvs_commit(h);
    nvs_close(h);
    if (e != ESP_OK) return false;

    g_valor[static_cast<int>(campo)] = valor;
    ++g_version;
    return true;
}

void perfil_borrar_todo()
{
    perfil_guardar(Perfil::Personalidad, "");
    perfil_guardar(Perfil::Herramientas, "");
}

std::uint32_t perfil_version() { return g_version.load(); }

}  // namespace pati
