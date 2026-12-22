// Mac mode: one layout whose modifiers fit the computer it is plugged into.
//
//   Key          Linux    macOS
//   K_SUPER      Super    Ctrl+Option (the window manager's modifier)
//   K_APP        Ctrl     right Cmd (Ghostty turns it back into Ctrl)
//   K_APP+Tab    Ctrl+Tab real Ctrl+Tab
#pragma once

#include "os_detection.h"

enum mode_setting { MODE_AUTO = 0, MODE_MAC = 1, MODE_LINUX = 2 };

// Marks a value this firmware saved, so old contents of the memory read as automatic.
#define MODE_MAGIC 0x4D560000UL

static uint8_t mode_setting = MODE_AUTO;
static uint8_t super_count = 0, super_mods = 0;
static uint8_t app_count = 0, app_mods = 0;
static bool    app_tab_down = false;

static bool mode_is_mac(void) {
    if (mode_setting != MODE_AUTO) return mode_setting == MODE_MAC;
    os_variant_t os = detected_host_os();
    // Some Macs start up the way an iPad does, so both count as a Mac.
    return os == OS_MACOS || os == OS_IOS;
}

static void mode_load(void) {
    uint32_t saved = eeconfig_read_user();
    mode_setting   = (saved & 0xFFFF0000UL) == MODE_MAGIC && (saved & 0xFFFF) <= MODE_LINUX ? (saved & 0xFFFF) : MODE_AUTO;
}

static void mode_save(uint8_t setting) {
    mode_setting = setting;
    eeconfig_update_user(MODE_MAGIC | setting);
}

// Each key releases exactly what it pressed, even if the mode changes in between.
static void super_key(bool pressed) {
    if (pressed) {
        if (super_count++ == 0) {
            super_mods = mode_is_mac() ? MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) : MOD_BIT(KC_LGUI);
            register_mods(super_mods);
        }
    } else if (super_count && --super_count == 0) {
        unregister_mods(super_mods);
    }
}

static void app_key(bool pressed) {
    if (pressed) {
        if (app_count++ == 0) {
            app_mods = mode_is_mac() ? MOD_BIT(KC_RGUI) : MOD_BIT(KC_LCTL);
            register_mods(app_mods);
        }
    } else if (app_count && --app_count == 0) {
        unregister_mods(app_mods);
    }
}

// Browsers switch tabs with Ctrl+Tab on macOS too. Returns true if it handled the key.
static bool app_tab(bool pressed) {
    if (pressed) {
        if (!app_count || app_mods != MOD_BIT(KC_RGUI)) return false;
        unregister_mods(app_mods);
        register_mods(MOD_BIT(KC_LCTL));
        register_code(KC_TAB);
        app_tab_down = true;
        return true;
    }
    if (!app_tab_down) return false;
    app_tab_down = false;
    unregister_code(KC_TAB);
    unregister_mods(MOD_BIT(KC_LCTL));
    if (app_count) register_mods(app_mods);
    return true;
}

// Returns false if the key was handled here.
static bool mode_process(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;
    switch (keycode) {
        case K_SUPER:
            super_key(pressed);
            return false;
        case K_APP:
            app_key(pressed);
            return false;
        case KC_TAB:
            return !app_tab(pressed);
        case K_MAC:
            if (pressed) mode_save(MODE_MAC);
            return false;
        case K_LINUX:
            if (pressed) mode_save(MODE_LINUX);
            return false;
        case K_AUTO:
            if (pressed) mode_save(MODE_AUTO);
            return false;
    }
    return true;
}

#ifdef RGB_MATRIX_ENABLE
// Left red key: orange on a Mac, blue on Linux, red if the computer was not recognised.
// Right red key: white while the mode is forced.
#    define LED_LEFT_RED 35
#    define LED_RIGHT_RED 71
static void mode_light(uint8_t led, uint8_t h, uint8_t s) {
    RGB rgb = hsv_to_rgb((HSV){h, s, rgb_matrix_config.hsv.v});
    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
}

static void mode_lights(void) {
    if (mode_is_mac()) {
        mode_light(LED_LEFT_RED, 20, 255);
    } else if (mode_setting == MODE_AUTO && detected_host_os() == OS_UNSURE) {
        mode_light(LED_LEFT_RED, 0, 255);
    } else {
        mode_light(LED_LEFT_RED, 152, 255);
    }
    if (mode_setting != MODE_AUTO) mode_light(LED_RIGHT_RED, 0, 0);
}
#endif
