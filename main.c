#include <stdio.h>
#include "pico/stdlib.h"
#include "tusb.h"
#include "matrix.h"
#include "debounce.h"
#include "keymap.h"

int main(void) {
    stdio_init_all();
    tusb_init();
    matrix_init();

    while (1) {
        tud_task();  // TinyUSB internal task, must be called repeatedly

        uint8_t raw[MATRIX_ROWS];
        matrix_scan(raw);

        uint8_t debounced[MATRIX_ROWS];
        debounce(raw, debounced);

        process_keys(debounced);
    }

    return 0;
}
