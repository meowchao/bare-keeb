#pragma once

// Use TinyUSB in device mode
#define CFG_TUSB_RHPORT0_MODE   OPT_MODE_DEVICE

// RP2040 uses its own hardware USB
#define CFG_TUSB_OS             OPT_OS_PICO

// Enable HID class, one instance
#define CFG_TUD_HID             1

// Disable everything else
#define CFG_TUD_CDC             0
#define CFG_TUD_MSC             0
#define CFG_TUD_MIDI            0
#define CFG_TUD_VENDOR          0

// HID buffer size
#define CFG_TUD_HID_EP_BUFSIZE  16
