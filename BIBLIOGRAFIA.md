# Bibliografía

Todas las fuentes que se usaron para hacer este ejemplo. Las referencias siguen el formato APA (7.ª edición). Los enlaces se revisaron el 27 de noviembre de 2026.

## 1. Muestras de audio

Las seis muestras de [tarjeta_sd/mp3/](tarjeta_sd/mp3/) vienen de [Freesound](https://freesound.org), una base de datos colaborativa de sonidos. Todas tienen licencia **CC0 1.0 (dominio público)**: se pueden copiar, modificar y distribuir, incluso con fines comerciales, sin pedir permiso. Aun así, citamos a cada autor o autora, porque es una buena práctica y le da crédito a su trabajo.

Se usó la versión de vista previa en MP3 (128 kbps) que publica Freesound, no el archivo original. El script [herramientas/descargar_muestras.py](herramientas/descargar_muestras.py) las vuelve a descargar y revisa que la licencia siga siendo CC0.

| Archivo | Sonido | Autoría | Duración | Licencia |
| --- | --- | --- | --- | --- |
| `0001.mp3` | [shop_door_bell.wav](https://freesound.org/people/3bagbrew/sounds/57743/) | 3bagbrew | 8,0 s | CC0 1.0 |
| `0002.mp3` | [sea gulls.wav](https://freesound.org/people/Snapper4298/sounds/166703/) | Snapper4298 | 7,3 s | CC0 1.0 |
| `0003.mp3` | [Tribe Drum Loop](https://freesound.org/people/PearceWilsonKing/sounds/342465/) | PearceWilsonKing | 8,3 s | CC0 1.0 |
| `0004.mp3` | [Piano G.wav](https://freesound.org/people/pinkyfinger/sounds/68448/) | pinkyfinger | 1,6 s | CC0 1.0 |
| `0005.mp3` | [cat meow](https://freesound.org/people/tuberatanka/sounds/110011/) | tuberatanka | 1,5 s | CC0 1.0 |
| `0006.mp3` | [Big rain drops (1).MP3](https://freesound.org/people/macdaddyno1/sounds/396484/) | macdaddyno1 | 10,1 s | CC0 1.0 |

Referencias de cada sonido:

- 3bagbrew. (s. f.). *shop_door_bell.wav* [Sonido n.º 57743]. Freesound. https://freesound.org/people/3bagbrew/sounds/57743/
- Snapper4298. (s. f.). *sea gulls.wav* [Sonido n.º 166703]. Freesound. https://freesound.org/people/Snapper4298/sounds/166703/
- PearceWilsonKing. (s. f.). *Tribe Drum Loop* [Sonido n.º 342465]. Freesound. https://freesound.org/people/PearceWilsonKing/sounds/342465/
- pinkyfinger. (s. f.). *Piano G.wav* [Sonido n.º 68448]. Freesound. https://freesound.org/people/pinkyfinger/sounds/68448/
- tuberatanka. (s. f.). *cat meow* [Sonido n.º 110011]. Freesound. https://freesound.org/people/tuberatanka/sounds/110011/
- macdaddyno1. (s. f.). *Big rain drops (1).MP3* [Sonido n.º 396484]. Freesound. https://freesound.org/people/macdaddyno1/sounds/396484/

Sobre Freesound y la licencia:

- Font, F., Roma, G., & Serra, X. (2013). Freesound technical demo. En *Proceedings of the 21st ACM International Conference on Multimedia* (pp. 411–412). ACM. https://doi.org/10.1145/2502081.2502245
  (Es el artículo que Freesound pide citar en trabajos académicos.)
- Freesound. (s. f.). *Frequently asked questions*. https://freesound.org/help/faq/
- Creative Commons. (s. f.). *CC0 1.0 Universal: Dedicación al dominio público*. https://creativecommons.org/publicdomain/zero/1.0/deed.es

## 2. DFPlayer Mini

- DFRobot. (s. f.). *DFPlayer Mini SKU:DFR0299* [Wiki]. https://wiki.dfrobot.com/DFPlayer_Mini_SKU_DFR0299
  (Pines, alimentación, estructura de la tarjeta microSD y ejemplos.)
- DFRobot. (s. f.). *FN-M16P Embedded MP3 Audio Module Datasheet* [Hoja de datos]. En *DFRobotDFPlayerMini* [Repositorio de código]. GitHub. https://github.com/DFRobot/DFRobotDFPlayerMini/tree/master/doc
  (Protocolo serial: formato del paquete de 10 bytes, checksum y lista de comandos.)
- DFRobot. (s. f.). *DFRobotDFPlayerMini* [Biblioteca para Arduino, repositorio de código]. GitHub. https://github.com/DFRobot/DFRobotDFPlayerMini
  (No la usamos, pero sirve para comparar cómo se mandan los comandos.)

## 3. Raspberry Pi Pico 2 W y RP2350

- Raspberry Pi Ltd. (2024). *Raspberry Pi Pico 2 W datasheet*. https://datasheets.raspberrypi.com/picow/pico-2-w-datasheet.pdf
- Raspberry Pi Ltd. (2024). *Raspberry Pi Pico 2 W pinout* [Diagrama]. https://datasheets.raspberrypi.com/picow/pico-2-w-pinout.pdf
  (De aquí salen los números de pin físico: GP0 = pin 1, VBUS = pin 40, etc.)
- Raspberry Pi Ltd. (2024). *RP2350 datasheet*. https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf
  (Capítulo de UART y de GPIO.)

## 4. Pico SDK y herramientas

- Raspberry Pi Ltd. (s. f.). *Raspberry Pi Pico-series C/C++ SDK*. https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf
- Raspberry Pi Ltd. (s. f.). *Pico SDK API documentation*. https://www.raspberrypi.com/documentation/pico-sdk/
  (Funciones `uart_init`, `uart_write_blocking`, `gpio_get`, `gpio_pull_up`, etc.)
- Raspberry Pi Ltd. (s. f.). *pico-sdk* [Repositorio de código]. GitHub. https://github.com/raspberrypi/pico-sdk
  (De aquí viene el archivo [pico_sdk_import.cmake](pico_sdk_import.cmake).)
- Raspberry Pi Ltd. (s. f.). *Getting started with Raspberry Pi Pico-series*. https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf
- Raspberry Pi Ltd. (s. f.). *Raspberry Pi Pico VS Code extension* [Repositorio de código]. GitHub. https://github.com/raspberrypi/pico-vscode
