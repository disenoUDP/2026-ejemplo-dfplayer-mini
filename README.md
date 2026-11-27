# 2026-ejemplo-dfplayer-mini

Ejemplo para reproducir audio con un módulo **DFPlayer Mini** controlado por una **Raspberry Pi Pico 2 W**, programada en C++ con el **Pico SDK**.

Todo lo necesario está en este repositorio: el código, el firmware ya compilado y las muestras de audio para la tarjeta microSD.

Al encender, la Pico toca la muestra 1. Cada vez que aprietas el botón, pasa a la muestra siguiente (1 → 2 → … → 6 → 1). Por el monitor serial se ve qué muestra suena y cuándo termina.

## Contenido

```text
├── binario/
│   └── ejemplo_dfplayer_mini.uf2   firmware listo para grabar en la Pico
├── src/
│   ├── main.cpp                    programa principal
│   ├── dfplayer.h                  funciones del DFPlayer (declaraciones)
│   └── dfplayer.cpp                funciones del DFPlayer (implementación)
├── tarjeta_sd/                     copiar TODO esto a la tarjeta microSD
│   ├── CREDITOS.txt
│   └── mp3/
│       ├── 0001.mp3 … 0006.mp3
├── herramientas/
│   ├── descargar_muestras.py       vuelve a descargar las muestras desde Freesound
│   └── muestras.json               lista de muestras
├── CMakeLists.txt
├── pico_sdk_import.cmake
├── BIBLIOGRAFIA.md                 fuentes y créditos de las muestras
└── README.md
```

## Materiales

- 1 Raspberry Pi Pico 2 W (con pines soldados)
- 1 módulo DFPlayer Mini (o un clon)
- 1 tarjeta microSD de 32 GB o menos
- 1 parlante de 4 a 8 Ω, de menos de 3 W
- 1 resistencia de 1 kΩ
- 1 condensador electrolítico de 100 a 470 µF
- 1 botón (pulsador)
- protoboard, cables y un cable USB de datos

## Conexiones

| DFPlayer Mini | Raspberry Pi Pico 2 W | Notas |
| --- | --- | --- |
| VCC | **VBUS** (pin 40, 5 V del USB) | El módulo acepta de 3,2 a 5 V. Con 5 V el amplificador suena más fuerte y es más estable. No lo alimentes desde 3V3(OUT). |
| GND | **GND** (pin 38) | |
| RX | **GP0** (pin 1, UART0 TX) **con una resistencia de 1 kΩ en serie** | La resistencia reduce el ruido y los clics en el parlante. |
| TX | **GP1** (pin 2, UART0 RX) | Directo, sin resistencia. |
| BUSY | **GP2** (pin 4) | Queda en LOW mientras suena una pista. |
| SPK_1 y SPK_2 | parlante | Ninguno de los dos va a GND. |

| Botón | Raspberry Pi Pico 2 W |
| --- | --- |
| una pata | **GP15** (pin 20) |
| la otra pata | **GND** (por ejemplo, pin 18) |

El botón no necesita resistencia: el código activa la resistencia *pull-up* interna de la Pico.

Pon el condensador entre VCC y GND, **cerca del DFPlayer**, respetando la polaridad (la pata más corta, marcada con `-`, va a GND). El amplificador consume corriente en peaks y sin el condensador el módulo puede reiniciarse o hacer *pops*.

