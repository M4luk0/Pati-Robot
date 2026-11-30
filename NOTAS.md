# Robot de escritorio con Gemini Live — notas
(Es público: NUNCA escribir aquí claves
ni contraseñas. Este mismo texto se pega
entero al empezar un chat nuevo.)

## Cómo quiero que me ayudes
- Soy novato en electrónica y firmware.
- PC con Windows, móvil Android.
- Explica en español, extenso y paso a
  paso, una cosa cada vez.
- No abras alternativas nuevas si no te
  las pido; lo descartado está abajo.
- Todo lo que propongas debe respetar el
  apartado "Escalable y modificable".
- Como no puedes escribirme tú primero,
  al empezar recuérdame lo pendiente
  (instalar Git y ESP-IDF, "ok bravo") y
  dime cuándo toca comprar piezas.
- Si nos atascamos tras dos intentos,
  dime si conviene un modelo más potente.
- Una fase se da por cerrada cuando se
  cumplen sus criterios de éxito.
- Cuando decidamos algo importante, dame
  este archivo entero actualizado.

## Reglas para el asistente
- Di siempre qué has comprobado y qué es
  suposición tuya. No des por hecho que
  algo funciona sin haberlo verificado.
- Si dudas o no sabes, dilo.
- Antes de pedirme grabar, borrar o
  ejecutar algo, explícame qué hace.
- No me pidas pegar claves ni archivos
  enteros: solo el error o las líneas
  relevantes.
- Revisa lo que dices contra este archivo
  (hay decisiones antiguas descartadas).

## Objetivo
Robot de escritorio con ESP32-S3 que
habla con Gemini Live directo: sin
Raspberry, servidor ni VPS. Gratis de
usar (sin cuotas; solo el coste de
montarlo; presupuesto máximo 200 € por
robot). Español, personalidad sarcástica
pero cariñosa, ojos animados y cabeza
que me sigue. Replicable: cada amigo con
su robot, su clave de Gemini y su
configuración. Cada clave, en su propio
proyecto de Google (el cupo es por
proyecto).

## Escalable y modificable (requisito clave)
Debe ser fácil añadir funciones y cambiar
cosas sin tocar el núcleo:
1. Una función = un módulo pequeño con
   interfaz común (nombre, descripción
   para Gemini, parámetros, acción).
   Añadir una es añadir un módulo y
   registrarlo.
2. Las herramientas sencillas (llamar a
   una URL con parámetros) se definen en
   un archivo de configuración JSON,
   editable desde el panel web, SIN
   recompilar.
3. Todo lo ajustable vive en la
   configuración, no en el código:
   nombre, personalidad (prompt), voz,
   idioma, zona horaria, tiempos de
   reposo y de "vida", umbrales del PC,
   frases de aviso, palabra de
   activación.
4. Módulos opcionales con interruptor
   (radar, servos, cámara, agente del PC,
   domótica, recordatorios). Si falta
   uno, el robot sigue funcionando.
5. El proveedor de IA va detrás de una
   interfaz: hoy Gemini Live; plan B por
   HTTPS (voz a texto, modelo y voz),
   intercambiable sin reescribir el resto.
6. Hardware y pines en un solo archivo
   (estilo pati_pinler.h), con perfiles
   para cambiar de placa o de cableado.
7. Replicar para un amigo: mismo firmware
   para todos; cada uno importa y exporta
   su perfil (JSON) desde el panel:
   nombre, personalidad, herramientas,
   umbrales, palabra de activación.
8. Agentes externos (PC, servidores,
   scripts): protocolo HTTP simple y
   documentado (un punto para avisos y
   otro para órdenes), para añadir otros
   con poco código.
9. Seguridad: solo órdenes de una lista
   permitida; confirmación por voz en lo
   delicado; claves solo en el panel.
10. Mantenimiento: código modular y
   comentado en español; versiones con
   formato 2.3.0; releases automáticas
   desde mi fork con GitHub Actions;
   guía de montaje y de configuración
   en español para mis amigos.

