#include "keymap.h"
#include "tusb.h"
#include "hardware/gpio.h"

// HID keycodes (USB HID spec)
#define KC_NO    0x00
#define KC_A     0x04
#define KC_B     0x05
#define KC_C     0x06
#define KC_D     0x07
#define KC_E     0x08
#define KC_F     0x09
#define KC_G     0x0A
#define KC_H     0x0B
#define KC_I     0x0C
#define KC_J     0x0D
#define KC_K     0x0E
#define KC_L     0x0F
#define KC_M     0x10
#define KC_N     0x11
#define KC_O     0x12
#define KC_P     0x13
#define KC_Q     0x14
#define KC_R     0x15
#define KC_S     0x16
#define KC_T     0x17
#define KC_U     0x18
#define KC_V     0x19
#define KC_W     0x1A
#define KC_X     0x1B
#define KC_Y     0x1C
#define KC_Z     0x1D
#define KC_1     0x1E
#define KC_2     0x1F
#define KC_3     0x20
#define KC_4     0x21
#define KC_5     0x22
#define KC_6     0x23
#define KC_7     0x24
#define KC_8     0x25
#define KC_9     0x26
#define KC_0     0x27
#define KC_ENTER 0x28
#define KC_BSPC  0x2A
#define KC_SPACE 0x2C
#define KC_DOT   0x37
#define KC_COMMA 0x36
#define KC_DEL   0x4C
#define KC_RIGHT 0x4F
#define KC_LEFT  0x50

// Modifier flags (sent in modifier byte, not keycode byte)
#define MOD_LCTRL  0x01
#define MOD_LSHIFT 0x02
#define MOD_LGUI   0x08

// Special marker values (above normal HID range)
#define LAYER_1_HOLD 0xF1  // LT(1, KC_DOT)
#define LAYER_2_HOLD 0xF2  // LT(2, KC_COMMA)

static uint8_t current_layer = 0;

// Keymap: [layer][row][col]
// Matches your QMK layout exactly
static const uint8_t keymap[NUM_LAYERS][MATRIX_ROWS][MATRIX_COLS] = {
    // Layer 0: Base
    {
        { KC_Q,  KC_W,    KC_E,  KC_R,    KC_T,    KC_Y,    KC_U,        KC_I,        KC_O,    KC_P     },
        { KC_A,  KC_S,    KC_D,  KC_F,    KC_G,    KC_H,    KC_J,        KC_K,        KC_L,    KC_RIGHT },
        { 0xF3,  KC_Z,    KC_X,  KC_C,    KC_V,    KC_B,    KC_N,        KC_M,        0xF4,    KC_LEFT  },
        { KC_NO, KC_NO,   0xF5,  KC_SPACE,KC_ENTER,KC_BSPC, LAYER_1_HOLD,LAYER_2_HOLD,KC_NO,   KC_NO    }
    },
    // Layer 1: Numbers
    {
        { KC_1,  KC_2,  KC_3,  KC_4,    KC_5,    KC_6,    KC_7,        KC_8,  KC_9,  KC_0    },
        { KC_DEL,KC_S,  KC_D,  KC_F,    KC_G,    KC_H,    KC_J,        KC_K,  KC_L,  KC_BSPC },
        { KC_Z,  KC_X,  KC_C,  KC_V,    KC_B,    KC_N,    KC_M,        0xF2,  0xF4,  KC_LEFT },
        { KC_NO, KC_NO, 0xF5,  KC_SPACE,KC_ENTER,KC_BSPC, LAYER_1_HOLD,KC_NO, KC_NO, KC_NO   }
    },
    // Layer 2: Media/extra
    {
        { KC_1,  KC_2,  KC_E,  KC_R,    KC_T,    KC_Y,    KC_U,        KC_I,  KC_O,  KC_P    },
        { KC_A,  KC_S,  KC_D,  KC_F,    KC_G,    KC_H,    KC_J,        KC_K,  KC_L,  KC_RIGHT},
        { KC_Z,  KC_X,  KC_C,  KC_V,    KC_B,    KC_N,    KC_M,        0xF2,  0xF4,  KC_LEFT },
        { KC_NO, KC_NO, 0xF5,  KC_SPACE,KC_ENTER,KC_BSPC, LAYER_1_HOLD,KC_NO, KC_NO, KC_NO   }
    }
};

static uint8_t prev_debounced[MATRIX_ROWS] = {0};

void process_keys(uint8_t *debounced) {
    // Check layer hold keys first
    uint8_t layer1_held = (debounced[3] >> 6) & 1;
    uint8_t layer2_held = (debounced[3] >> 7) & 1;

    if (layer1_held)       current_layer = 1;
    else if (layer2_held)  current_layer = 2;
    else                   current_layer = 0;

    // Build HID report: up to 6 simultaneous keys + modifier byte
    uint8_t modifier = 0;
    uint8_t keys[6] = {0};
    uint8_t key_count = 0;

    for (int r = 0; r < MATRIX_ROWS; r++) {
        for (int c = 0; c < MATRIX_COLS; c++) {
            if (!((debounced[r] >> c) & 1)) continue;

            uint8_t kc = keymap[current_layer][r][c];

            // Handle special codes
            if (kc == 0xF3) { modifier |= MOD_LSHIFT; continue; }  // Left Shift
            if (kc == 0xF4) { modifier |= MOD_LGUI;   continue; }  // Left GUI
            if (kc == 0xF5) { modifier |= MOD_LCTRL;  continue; }  // Left Ctrl
            if (kc == LAYER_1_HOLD || kc == LAYER_2_HOLD) continue; // layer keys
            if (kc == KC_NO) continue;

            if (key_count < 6) {
                keys[key_count++] = kc;
            }
        }
    }

    // Only send report if something changed
    uint8_t changed = 0;
    for (int r = 0; r < MATRIX_ROWS; r++) {
        if (debounced[r] != prev_debounced[r]) { changed = 1; break; }
    }

    if (changed && tud_hid_ready()) {
        tud_hid_keyboard_report(0, modifier, keys);
        for (int r = 0; r < MATRIX_ROWS; r++) prev_debounced[r] = debounced[r];
    }
}
