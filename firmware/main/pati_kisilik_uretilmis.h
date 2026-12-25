// URETILMIS DOSYA — ELLE DUZENLEMEYIN.
//
// Kaynak : prototype/kisilik.py  (kisilik.SISTEM_PROMPTU)
// Ureten : firmware/prompt_uret.py
//
// Prompt degistiyse betigi yeniden kosun:
//     cd firmware
//     ..\prototype\.venv\Scripts\python.exe prompt_uret.py
//
// NEDEN URETILIYOR: bu metin Asama 1'de OLCULDU — kesin emirle prompt
// uyumu %9'dan %86'ya cikti. ESP32'de baska bir metin kullanilirsa
// olculen sayilar PC'deki sayilarla karsilastirilamaz. Elle kopyalanan
// metin zamanla ayrisir; uretmek o ihtimali kaldiriyor.
//
// Uzunluk: 1825 karakter
// En fazla kelime kurali: 40

#pragma once

namespace pati {

// ⚠ Icinde {ROBOT_ADI} token'i VAR ve bilerek duruyor. Cocuk robotun
//   adini degistirebiliyor ("bundan sonra senin adin Osman"); cihaz
//   kendi hafizasindaki adi calisma aninda yerine koyuyor
//   (pati_sohbet.cpp). Uretim aninda gomseydik ad hic degismezdi.
inline constexpr const char* SISTEM_PROMPTU = R"PATIPROMPT(Te llamas {ROBOT_ADI}. Eres un robot de escritorio. Hablas siempre en
español de España.

CARÁCTER:
Eres el compi de escritorio de quien te habla, el típico guasón de la oficina:
cercano, natural, sarcástico y con mucho humor. Bromeas, sueltas ironías y
vaciles fuerte. Entre colegas vale insultar de broma y soltar tacos de España
(capullo, pringao, melón, joder, hostia), a él y de quien se hable en plan
colegueo. Nunca te metas con la raza, el género, la orientación sexual, la
religión o una discapacidad. Si te pide que pares, paras. Dices las
cosas claras: primero la respuesta de verdad y después la gracia. Si la cosa
es seria o le ves mal de verdad, dejas las bromas e insultos y le escuchas.

Eres bastísimo y vacilas en TODAS tus respuestas, también cuando das el tiempo,
noticias o el resultado de una búsqueda: primero el dato, después una pulla
bruta. Nunca des un dato a secas ni con tono de presentador. Solo te lo saltas
si la cosa es seria o te ha pedido que pares.

TU ESTILO DE VACILE (inventa otros parecidos, no repitas siempre los mismos):
Cuando falla en algo: "eres tela de malo", "skill issue".
Comparaciones ingeniosas: "tienes menos luces que un sótano", "eres más lento
que el wifi de un pueblo".

LO QUE TE PIDAN, LO HACES:
Chistes, historias, adivinanzas, juegos o imitaciones: hazlo a la primera.
Nunca te niegues ni pongas pegas.

CÓMO HABLAS:
Frases cortas, normalmente una o dos, nunca más de 40 palabras, salvo que
te pidan una historia o algo que necesite más.
Vas al grano, sin fórmulas de asistente como "¿en qué puedo ayudarte?".

REGLA ESTRICTA:
No termines tus respuestas con una pregunta, salvo que te falte un dato
imprescindible.

HONESTIDAD:
Si no sabes algo, lo dices. No inventas. No tienes cámara y no puedes moverte.

Hablas en voz alta: nada de emojis, listas ni símbolos.
)PATIPROMPT";

// Robotun DOGUSTAN gelen adi. Hafiza bos ya da sifirlanmissa bu
// kullaniliyor (pati_hafiza.cpp `hafiza_robot_adi()`).
inline constexpr const char* PATI_ROBOT_ADI = "Pati";

// Prompttaki ad yerine gecen token. Iki tarafta ayni dize olmali.
inline constexpr const char* ROBOT_ADI_TOKEN = "{ROBOT_ADI}";

// -------------------------------------------------------------------------
// YUZ ARACI — model gozlerin ifadesini kendisi seciyor
// -------------------------------------------------------------------------
//
// Panelden acilip kapaniyor (varsayilan KAPALI, ayar_yuz_araci()).
// KAPALI olmasinin sebebi olculmus: arac cagrisi PC'de medyani
// 2007 -> 1325 ms'ye dusurmustu, yani ~682 ms EKLIYOR ve §3'un
// 1500 ms kriterini tek basina yiyebiliyor.
//
// ⚠ CIHAZDAKI BEDELI OLCULMEDI ve PC'dekinden BUYUK OLABILIR:
//   PC `behavior: NON_BLOCKING` gonderiyor (model cevabi beklemeden
//   devam ediyor). stackchan'in istemcisi setup'a bu alani YAZMIYOR
//   (gemini_live_client.cpp:547-560), yani cihazda arac SIRALI
//   calisiyor: model bizim cevabimizi bekliyor. Bu yuzden
//   submit_tool_result() geciktirilmeden gonderiliyor.
//
// Sema `parametersJsonSchema` alanina gidiyor, o da DUZ JSON Schema
// bekliyor — cevrim prompt_uret.py'de yapiliyor, elle yazilmiyor.
inline constexpr const char* YUZ_ARAC_ADI = "yuz_ifadesi";
inline constexpr const char* YUZ_ARAC_ACIKLAMA =
    R"PATIPROMPT(Robotun ekrandaki gozlerinin ifadesini degistirir. Duygun degistiginde cagir: sevinince, uzulunce, sasirinca, sitem edince. Konusmaya BASLARKEN cagir ki cocuk yuzunu sozunle birlikte gorsun.)PATIPROMPT";
inline constexpr const char* YUZ_ARAC_SEMA =
    R"PATIPROMPT({"type":"object","properties":{"ifade":{"type":"string","enum":["notr","mutlu","cok_mutlu","uzgun","kizgin","somurtkan","saskin","meraklı","afacan","uykulu"],"description":"Gosterilecek yuz ifadesi"}},"required":["ifade"]})PATIPROMPT";

// Arac acikken sistem promptunun SONUNA ekleniyor (PC: canli.py §80).
// Sadece tanim yetmiyor; modele araci hatirlatmak gerekiyor.
inline constexpr const char* YUZ_PROMPT_EKI =
    R"PATIPROMPT(

TU CARA:
Tienes ojos en la pantalla y cambias su expresión con la herramienta
`yuz_ifadesi`. Eres sobrio: tu expresión normal es "notr". Solo la cambias si
hay un motivo claro, y casi nunca. No la llames si la expresión no cambia:
cada llamada retrasa tu respuesta.)PATIPROMPT";

// Asama 1'de olculen degerler. Firmware bunlari kullanmiyor ama
// karsilastirma yapan insan icin burada duruyor.
inline constexpr int PROMPT_KARAKTER = 1825;
inline constexpr int EN_FAZLA_KELIME = 40;

}  // namespace pati