## Cómo trabajamos (método)
- Ciclo: editar un poco, compilar, grabar
  por USB y probar. Un cambio cada vez.
- Tras cada cambio que funcione, guardar
  en Git (commit) con una nota breve: es
  la red de seguridad para volver atrás.
- No hace falta saber C++: lo hacemos
  juntos y me explicas cada cambio.
- Modelo recomendado para el chat:
  Sonnet 5.5 a esfuerzo medio; Opus solo
  para fallos difíciles.

## Base de código
- Mi fork de Pati
  (General-dev-all/Pati-Robot, MIT).
- Rama devkit, etiqueta v2.2.8-devkit.
- La etiqueta devkit es de verano de 2026
  y ya no se mantiene: comprobar qué
  versión de ESP-IDF pide.
- Licencia: conservar el aviso MIT y la
  atribución a Pati; revisar las
  licencias de otros componentes.
- La release v2.2.8 del repo ORIGINAL
  trae pati.bin y surum.json.
- Mi fork no tiene releases.
- Node.js no hace falta (solo plan B).

## Gemini
- Modelo: gemini-3.8-live (Extended
  Thinking tiene los mismos límites).
- Cupo en AI Studio: RPM y RPD
  ilimitados, TPM 65k. No garantizado.
- Probado en AI Studio: busca en Google,
  español y voz bien, rápido, sin cortes.
- Conexión de unos 10 min y audio de
  unos 15: sesiones cortas, cerrar tras
  un silencio, reconectar si hace falta.
- Es probable que el contexto acumulado
  cuente en cada turno: medir el uso.
- Audio: entrada 16 kHz, salida 24 kHz.
- La clave se mete en el panel del robot.

## Privacidad
- El audio de las conversaciones va a
  Google. La palabra de activación se
  detecta en el chip: no sale audio
  antes de decirla.
- Mitigaciones previstas: LED encendido
  mientras se envía audio y botón de
  silencio que corte el micrófono.
- Revisar los términos de la capa
  gratuita sobre el uso de los datos.

## Hardware (pedido en Amazon; comprobar
los modelos exactos al llegar)
- ESP32-S3-DevKitC-1 N16R8
- Micrófono INMP441
- Amplificador MAX98357A
- Altavoz 4 ohm, 3 W
- Pantalla ST7789 1,54", 240x240
- Protoboard, cables Dupont, pulsadores
- Ya tengo: destornillador de precisión,
  cable USB-C de datos, cuenta de GitHub.
- Alimentación: cargador USB de 5 V y 2 A
  (el USB del PC, solo para pruebas).
- Wi-Fi: el ESP32 solo usa 2,4 GHz.
- Grabar por el puerto USB-C marcado
  UART. Si Windows no reconoce la placa,
  instalar el driver del puerto UART.

## Cableado (firmware/main/pati_pinler.h)
Micro: VDD 3V3 (con 5 V se quema), GND,
 L/R a GND, SCK 4, WS 5, SD 6.
Ampli: VIN 5V, GND, BCLK 15, LRC 16,
 DIN 17. GAIN y SD sin conectar.
 Ningún cable del altavoz a GND.
Pantalla: VCC 3V3 (no 5 V), GND,
 SCL 12, SDA 11, RES 8, DC 9,
 BLK 7 (sin él no hay luz).
 Sin pin CS (si el módulo lo trae, a GND).
No usar: 35, 36, 37 (PSRAM), 19, 20
 (USB), 43, 44 (UART), 0, 45, 46.
LED RGB de la placa: GPIO48.
Mi pantalla es de 1,54" y la original de
1,3". Al llegar, comparar las etiquetas
de la pantalla y de la placa con estos
números. GND: usar el carril de la
protoboard. Si hay ruido en la pantalla,
bajar la velocidad SPI (empieza en 40 MHz).

## Primera grabación y primera prueba
- pati.bin de la release es la imagen de
  la aplicación para actualizar por wifi.
  En una placa en blanco probablemente no
  basta (faltan bootloader y tabla de
  particiones).
