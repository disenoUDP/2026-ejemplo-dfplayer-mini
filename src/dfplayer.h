// dfplayer.h
// Funciones mínimas para controlar un DFPlayer Mini por UART.
//
// El DFPlayer recibe comandos de 10 bytes a 9600 baudios:
//
//   7E FF 06 CMD FB PH PL CKH CKL EF
//
//   7E      inicio
//   FF      versión
//   06      largo (siempre 6)
//   CMD     comando
//   FB      1 = pedir confirmación, 0 = no pedir
//   PH PL   parámetro de 16 bits (byte alto, byte bajo)
//   CKH CKL checksum de 16 bits = 0 - (FF + 06 + CMD + FB + PH + PL)
//   EF      fin

#pragma once

#include <cstdint>
#include "hardware/uart.h"

// Comandos que usa este ejemplo (hay más en la hoja de datos)
constexpr uint8_t comando_siguiente         = 0x01;
constexpr uint8_t comando_anterior          = 0x02;
constexpr uint8_t comando_volumen           = 0x06;
constexpr uint8_t comando_elegir_fuente     = 0x09;
constexpr uint8_t comando_continuar         = 0x0D;
constexpr uint8_t comando_pausar            = 0x0E;
constexpr uint8_t comando_carpeta_archivo   = 0x0F;
constexpr uint8_t comando_reproducir_mp3    = 0x12;
constexpr uint8_t comando_detener           = 0x16;

constexpr uint8_t fuente_tarjeta_sd = 2;
constexpr uint8_t volumen_maximo    = 30;

// Configura la UART y el pin BUSY. Espera a que el DFPlayer lea la tarjeta.
void dfplayer_iniciar(uart_inst_t *uart, uint pin_tx, uint pin_rx, uint pin_busy);

// Manda un comando cualquiera.
void dfplayer_enviar(uint8_t comando, uint16_t parametro);

// Volumen de 0 a 30.
void dfplayer_volumen(uint8_t volumen);

// Reproduce /mp3/NNNN.mp3 de la tarjeta. Ejemplo: 3 -> /mp3/0003.mp3
void dfplayer_reproducir_mp3(uint16_t numero);

// Reproduce /CC/AAA.mp3. Ejemplo: (1, 5) -> /01/005.mp3
void dfplayer_reproducir_carpeta(uint8_t carpeta, uint8_t archivo);

void dfplayer_pausar();
void dfplayer_continuar();
void dfplayer_detener();
void dfplayer_siguiente();
void dfplayer_anterior();

// true mientras suena algo (el pin BUSY está en LOW).
bool dfplayer_esta_sonando();
