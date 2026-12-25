#include "pati_modulos.hpp"

#include <cstddef>

#include <cJSON.h>
#include <esp_crt_bundle.h>
#include <esp_http_client.h>
#include <esp_log.h>

#include "pati_anahtar.hpp"
#include "pati_buscar.hpp"
#include "pati_perfil.hpp"
#include "pati_tiempo.hpp"

namespace pati {
namespace {

constexpr const char* ETIQUETA = "pati.modulos";
constexpr int MAXIMO_PROPIAS = 6;
constexpr std::size_t NOMBRE_MAXIMO = 40;
constexpr std::size_t RESPUESTA_MAXIMA = 600;
constexpr int ESPERA_HTTP_MS = 6000;

std::string campo_texto(const cJSON* o, const char* nombre)
{
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(o, nombre);
    return cJSON_IsString(v) ? v->valuestring : "";
}

std::string a_texto(cJSON* objeto)
{
    char* t = cJSON_PrintUnformatted(objeto);
    std::string s = t != nullptr ? t : R"({"error":"sin memoria"})";
    cJSON_free(t);
    cJSON_Delete(objeto);
    return s;
}

std::string fallo(const char* motivo)
{
    ESP_LOGW(ETIQUETA, "%s", motivo);
    cJSON* o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "error", motivo);
    return a_texto(o);
}

bool nombre_valido(const std::string& n)
{
    if (n.empty() || n.size() > NOMBRE_MAXIMO) return false;
    for (const char c : n) {
        const bool vale =
            (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
        if (!vale) return false;
    }
    return n != TIEMPO_NOMBRE && n != BUSCAR_NOMBRE && n != "yuz_ifadesi";
}

// El modelo solo puede rellenar huecos DESPUÉS del servidor: la dirección a
// la que se llama la decide siempre quien escribió la herramienta.
bool url_valida(const std::string& url)
{
    std::size_t inicio = 0;
    if (url.rfind("http://", 0) == 0) inicio = 7;
    else if (url.rfind("https://", 0) == 0) inicio = 8;
    else return false;
    const std::size_t barra = url.find('/', inicio);
    const std::size_t hueco = url.find('{');
    return hueco == std::string::npos
           || (barra != std::string::npos && hueco > barra);
}

std::string codificar(const std::string& s)
{
    static const char* const HEX = "0123456789ABCDEF";
    std::string r;
    for (const char ch : s) {
        const auto c = static_cast<unsigned char>(ch);
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
            || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.'
            || c == '~') {
            r += ch;
        } else {
            r += '%';
            r += HEX[c >> 4];
            r += HEX[c & 15];
        }
    }
    return r;
}

std::string rellenar(std::string url, const cJSON* parametros,
                     const std::string& argumentos_json)
{
    cJSON* a = cJSON_Parse(argumentos_json.c_str());
    const cJSON* p = nullptr;
    cJSON_ArrayForEach(p, parametros) {
        std::string valor;
        const cJSON* v = cJSON_GetObjectItemCaseSensitive(a, p->string);
        if (cJSON_IsString(v)) {
            valor = v->valuestring;
        } else if (v != nullptr) {
            char* t = cJSON_PrintUnformatted(v);
            if (t != nullptr) valor = t;
            cJSON_free(t);
        }
        const std::string hueco = std::string("{") + p->string + "}";
        const std::string puesto = codificar(valor);
        for (std::size_t i = url.find(hueco); i != std::string::npos;
             i = url.find(hueco, i + puesto.size())) {
            url.replace(i, hueco.size(), puesto);
        }
    }
    cJSON_Delete(a);
    return url;
}

esp_err_t al_recibir(esp_http_client_event_t* e)
{
    if (e->event_id != HTTP_EVENT_ON_DATA) return ESP_OK;
    auto* cuerpo = static_cast<std::string*>(e->user_data);
    // Lo que no cabe se descarta: al modelo le basta con el principio.
    const std::size_t libre = RESPUESTA_MAXIMA - cuerpo->size();
    const auto n = static_cast<std::size_t>(e->data_len);
    cuerpo->append(static_cast<const char*>(e->data), n < libre ? n : libre);
    return ESP_OK;
}

std::string llamar(const std::string& url)
{
    std::string cuerpo;
    esp_http_client_config_t cfg{};
    cfg.url = url.c_str();
    cfg.crt_bundle_attach = esp_crt_bundle_attach;
    cfg.timeout_ms = ESPERA_HTTP_MS;
    cfg.buffer_size_tx = 1024;
    cfg.event_handler = al_recibir;
    cfg.user_data = &cuerpo;

    esp_http_client_handle_t h = esp_http_client_init(&cfg);
    if (h == nullptr) return fallo("sin memoria");
    const esp_err_t err = esp_http_client_perform(h);
    const int codigo = esp_http_client_get_status_code(h);
    esp_http_client_cleanup(h);
    if (err != ESP_OK) return fallo("no se pudo conectar");

    // Solo ASCII imprimible y UTF-8 de páginas normales: se quitan los
    // caracteres de control, que no aportan nada.
    for (char& c : cuerpo) {
        if (static_cast<unsigned char>(c) < 0x20) c = ' ';
    }
    // No dejar un carácter UTF-8 a medias al final.
    while (!cuerpo.empty()
           && (static_cast<unsigned char>(cuerpo.back()) & 0x80) != 0) {
        cuerpo.pop_back();
    }

    cJSON* o = cJSON_CreateObject();
    cJSON_AddNumberToObject(o, "codigo", codigo);
    cJSON_AddStringToObject(o, "respuesta", cuerpo.c_str());
    return a_texto(o);
}

// La lista de herramientas propias ya revisada (o vacía).
cJSON* propias()
{
    const std::string json = perfil_leer(Perfil::Herramientas);
    if (json.empty() || modulos_revisar(json) != nullptr) return nullptr;
    return cJSON_Parse(json.c_str());
}

std::string esquema_de(const cJSON* parametros)
{
    cJSON* e = cJSON_CreateObject();
    cJSON_AddStringToObject(e, "type", "object");
    cJSON* props = cJSON_AddObjectToObject(e, "properties");
    const cJSON* p = nullptr;
    cJSON_ArrayForEach(p, parametros) {
        cJSON* uno = cJSON_AddObjectToObject(props, p->string);
        cJSON_AddStringToObject(uno, "type", "string");
        cJSON_AddStringToObject(uno, "description",
                                cJSON_IsString(p) ? p->valuestring : "");
    }
    return a_texto(e);
}

}  // namespace