- Plan: compilar la etiqueta devkit tal
  cual con ESP-IDF y grabarla por USB
  (idf.py flash), salvo que la guía de la
  rama devkit traiga una imagen completa.
- Esperable en la primera prueba: panel
  en turco, personalidad infantil y un
  modelo de Gemini posiblemente antiguo.

## Actualizaciones (riesgo)
El firmware consulta por defecto
github.com/General-dev-all/Pati-Robot/
releases/latest/download/surum.json
(repo original; ya no es devkit).
Solo actualiza si alguien pulsa el botón
del panel.
- Primera prueba: NO pulsar "comprobar
  actualizaciones".
- Al compilar mi versión: cambiar
  CONFIG_PATI_GUNCELLEME_ADRESI a mi fork.
- En mi fork, activar GitHub Actions a mano.

## Diseño
- Estados: Dormido, Despertando, Activo,
  Libre (vive un buen rato, configurable,
  p. ej. 30-60 min), Somnoliento.
- Despierta con "ok bravo", al entrar
  alguien si la habitación estaba vacía
  (radar LD2450), con recordatorios y con
  alertas críticas del PC.
- Radar: usar zona de puerta y persistencia
  larga; necesita 5 V estables. Si falla
  mucho: sensor PIR o botón.
- Cabeza: 2 servos pan-tilt guiados por la
  posición que da el radar; cámara
  opcional más adelante.
- No depende de que el PC esté encendido.
  Va enchufado por USB.
- No escucha mientras habla (eco).
- Memoria entre conversaciones: notas
  cortas guardadas en el chip.
- Según un comentario del código, Pati no
  muestra texto en pantalla (decisión de
  su autor, no un límite técnico). Avisos
  sin cupo ni red: animación y sonido;
  el texto exige añadir una fuente.
- Avisos propios con frases grabadas en
  el chip: clave rechazada, "dame un
  minuto" (límite por minuto), "por hoy
  no puedo más" (límite diario), sin red.
- Seguridad del panel web: contraseña o
  PIN, solo red local.

## Recordatorios y temporizadores
- Por voz: "recuérdame en 20 minutos...",
  "avísame a las 18:00...", pomodoro.
- Gemini llama a una herramienta; el robot
  los guarda en el chip (sobreviven a
  reinicios) y ajusta la hora por internet
  (zona horaria configurable).
- Por voz: listar y cancelar.
- Si duerme, se despierta a la hora.
- Los dice con Gemini; si no hay cupo o
  red: animación y sonido (o texto, si se
  añade la fuente).
- También gestionables desde el panel web.

## Funciones posteriores (por fases)
- Supervisor del PC: agente propio en el
  PC (Python) que manda datos por HTTP.
  Temperaturas con LibreHardwareMonitor.
  Si algo es anormal, el robot se pone
  nervioso y avisa. Guarda la última
  lectura; si dejan de llegar: "PC
  apagado". Wake-on-LAN opcional.
- Tareas en PC y servidores: cada equipo
  ofrece una dirección web con órdenes
  permitidas (el ESP32 no hace SSH).
- Avisos de fin de tarea: cualquier
  script avisa al robot por HTTP.
- Comprobar red y servidores; multimedia
  y micro del PC; macros; cerrar el
  proceso que más consume (con
  confirmación). Idea: cuota de Claude.
- Domótica por HTTP (tengo Home
  Assistant; opcional para cada amigo).
- PhoneBox (MIT) solo como inspiración.

## "Ok bravo"
ESP-SR: de pago y sin español
(descartado). Alternativa: microWakeWord,
entrenar en Colab (~20 min, gratis).
Integrarlo fuera de ESPHome: sin
comprobar. Plan B: otra palabra, botón o
radar. Solo se prueba con el robot.

## Qué se arregla con código y qué no
(Dificultades orientativas: no he leído
todo el código de Pati.)
A) Con código:
- Texto en pantalla (media): fuente con
  acentos y función de dibujo, o imágenes
  ya preparadas.
- Panel en turco, personalidad infantil y
  modelo antiguo (baja/media): traducir,
  cambiar el prompt, poner gemini-3.8-live
  y probar que el protocolo no cambió.
