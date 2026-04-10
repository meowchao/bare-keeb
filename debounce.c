#include "debounce.h"

#define DEBOUNCE_THRESHOLD 10  // must see same state for 10 scans to register

static uint8_t counters[MATRIX_ROWS][MATRIX_COLS] = {0};
static uint8_t stable[MATRIX_ROWS] = {0};

void debounce(uint8_t *raw, uint8_t *debounced) {
    for (int r = 0; r < MATRIX_ROWS; r++) {
        for (int c = 0; c < MATRIX_COLS; c++) {
            uint8_t pressed = (raw[r] >> c) & 1;

            if (pressed) {
                if (counters[r][c] < DEBOUNCE_THRESHOLD) {
                    counters[r][c]++;
                }
                if (counters[r][c] == DEBOUNCE_THRESHOLD) {
                    stable[r] |= (1 << c);   // mark as stable pressed
                }
            } else {
                if (counters[r][c] > 0) {
                    counters[r][c]--;
                }
                if (counters[r][c] == 0) {
                    stable[r] &= ~(1 << c);  // mark as stable released
                }
            }
        }
        debounced[r] = stable[r];
    }
}