> Los números de pin físico salen del [diagrama de pines de la Pico 2 W](https://datasheets.raspberrypi.com/picow/pico-2-w-pinout.pdf).

## Uso rápido (sin compilar)

### 1. Preparar la tarjeta microSD

1. Formatea la tarjeta en **FAT32** (o FAT16).
2. Copia **el contenido** de la carpeta [tarjeta_sd/](tarjeta_sd/) a la raíz de la tarjeta. La tarjeta tiene que quedar así:

   ```text
   /CREDITOS.txt
   /mp3/0001.mp3
   /mp3/0002.mp3
   ...
   /mp3/0006.mp3
   ```

3. Expulsa la tarjeta de forma segura y ponla en el DFPlayer.

### 2. Grabar el firmware en la Pico

1. Mantén apretado el botón **BOOTSEL** de la Pico.
2. Sin soltarlo, conéctala al computador por USB. Aparece un disco llamado `RP2350`.
3. Suelta el botón.
4. Arrastra el archivo [binario/ejemplo_dfplayer_mini.uf2](binario/ejemplo_dfplayer_mini.uf2) a ese disco.
5. La Pico se reinicia sola y, unos 2 segundos después, suena la muestra 1.

### 3. Ver los mensajes (opcional)

Abre un monitor serial en el puerto USB de la Pico (por ejemplo, el *Serial Monitor* de VS Code). Vas a ver algo así:

```text
Ejemplo DFPlayer Mini listo
Tocando muestra 1
  ...sonando
  ...silencio
Tocando muestra 2
  ...sonando
```

## Compilar el código

### Con VS Code (recomendado)

1. Instala la extensión [Raspberry Pi Pico](https://github.com/raspberrypi/pico-vscode) en VS Code.
2. En la extensión, elige **Import Project** y selecciona esta carpeta. Usa el Pico SDK **2.3.1** o más nuevo.
3. Aprieta **Compile Project**. El resultado queda en `build/ejemplo_dfplayer_mini.uf2`.
4. Con la Pico en modo BOOTSEL, aprieta **Run Project** para grabarla.

### Desde la terminal

Necesitas el Pico SDK, CMake, Ninja y el compilador `arm-none-eabi-gcc`.

```sh
export PICO_SDK_PATH=/ruta/al/pico-sdk
cmake -S . -B build -G Ninja
ninja -C build
```

El archivo `build/ejemplo_dfplayer_mini.uf2` se graba igual que en el paso 2 de arriba.

> Si instalaste el SDK con la extensión de VS Code, no hace falta `PICO_SDK_PATH`: el [CMakeLists.txt](CMakeLists.txt) lo encuentra solo en `~/.pico-sdk`.

## Cómo funciona

### El protocolo del DFPlayer

La Pico le habla al DFPlayer por UART, a 9600 baudios. Cada comando es un paquete de 10 bytes:

```text
7E FF 06 CMD FB PH PL CKH CKL EF
```

| Byte | Significado |
| --- | --- |
| `7E` | inicio |
| `FF` | versión |
| `06` | largo (siempre 6) |
| `CMD` | comando |
| `FB` | `1` = pedir confirmación, `0` = no pedir |
| `PH` `PL` | parámetro de 16 bits (byte alto y byte bajo) |
| `CKH` `CKL` | checksum = `0 - (FF + 06 + CMD + FB + PH + PL)`, de 16 bits |
| `EF` | fin |

Por ejemplo, para tocar `/mp3/0003.mp3` se usa el comando `0x12` con parámetro `3`. Todo eso lo hace la función `dfplayer_enviar` en [src/dfplayer.cpp](src/dfplayer.cpp).

Comandos que trae este ejemplo:

| Función | Comando | Qué hace |
| --- | --- | --- |
| `dfplayer_reproducir_mp3(n)` | `0x12` | toca `/mp3/000n.mp3` |
| `dfplayer_reproducir_carpeta(c, a)` | `0x0F` | toca `/cc/aaa.mp3` |
| `dfplayer_volumen(v)` | `0x06` | volumen de 0 a 30 |
| `dfplayer_pausar()` | `0x0E` | pausa |
| `dfplayer_continuar()` | `0x0D` | sigue después de la pausa |
| `dfplayer_detener()` | `0x16` | detiene |
| `dfplayer_siguiente()` / `dfplayer_anterior()` | `0x01` / `0x02` | pista siguiente / anterior |

### ¿Por qué la carpeta `mp3` y los nombres `0001.mp3`?

El comando simple "reproducir pista N" (`0x03`) toca los archivos **en el orden en que se copiaron** a la tarjeta, no por su nombre. Eso confunde a mucha gente. Con la carpeta `/mp3/` y el comando `0x12`, el número siempre corresponde al nombre del archivo: `3` es `0003.mp3`.

### ¿Por qué `printf` sale por USB y no por UART?

La UART0 (GP0 y GP1) está ocupada hablando con el DFPlayer. Si `printf` también saliera por ahí, el DFPlayer recibiría texto y no entendería nada. Por eso el [CMakeLists.txt](CMakeLists.txt) activa `stdio` por USB y lo desactiva por UART.

## Cambiar las muestras

1. Busca sonidos en [freesound.org](https://freesound.org). Para poder compartirlos sin problemas, filtra por licencia **Creative Commons 0**.
2. Agrega o cambia las entradas en [herramientas/muestras.json](herramientas/muestras.json).
3. Desde la raíz del proyecto, ejecuta:

   ```sh
   python3 herramientas/descargar_muestras.py
   ```

   El script descarga cada sonido como `tarjeta_sd/mp3/NNNN.mp3`, revisa que sea CC0 y actualiza `tarjeta_sd/CREDITOS.txt`.

4. Si cambia la cantidad de muestras, cambia `cantidad_muestras` en [src/main.cpp](src/main.cpp) y vuelve a compilar.
5. Actualiza la tabla de créditos en [BIBLIOGRAFIA.md](BIBLIOGRAFIA.md).

También puedes usar tus propios archivos: tienen que ser MP3 (o WAV) y llamarse `0001.mp3`, `0002.mp3`, etc.

## Si no funciona

- **No suena nada:** primero prueba intercambiar los cables TX y RX. Después revisa el formato de la tarjeta, que los archivos estén dentro de la carpeta `mp3` y que el parlante esté en SPK_1 y SPK_2.
- **El módulo se reinicia al subir el volumen:** es un problema de alimentación. Agrega el condensador y alimenta el DFPlayer desde VBUS, no desde 3V3.
- **Algunos comandos no responden:** hay muchos clones del DFPlayer (MH2024K, GD3200B, etc.) y algunos son mañosos con los tiempos. Sube `pausa_entre_comandos_ms` en [src/dfplayer.cpp](src/dfplayer.cpp).
- **Se escucha ruido en el parlante:** revisa la resistencia de 1 kΩ en RX y que las tierras sean cortas y compartidas.
- **No aparece el puerto serial:** revisa que el cable USB sea de datos y no solo de carga.

## Bibliografía y créditos

Las fuentes técnicas y los créditos de cada muestra de audio están en [BIBLIOGRAFIA.md](BIBLIOGRAFIA.md).

## Licencias

- El código de este repositorio tiene licencia MIT (ver [LICENSE](LICENSE)).
- Las muestras de audio de [tarjeta_sd/mp3/](tarjeta_sd/mp3/) son de dominio público (CC0 1.0). Sus autores y autoras están en [BIBLIOGRAFIA.md](BIBLIOGRAFIA.md).
- [pico_sdk_import.cmake](pico_sdk_import.cmake) viene del Pico SDK de Raspberry Pi (licencia BSD-3-Clause).
