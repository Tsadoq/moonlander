// Word and line movement, screenshots and accents, in the form each system expects.
#pragma once

typedef struct {
    uint16_t mac_dead, mac_letter, linux_dead, linux_letter;
} accent_t;

// macOS: the Option dead keys of the U.S. and ABC layouts.
// Linux: the us(altgr-intl) layout.
static const accent_t accents[] = {
    {A(KC_GRV), KC_A, ALGR(KC_GRV), KC_A}, // à
    {A(KC_GRV), KC_E, ALGR(KC_GRV), KC_E}, // è
    {A(KC_GRV), KC_I, ALGR(KC_GRV), KC_I}, // ì
    {A(KC_GRV), KC_O, ALGR(KC_GRV), KC_O}, // ò
    {A(KC_GRV), KC_U, ALGR(KC_GRV), KC_U}, // ù
    {A(KC_E), KC_E, KC_NO, ALGR(KC_E)},    // é
    {A(KC_U), KC_A, KC_NO, ALGR(KC_Q)},    // ä
    {A(KC_U), KC_O, KC_NO, ALGR(KC_P)},    // ö
    {A(KC_U), KC_U, KC_NO, ALGR(KC_Y)},    // ü
    {KC_NO, A(KC_S), KC_NO, ALGR(KC_S)},   // ß
};

static void send_accent(uint16_t keycode) {
    const accent_t *a      = &accents[keycode - A_AGRV];
    const bool      mac    = mode_is_mac();
    const uint16_t  dead   = mac ? a->mac_dead : a->linux_dead;
    const uint16_t  letter = mac ? a->mac_letter : a->linux_letter;
    const uint8_t   mods   = get_mods();
    const bool      shift  = ((mods | get_weak_mods() | get_oneshot_mods()) & MOD_MASK_SHIFT) && keycode != A_SZ;

    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    if (dead != KC_NO) tap_code16(dead);
    tap_code16(shift ? S(letter) : letter);
    set_mods(mods);
    send_keyboard_report();
}

static bool typing_process(uint16_t keycode, keyrecord_t *record) {
    static uint16_t held[5];
    const bool      mac = mode_is_mac();
    uint16_t        code;
    switch (keycode) {
        case K_WLEFT:
            code = mac ? A(KC_LEFT) : C(KC_LEFT);
            break;
        case K_WRGHT:
            code = mac ? A(KC_RGHT) : C(KC_RGHT);
            break;
        case K_LSTRT:
            code = mac ? G(KC_LEFT) : KC_HOME;
            break;
        case K_LEND:
            code = mac ? G(KC_RGHT) : KC_END;
            break;
        case K_PRINT:
            // Super+Shift+s, the area screenshot, on the Mac.
            code = mac ? LCA(S(KC_S)) : KC_PSCR;
            break;
        case A_AGRV ... A_SZ:
            if (record->event.pressed) {
                send_accent(keycode);
                clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
            }
            return false;
        default:
            return true;
    }
    // Release what was pressed, even if the mode changed in between.
    if (record->event.pressed) {
        held[keycode - K_WLEFT] = code;
        register_code16(code);
    } else {
        unregister_code16(held[keycode - K_WLEFT]);
    }
    return false;
}
