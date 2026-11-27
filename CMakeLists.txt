cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

# Placa: Raspberry Pi Pico 2 W (microcontrolador RP2350)
set(PICO_BOARD pico2_w CACHE STRING "Board type")

# Trae el Pico SDK (tiene que ir antes de project)
include(pico_sdk_import.cmake)

project(ejemplo_dfplayer_mini C CXX ASM)

pico_sdk_init()

add_executable(ejemplo_dfplayer_mini
    src/main.cpp
    src/dfplayer.cpp
)

target_link_libraries(ejemplo_dfplayer_mini
    pico_stdlib
    hardware_uart
)

# printf sale por USB. La UART0 queda libre para hablar con el DFPlayer.
# Si activas stdio por UART, los printf llegarían al DFPlayer como basura.
pico_enable_stdio_usb(ejemplo_dfplayer_mini 1)
pico_enable_stdio_uart(ejemplo_dfplayer_mini 0)

# Genera el archivo .uf2 para arrastrar a la Pico
pico_add_extra_outputs(ejemplo_dfplayer_mini)
