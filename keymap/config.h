#pragma once
#define USB_SUSPEND_WAKEUP_DELAY 0
#define LAYER_STATE_8BIT
#define RGB_MATRIX_STARTUP_SPD 60
// Restart and detect again when the dock moves the keyboard to the other laptop.
#define OS_DETECTION_KEYBOARD_RESET
#define SERIAL_NUMBER "tsadoq/1"
// The key left of A and the symbol thumb act as held as soon as another key goes down.
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
// Without this, Esc and then a quick Ctrl+w would repeat Esc.
#define QUICK_TAP_TERM_PER_KEY
