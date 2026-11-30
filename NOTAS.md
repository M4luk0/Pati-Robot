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
- Cuando decidamos algo importante, dame
  este archivo entero actualizado.

## Objetivo
Robot de escritorio con ESP32-S3 que
habla con Gemini Live directo: sin
Raspberry, servidor ni VPS. Gratis de
usar (sin cuotas; solo el coste de
montarlo). Español, personalidad
sarcástica pero cariñosa, ojos animados.
Replicable: cada amigo con su robot, su
clave de Gemini y su configuración. Cada
clave, en su propio proyecto de Google
(el cupo es por proyecto).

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
8. Agentes externos (PC, scripts):
   protocolo HTTP simple y documentado
   (un punto para avisos y otro para
   órdenes), para añadir otros con poco
   código.
9. Seguridad: solo órdenes de una lista
   permitida; confirmación por voz en lo
   delicado; claves solo en el panel.
10. Mantenimiento: código modular y
   comentado en español; versiones con
   formato 2.3.0; releases automáticas
   desde mi fork con GitHub Actions;
   guía de montaje y de configuración
   en español para mis amigos.

## Base de código
- Mi fork de Pati
  (General-dev-all/Pati-Robot, MIT).
- Rama devkit, etiqueta v2.2.8-devkit.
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

## Actualizaciones (riesgo)
El firmware consulta por defecto
github.com/General-dev-all/Pati-Robot/
releases/latest/download/surum.json
(repo original; ya no es devkit).
Solo actualiza si alguien pulsa el botón
del panel.
- Primera prueba: NO pulsar "comprobar
  actualizaciones".
- Al compilar: cambiar
  CONFIG_PATI_GUNCELLEME_ADRESI a mi fork.
- En mi fork, activar GitHub Actions a mano.

## Diseño
- Estados: Dormido, Despertando, Activo,
  Libre (vive un buen rato), Somnoliento.
- Despierta con "ok bravo", al entrar
  alguien si la habitación estaba vacía
  (radar LD2450), con recordatorios y con
  alertas críticas del PC.
- No depende de que el PC esté encendido.
  Va enchufado por USB.
- No escucha mientras habla (eco).
- Memoria entre conversaciones: notas
  cortas guardadas en el chip.
- Avisos propios con frases grabadas en
  el chip: clave rechazada, "dame un
  minuto" (límite por minuto), "por hoy
  no puedo más" (límite diario), sin red.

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
  red: texto en pantalla y sonido.
- También gestionables desde el panel web.

## Funciones posteriores (por fases)
- Supervisor del PC: agente propio en el
  PC (Python) que manda datos por HTTP.
  Temperaturas con LibreHardwareMonitor.
  Si algo es anormal, el robot se pone
  nervioso y avisa. Guarda la última
  lectura; si dejan de llegar: "PC
  apagado". Wake-on-LAN opcional.
- Comprobar red y servidores; multimedia
  y micro del
