cmake_minimum_required(VERSION 3.13)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(bare_keeb C CXX ASM)
set(CMAKE_C_STANDARD 11)

pico_sdk_init()

add_executable(bare_keeb
    main.c
    matrix.c
    debounce.c
    keymap.c
    usb_descriptors.c
)

target_include_directories(bare_keeb PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(bare_keeb
    pico_stdlib
    tinyusb_device
    tinyusb_board
)

pico_add_extra_outputs(bare_keeb)
