#pragma once
#include <stdint.h>

#define MATRIX_ROWS 4
#define MATRIX_COLS 10

// Row pins: GP12, GP13, GP14, GP15
static const uint8_t row_pins[MATRIX_ROWS] = {12, 13, 14, 15};

// Col pins: GP0, GP1, GP2, GP3, GP4, GP22, GP21, GP20, GP19, GP18
static const uint8_t col_pins[MATRIX_COLS] = {0, 1, 2, 3, 4, 22, 21, 20, 19, 18};

void matrix_init(void);
void matrix_scan(uint8_t *rows_out);
