// dfplayer.cpp
// Implementación de las funciones de dfplayer.h

#include "dfplayer.h"

#include "pico/stdlib.h"

// Guardamos qué UART y qué pin BUSY se usan, para no repetirlos en cada función.
static uart_inst_t *uart_dfplayer = nullptr;
static uint pin_busy_dfplayer = 0;

// Pausa después de cada comando. El DFPlayer necesita tiempo para procesar.
// Si tu módulo (o un clon) ignora comandos, prueba subir este número.
static constexpr uint32_t pausa_entre_comandos_ms = 50;

void dfplayer_iniciar(uart_inst_t *uart, uint pin_tx, uint pin_rx, uint pin_busy) {
    uart_dfplayer = uart;
    pin_busy_dfplayer = pin_busy;

    // UART a 9600 baudios, 8 bits, sin paridad, 1 bit de parada (8N1)
    uart_init(uart_dfplayer, 9600);
    gpio_set_function(pin_tx, GPIO_FUNC_UART);
    gpio_set_function(pin_rx, GPIO_FUNC_UART);

    // BUSY es una entrada: LOW = sonando, HIGH = en silencio
    gpio_init(pin_busy_dfplayer);
    gpio_set_dir(pin_busy_dfplayer, GPIO_IN);
    gpio_pull_up(pin_busy_dfplayer);

    // Al encenderse, el DFPlayer tarda entre 1 y 2 segundos en leer la tarjeta.
    sleep_ms(2000);

    dfplayer_enviar(comando_elegir_fuente, fuente_tarjeta_sd);
    sleep_ms(200);
}

void dfplayer_enviar(uint8_t comando, uint16_t parametro) {
    uint8_t paquete[10] = {
        0x7E,                              // inicio
        0xFF,                              // versión
        0x06,                              // largo
        comando,
        0x00,                              // sin confirmación
        static_cast<uint8_t>(parametro >> 8),    // byte alto
        static_cast<uint8_t>(parametro & 0xFF),  // byte bajo
        0x00, 0x00,                        // checksum (se calcula abajo)
        0xEF                               // fin
    };

    // Checksum: sumar los bytes 1 a 6 y cambiarle el signo
    uint16_t suma = 0;
    for (int i = 1; i <= 6; i++) {
        suma += paquete[i];
    }
    uint16_t checksum = static_cast<uint16_t>(0 - suma);
    paquete[7] = static_cast<uint8_t>(checksum >> 8);
    paquete[8] = static_cast<uint8_t>(checksum & 0xFF);

    uart_write_blocking(uart_dfplayer, paquete, sizeof(paquete));
    sleep_ms(pausa_entre_comandos_ms);
}

void dfplayer_volumen(uint8_t volumen) {
    if (volumen > volumen_maximo) {
        volumen = volumen_maximo;
    }
    dfplayer_enviar(comando_volumen, volumen);
}

void dfplayer_reproducir_mp3(uint16_t numero) {
    dfplayer_enviar(comando_reproducir_mp3, numero);
}

void dfplayer_reproducir_carpeta(uint8_t carpeta, uint8_t archivo) {
    dfplayer_enviar(comando_carpeta_archivo, (carpeta << 8) | archivo);
}

void dfplayer_pausar()    { dfplayer_enviar(comando_pausar, 0); }
void dfplayer_continuar() { dfplayer_enviar(comando_continuar, 0); }
void dfplayer_detener()   { dfplayer_enviar(comando_detener, 0); }
void dfplayer_siguiente() { dfplayer_enviar(comando_siguiente, 0); }
void dfplayer_anterior()  { dfplayer_enviar(comando_anterior, 0); }

bool dfplayer_esta_sonando() {
    return !gpio_get(pin_busy_dfplayer);
}