- Contraseña del panel (media).
- Reconectar sesiones cortadas (media).
- No escuchar mientras habla (baja/media).
- Avisos de cupo con sus frases (media).
- Tareas en PC y servidores (media, código
  en ambos lados).
- Radar: reducir falsos positivos con
  zona de puerta y esperas largas; no se
  elimina del todo.
- "Ok bravo" (alta e incierta): al final.
B) Con un proceso, sin programar:
- pati.bin insuficiente: compilar y grabar
  por USB. Versión de ESP-IDF, puerto
  UART y driver: se comprueban al conectar.
- Alimentación 5 V y 2 A, licencia MIT y
  criterios de éxito.
C) Límites que el código no cambia:
- Wi-Fi solo de 2,4 GHz (el router debe
  tenerla activa).
- Privacidad: el audio pasa por Google;
  se mitiga con la palabra en el chip, el
  LED de envío y el botón de silencio.
- Cupo y condiciones de Google: por eso
  existe el plan B por HTTPS.
- Memoria y potencia del ESP32: si no cabe,
  optimizar o añadir un segundo ESP32
  como "cuerpo".

## Por verificar pronto (sin comprobar)
- Que las etiquetas de mi pantalla y mi
  placa coinciden con los pines.
- Qué versión de ESP-IDF pide la etiqueta
  devkit y si compila en Windows.
- Si la guía de la rama devkit trae una
  imagen completa para grabar.
- Qué modelo de Gemini usa esa versión y
  si funciona con gemini-3.8-live.
- El consumo real con el contador de uso
  y si el contexto cuenta en cada turno.
- Los términos de la capa gratuita sobre
  datos.
- Integrar microWakeWord fuera de ESPHome.
- Fiabilidad del radar en mi habitación.

## Fases (con criterios de éxito)
1. Comprobar piezas y etiquetas.
2. Instalar Git y ESP-IDF (la versión que
   pida la etiqueta devkit) en Windows.
3. Compilar la etiqueta devkit tal cual.
4. Cablear en la protoboard.
5. Grabar por USB y probar con Gemini.
   Éxito: pantalla con luz e imagen,
   el micro capta, el altavoz suena y
   responde en pocos segundos.
6. Mi versión base: panel y prompt en
   español, gemini-3.8-live, dirección de
   actualización, no escuchar mientras
   habla, contraseña del panel, LED de
   envío de audio, botón de silencio y
   base modular con configuración
   editable.
7. Avisos de cupo y reconexión de
   sesiones.
8. Recordatorios y temporizadores.
   Éxito: sobreviven a un reinicio.
9. Texto en pantalla (fuente con acentos).
10. "Ok bravo". Éxito (propuesto): al menos
    18 de 20 a 1 m y pocos falsos
    positivos en 30 min con la tele puesta.
11. Radar y estados. Éxito (propuesto):
    despierta solo en entradas reales.
12. Cabeza con servos.
13. Agente del PC.
14. Tareas en servidores, domótica y macros.

## Compras futuras (avísame cuándo)
- Fase radar y cabeza: radar LD2450,
  2 servos MG90S con soporte pan-tilt,
  fuente 5 V 3 A, condensador 470-1000 uF.
- Solo si hace falta: segundo ESP32-S3
  N16R8, altavoz de 40 mm, soldador y
  multímetro.
- Carcasa: cuando tenga impresora 3D;
  cabeza ligera por los micro servos.

## Descartado (no reabrir)
- Raspberry Pi, servidor, VPS y Home
  Assistant como cerebro.
- xiaozhi con relé en el PC: solo plan B.
- Plan B si Live falla: voz a texto,
  modelo y voz por HTTPS directos desde
  el ESP32.
- Modelo local, API de pago, Gemini CLI,
  Fable, plugins de memoria.

## Estado actual
Piezas pedidas en Amazon; esperando.
(Al llegar, cambiar esta línea por:
"Han llegado las piezas. Empecemos por
comprobar las etiquetas".)
