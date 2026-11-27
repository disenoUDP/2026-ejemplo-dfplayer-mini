// main.cpp
// Ejemplo: Raspberry Pi Pico 2 W + DFPlayer Mini
//
// Al encender, toca la muestra 1. Cada vez que aprietas el botón,
// toca la muestra siguiente (1, 2, 3, 4, 5, 6, 1, 2, ...).
// Por el monitor serial (USB) se ve qué muestra suena y cuándo termina.
//
// Conexiones (ver README.md):
//   GP0 (pin 1)  -> resistencia 1 kΩ -> RX del DFPlayer
//   GP1 (pin 2)  <- TX del DFPlayer
//   GP2 (pin 4)  <- BUSY del DFPlayer
//   GP15 (pin 20) -> botón -> GND

#include <cstdio>

#include "pico/stdlib.h"
#include "hardware/uart.h"

#include "dfplayer.h"

// Pines
constexpr uint pin_tx     = 0;   // UART0 TX
constexpr uint pin_rx     = 1;   // UART0 RX
constexpr uint pin_busy   = 2;
constexpr uint pin_boton  = 15;

// Cuántas muestras hay en tarjeta_sd/mp3/ (0001.mp3 ... 0006.mp3)
constexpr uint16_t cantidad_muestras = 6;

// Volumen inicial, de 0 a 30
constexpr uint8_t volumen_inicial = 20;

// Tiempo mínimo entre dos apretones del botón (evita rebotes)
constexpr uint32_t tiempo_antirrebote_ms = 250;

int main() {
    stdio_init_all();

    // Botón con resistencia pull-up interna: suelto = HIGH, apretado = LOW
    gpio_init(pin_boton);
    gpio_set_dir(pin_boton, GPIO_IN);
    gpio_pull_up(pin_boton);

    dfplayer_iniciar(uart0, pin_tx, pin_rx, pin_busy);
    dfplayer_volumen(volumen_inicial);

    printf("Ejemplo DFPlayer Mini listo\n");

    uint16_t muestra_actual = 1;
    dfplayer_reproducir_mp3(muestra_actual);
    printf("Tocando muestra %u\n", muestra_actual);

    bool boton_antes = false;
    bool sonando_antes = false;
    uint32_t ultimo_apreton_ms = 0;

    while (true) {
        uint32_t ahora_ms = to_ms_since_boot(get_absolute_time());

        // 1. Botón: detectamos el momento en que se aprieta (flanco)
        bool boton_ahora = !gpio_get(pin_boton);
        if (boton_ahora && !boton_antes &&
            ahora_ms - ultimo_apreton_ms > tiempo_antirrebote_ms) {
            ultimo_apreton_ms = ahora_ms;

            muestra_actual++;
            if (muestra_actual > cantidad_muestras) {
                muestra_actual = 1;
            }
            dfplayer_reproducir_mp3(muestra_actual);
            printf("Tocando muestra %u\n", muestra_actual);
        }
        boton_antes = boton_ahora;

        // 2. Pin BUSY: avisamos cuando empieza y cuando termina el sonido
        bool sonando_ahora = dfplayer_esta_sonando();
        if (sonando_ahora != sonando_antes) {
            printf(sonando_ahora ? "  ...sonando\n" : "  ...silencio\n");
            sonando_antes = sonando_ahora;
        }

        sleep_ms(10);
    }
}
