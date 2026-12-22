// One Moonlander layout for Linux and macOS. The README shows it drawn.
// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H
#include "version.h"
#ifndef ZSA_SAFE_RANGE
#    define ZSA_SAFE_RANGE SAFE_RANGE
#endif

enum custom_keycodes {
    K_SUPER = ZSA_SAFE_RANGE,
    K_APP,
    K_MAC,
    K_LINUX,
    K_AUTO,
#include "typing_keys.inc"
};

#include "mode.h"
#include "typing.h"

enum layers { BASE, SYM, NAV, ACCENT };

#define ESC_CTL MT(MOD_RCTL, KC_ESC)
#define TAB_SYM LT(SYM, KC_TAB)
#define ACCENTS OSL(ACCENT)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BASE] = LAYOUT_moonlander(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_ESC,       K_PRINT, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_EQL,
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    CW_TOGG,      ACCENTS, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
    ESC_CTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_UNDS,      KC_MINS, KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                           KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
    K_APP,   KC_MEH,  KC_HYPR, KC_DEL,  KC_LALT,          K_SUPER,      K_APP,            KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, K_SUPER,
                                        KC_SPC,  KC_BSPC, MO(NAV),      KC_HYPR, TAB_SYM, KC_ENT
  ),
  [SYM] = LAYOUT_moonlander(
    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   _______,      _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    _______, KC_AMPR, KC_EXLM, KC_LCBR, KC_RCBR, KC_RABK, _______,      _______, _______, KC_7,    KC_8,    KC_9,    KC_ASTR, KC_F12,
    _______, KC_EQL,  KC_MINS, KC_LPRN, KC_RPRN, KC_DQUO, _______,      _______, _______, KC_4,    KC_5,    KC_6,    KC_PLUS, _______,
    _______, KC_PIPE, KC_TILD, KC_LBRC, KC_RBRC, KC_LABK,                        _______, KC_1,    KC_2,    KC_3,    KC_SLSH, _______,
    _______, _______, _______, _______, _______,          _______,      _______,          KC_0,    KC_COMM, KC_DOT,  KC_EQL,  _______,
                                        _______, _______, _______,      _______, _______, _______
  ),
  [NAV] = LAYOUT_moonlander(
    _______, KC_BRID, KC_BRIU, _______, _______, _______, RGB_TOG,      _______, K_MAC,   K_LINUX, K_AUTO,  _______, _______, QK_BOOT,
    _______, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, KC_MUTE, _______,      _______, K_WLEFT, KC_PGDN, KC_PGUP, K_WRGHT, KC_DEL,  _______,
    _______, KC_MPLY, KC_LALT, K_APP,   KC_LSFT, _______, _______,      _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_BSPC, _______,
    _______, _______, _______, _______, _______, _______,                        K_LSTRT, _______, _______, K_LEND,  _______, _______,
    _______, _______, _______, _______, _______,          _______,      _______,          _______, _______, _______, _______, _______,
                                        _______, _______, _______,      _______, _______, _______
  ),
  [ACCENT] = LAYOUT_moonlander(
    _______, _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, A_AUML,  A_EACU,  A_EGRV,  _______, _______, _______,      _______, A_UUML,  A_UGRV,  A_IGRV,  A_OGRV,  A_OUML,  _______,
    _______, A_AGRV,  A_SZ,    _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,                        _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______,          _______,      _______,          _______, _______, _______, _______, _______,
                                        _______, _______, _______,      _______, _______, _______
  ),
};
// clang-format on

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == ESC_CTL || keycode == TAB_SYM;
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == ESC_CTL || keycode == TAB_SYM ? 0 : QUICK_TAP_TERM;
}

void keyboard_post_init_user(void) {
    rgb_matrix_enable();
    mode_load();
}

bool rgb_matrix_indicators_user(void) {
    if (rawhid_state.rgb_control) return false;
    if (!keyboard_config.disable_layer_led && get_highest_layer(layer_state) == BASE) {
        rgb_matrix_set_color_all(0, 0, 0);
        mode_lights();
    } else if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
        rgb_matrix_set_color_all(0, 0, 0);
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!mode_process(keycode, record)) return false;
    if (keycode == TAB_SYM && record->tap.count && app_tab(record->event.pressed)) return false;
    return typing_process(keycode, record);
}
