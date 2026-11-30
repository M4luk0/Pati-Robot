# Robot de escritorio con Gemini Live — notas

## Objetivo
Robot de escritorio, gratis de usar, que habla
con Gemini Live directo desde un ESP32-S3.
Sin Raspberry, sin servidor, sin VPS.
Español, personalidad sarcástica pero cariñosa.

## Base de código
- Fork de Pati (General-dev-all/Pati-Robot), MIT.
- Rama devkit, etiqueta v2.2.8-devkit.
- La release v2.2.8 del original trae
  pati.bin y surum.json (firmware ya compilado).

## Hardware (pedido en Amazon)
- ESP32-S3-DevKitC-1 N16R8
- Micrófono INMP441
- Amplificador MAX98357A + altavoz 4 ohm 3 W
- Pantalla ST7789 1,54" 240x240 (7 pines)
- Protoboard 830, cables Dupont, pulsadores

## Gemini
- Modelo: gemini-3.8-live
- Cupo gratuito visto en AI Studio:
  RPM ilimitado, TPM 65k, RPD ilimitado
  (Google no garantiza los límites)
- Audio: entrada 16 kHz, salida 24 kHz, mono
- La clave se pone en el panel del robot.
  NUNCA se escribe en este repositorio.

## Cableado (firmware/main/pati_pinler.h)
Micrófono INMP441
- VDD -> 3V3 (con 5 V se quema)
- GND -> GND
- L/R -> GND
- SCK -> GPIO4, WS -> GPIO5, SD -> GPIO6
Amplificador MAX98357A
- VIN -> 5V, GND -> GND
- BCLK -> GPIO15, LRC -> GPIO16, DIN -> GPIO17
- GAIN y SD sin conectar
- Ningún cable del altavoz va a GND
Pantalla ST7789
- VCC -> 3V3 (no 5 V), GND -> GND
- SCL -> GPIO12, SDA -> GPIO11
- RES -> GPIO8, DC -> GPIO9
- BLK -> GPIO7 (si no, no hay luz)
- Sin pin CS (si tu módulo lo trae, a GND)
Comprobar al llegar: etiquetas de la pantalla
y de la placa contra estos números.

## Actualizaciones: riesgo
El firmware consulta por defecto
github.com/General-dev-all/Pati-Robot/
releases/latest/download/surum.json
(repo original, que ya no es devkit).
- Primera prueba: NO pulsar
  "comprobar actualizaciones" en el panel.
- Al compilar: cambiar
  CONFIG_PATI_GUNCELLEME_ADRESI a mi fork.
- Versiones con formato 2.3.0.
- En el fork, activar GitHub Actions a mano.

## Diseño
Estados: Dormido, Despertando, Activo,
Libre (vive), Somnoliento.
Despierta con "ok bravo", al entrar alguien
si la habitación estaba vacía (radar LD2450)
o con alertas críticas del PC.
No depende de que el PC esté encendido.
Va enchufado por USB.
Avisos propios (frases guardadas en flash):
- clave rechazada
- límite por minuto: "dame un minuto"
- límite diario: "por hoy no puedo más"
- sin red

## Funciones futuras (por fases)
1. Voz y cara
2. Estados y radar
3. Cabeza con servos
4. Supervisor del PC (agente propio, HTTP)
5. Domótica por HTTP, temporizadores,
   comprobar red y servidores, macros
Órdenes solo de una lista permitida;
confirmación por voz en lo delicado.

## "Ok bravo"
- ESP-SR: de pago y sin español. Descartado.
- microWakeWord: entrenar en Colab (~20 min).
- Integrarlo fuera de ESPHome: sin comprobar.
- Plan B: otra palabra, botón o radar.

## Pendiente
- Esperar piezas
- Instalar Git y ESP-IDF v5.5 (Windows)
- Primera prueba con pati.bin
- Traducir panel y prompt al español
- Compilar versión propia

## Compras futuras
Radar LD2450, 2 servos MG90S con pan-tilt,
fuente 5 V 3 A, condensador 470-1000 uF.
Segundo ESP32-S3 y altavoz de 40 mm,
solo si hace falta.
