// Lets the real keymap files compile in QMK's simulator, which has no lights and a small matrix.
#pragma once
#include "quantum.h"
#include "color.h"
static inline RGB shim_hsv_to_rgb(HSV) { return RGB{}; }
#define hsv_to_rgb shim_hsv_to_rgb
#define ZSA_SAFE_RANGE SAFE_RANGE
#define LED_LEVEL KC_NO
#define RGB_MATRIX_LED_COUNT 72
#define LED_FLAG_NONE 0
static struct { bool rgb_control; } rawhid_state;
static struct { bool disable_layer_led; } keyboard_config;
typedef struct { HSV hsv; } shim_rgb_config_t;
#define rgb_config_t shim_rgb_config_t
shim_rgb_config_t rgb_matrix_config = {};
static inline void rgb_matrix_enable(void) {}
static inline int  rgb_matrix_get_flags(void) { return 0; }
static inline void rgb_matrix_set_color(int, int, int, int) {}
static inline void rgb_matrix_set_color_all(int, int, int) {}
static inline void rgblight_mode(int) {}
static inline void rgblight_sethsv(int, int, int) {}
static inline void mode_lights(void) {}
#define XX KC_NO
#define LAYOUT_moonlander(k0A,k0B,k0C,k0D,k0E,k0F,k0G,k6A,k6B,k6C,k6D,k6E,k6F,k6G,k1A,k1B,k1C,k1D,k1E,k1F,k1G,k7A,k7B,k7C,k7D,k7E,k7F,k7G,k2A,k2B,k2C,k2D,k2E,k2F,k2G,k8A,k8B,k8C,k8D,k8E,k8F,k8G,k3A,k3B,k3C,k3D,k3E,k3F,k9B,k9C,k9D,k9E,k9F,k9G,k4A,k4B,k4C,k4D,k4E,k5D,kBD,kAC,kAD,kAE,kAF,kAG,k5A,k5B,k5C,kBE,kBF,kBG) \
 {{k0A,k0B,k0C,k0D,k0E,k0F,k0G},{k1A,k1B,k1C,k1D,k1E,k1F,k1G},{k2A,k2B,k2C,k2D,k2E,k2F,k2G},{k3A,k3B,k3C,k3D,k3E,k3F,XX},{k4A,k4B,k4C,k4D,k4E,XX,XX},{k5A,k5B,k5C,k5D,XX,XX,XX},{k6A,k6B,k6C,k6D,k6E,k6F,k6G},{k7A,k7B,k7C,k7D,k7E,k7F,k7G},{k8A,k8B,k8C,k8D,k8E,k8F,k8G},{XX,k9B,k9C,k9D,k9E,k9F,k9G},{XX,XX,kAC,kAD,kAE,kAF,kAG},{XX,XX,XX,kBD,kBE,kBF,kBG}}