const char* modulos_revisar(const std::string& json)
{
    cJSON* lista = cJSON_Parse(json.c_str());
    const char* mal = nullptr;
    if (!cJSON_IsArray(lista)) {
        mal = "no es una lista JSON: tiene que ir entre [ ]";
    } else if (cJSON_GetArraySize(lista) > MAXIMO_PROPIAS) {
        mal = "como mucho 6 herramientas";
    } else {
        std::vector<std::string> vistos;
        const cJSON* h = nullptr;
        cJSON_ArrayForEach(h, lista) {
            const std::string nombre = campo_texto(h, "nombre");
            const cJSON* par =
                cJSON_GetObjectItemCaseSensitive(h, "parametros");
            if (!nombre_valido(nombre)) {
                mal = "nombre no valido: minusculas, numeros y _";
            } else if (campo_texto(h, "descripcion").empty()) {
                mal = "a una herramienta le falta la descripcion";
            } else if (!url_valida(campo_texto(h, "url"))) {
                mal = "url no valida: http(s):// y los {huecos} tras la /";
            } else if (par != nullptr && !cJSON_IsObject(par)) {
                mal = "parametros tiene que ir entre { }";
            }
            for (const auto& v : vistos) {
                if (v == nombre) mal = "hay dos con el mismo nombre";
            }
            if (mal != nullptr) break;
            vistos.push_back(nombre);
        }
    }
    cJSON_Delete(lista);
    return mal;
}

Catalogo modulos_catalogo()
{
    Catalogo c;

    // EL TIEMPO: siempre disponible.
    c.modulos.push_back({TIEMPO_NOMBRE, TIEMPO_DESCRIPCION, TIEMPO_ESQUEMA});
    c.prompt += TIEMPO_PROMPT_EKI;

    // BUSCAR: solo si hay clave de Tavily en el panel.
    if (!buscar_clave_al().empty()) {
        c.modulos.push_back(
            {BUSCAR_NOMBRE, BUSCAR_DESCRIPCION, BUSCAR_ESQUEMA});
        c.prompt += BUSCAR_PROMPT_EKI;
    } else {
        c.prompt += SIN_BUSCAR_PROMPT_EKI;
    }

    // Las herramientas propias del panel.
    cJSON* lista = propias();
    std::string nombres;
    const cJSON* h = nullptr;
    cJSON_ArrayForEach(h, lista) {
        const std::string nombre = campo_texto(h, "nombre");
        c.modulos.push_back(
            {nombre, campo_texto(h, "descripcion"),
             esquema_de(cJSON_GetObjectItemCaseSensitive(h, "parametros"))});
        nombres += (nombres.empty() ? "" : ", ") + nombre;
    }
    cJSON_Delete(lista);
    if (!nombres.empty()) {
        c.prompt += "\n\nTUS HERRAMIENTAS:\nTienes además: " + nombres
                    + ". Úsalas cuando te lo pidan. Si devuelven un error, "
                      "dilo y no des nada por hecho.";
    }
    return c;
}

bool modulos_tiene(const std::string& nombre)
{
    if (nombre == TIEMPO_NOMBRE || nombre == BUSCAR_NOMBRE) return true;
    bool esta = false;
    cJSON* lista = propias();
    const cJSON* h = nullptr;
    cJSON_ArrayForEach(h, lista) {
        if (campo_texto(h, "nombre") == nombre) esta = true;
    }
    cJSON_Delete(lista);
    return esta;
}

std::string modulos_ejecutar(const std::string& nombre,
                             const std::string& argumentos_json)
{
    if (nombre == TIEMPO_NOMBRE) return tiempo_consultar(argumentos_json);
    if (nombre == BUSCAR_NOMBRE) return buscar_consultar(argumentos_json);

    std::string url;
    cJSON* lista = propias();
    const cJSON* h = nullptr;
    cJSON_ArrayForEach(h, lista) {
        if (campo_texto(h, "nombre") != nombre) continue;
        url = rellenar(campo_texto(h, "url"),
                       cJSON_GetObjectItemCaseSensitive(h, "parametros"),
                       argumentos_json);
    }
    cJSON_Delete(lista);
    if (url.empty()) return fallo("esa herramienta ya no existe");
    ESP_LOGI(ETIQUETA, "llamando a %s", nombre.c_str());
    return llamar(url);
}

}  // namespace pati
