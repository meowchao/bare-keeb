#include "matrix.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void matrix_init(void) {
    // Set up row pins as INPUT with pull-up
    for (int r = 0; r < MATRIX_ROWS; r++) {
        gpio_init(row_pins[r]);
        gpio_set_dir(row_pins[r], GPIO_IN);
        gpio_pull_up(row_pins[r]);
    }

    // Set up col pins as OUTPUT, default HIGH (inactive)
    for (int c = 0; c < MATRIX_COLS; c++) {
        gpio_init(col_pins[c]);
        gpio_set_dir(col_pins[c], GPIO_OUT);
        gpio_put(col_pins[c], 1);
    }
}

void matrix_scan(uint8_t *rows_out) {
    // Each byte in rows_out is a bitmask of which keys in that row are pressed
    for (int r = 0; r < MATRIX_ROWS; r++) {
        rows_out[r] = 0;
    }

    for (int c = 0; c < MATRIX_COLS; c++) {
        // Drive this column LOW (active)
        gpio_put(col_pins[c], 0);
        sleep_us(10);  // settle time

        // Read all rows
        for (int r = 0; r < MATRIX_ROWS; r++) {
            // gpio_get returns 0 when key pressed (pulled low through diode)
            if (!gpio_get(row_pins[r])) {
                rows_out[r] |= (1 << c);
            }
        }

        // Drive column HIGH again (inactive)
        gpio_put(col_pins[c], 1);
    }
}
