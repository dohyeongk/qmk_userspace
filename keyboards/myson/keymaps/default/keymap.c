// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#define U_UND LCTL(KC_Z)
#define U_CUT LSFT(KC_DEL)
#define U_CPY LCTL(KC_INS)
#define U_PST LSFT(KC_INS)
#define U_RDO LCTL(LSFT(KC_Z))

enum layers {
    _BASE = 0,
    _TAP,
    _MOD,
    _MED,
    _NAV,
    _MSE,
    _SYM,
    _NUM,
    _FUN,
};

enum {
    TD_BOOT,
};

void td_boot_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 3) {
        reset_keyboard();
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_BOOT] = ACTION_TAP_DANCE_FN(td_boot_finished),
};

#define UL_ESC LT(_MED, KC_ESC)
#define UL_TAB LT(_MSE, KC_TAB)
#define UL_ENT LT(_NAV, KC_ENT)
#define UL_BSPC LT(_SYM, KC_BSPC)
#define UL_SPC LT(_NUM, KC_SPC)
#define UL_DEL LT(_FUN, KC_DEL)


// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // Base
  [_BASE] = LAYOUT(
             KC_Q,        KC_W,        KC_E,        KC_R,        KC_T,    KC_Y,    KC_U,        KC_I,        KC_O,        KC_P,
    UL_ESC,  GUI_T(KC_A), ALT_T(KC_S), CTL_T(KC_D), SFT_T(KC_F), KC_G,    KC_H,    SFT_T(KC_J), CTL_T(KC_K), ALT_T(KC_L), GUI_T(KC_SCLN), KC_QUOT,
    KC_LCTL, KC_Z,        KC_X,        KC_C,        KC_V,        KC_B,    KC_N,    KC_M,        KC_COMM,     KC_DOT,      KC_SLSH,        KC_MINS,
                                       UL_TAB,      UL_ENT,      KC_LSFT, UL_BSPC, UL_SPC,      UL_DEL
              ),

  // Tap (homerow mods disabled)
  [_TAP] = LAYOUT(
               KC_Q, KC_W, KC_E,   KC_R,   KC_T,    KC_Y,    KC_U,   KC_I,    KC_O,   KC_P,
    UL_ESC,    KC_A, KC_S, KC_D,   KC_F,   KC_G,    KC_H,    KC_J,   KC_K,    KC_L,   KC_SCLN, KC_QUOT,
    OSL(_MOD), KC_Z, KC_X, KC_C,   KC_V,   KC_B,    KC_N,    KC_M,   KC_COMM, KC_DOT, KC_SLSH, KC_MINS,
                           UL_TAB, UL_ENT, KC_LSFT, UL_BSPC, UL_SPC, UL_DEL
              ),

  // One-shot mods
  [_MOD] = LAYOUT(
             _______,       _______,       _______,       _______,       _______, _______, _______,       _______,       _______,       _______,
    KC_ESC,  OSM(MOD_LGUI), OSM(MOD_LALT), OSM(MOD_LCTL), OSM(MOD_LSFT), _______, _______, OSM(MOD_LSFT), OSM(MOD_LCTL), OSM(MOD_LALT), OSM(MOD_LGUI), _______,
    _______, _______,       _______,       _______,       _______,       _______, _______, _______,       _______,       _______,       _______,       _______,
                                           _______,       _______,       _______, _______, _______,       _______
              ),

  // Media
  [_MED] = LAYOUT(
             XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, HYPR(KC_L), HYPR(KC_T), HYPR(KC_C), HYPR(KC_E), XXXXXXX,
    _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, HYPR(KC_A), KC_MPRV,    KC_VOLD,    KC_VOLU,    KC_MNXT, _______,
    _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX,    KC_BRID,    KC_BRIU,    XXXXXXX, _______,
                               XXXXXXX, XXXXXXX, XXXXXXX, KC_MSTP,    KC_MPLY,    KC_MUTE
              ),
  
  // Nav
  [_NAV] = LAYOUT(
             U_UND,   U_CUT,   U_CPY,   U_PST,   U_RDO,   U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
    _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
    _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_INS,  KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
                               XXXXXXX, XXXXXXX, XXXXXXX, KC_ENT,  KC_BSPC, KC_DEL
              ),

  // Mouse
  [_MSE] = LAYOUT(
                 XXXXXXX, XXXXXXX, MS_ACL0, MS_ACL2, XXXXXXX, U_RDO,   U_PST,   U_CPY,   U_CUT,   U_UND,
    TD(TD_BOOT), KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, XXXXXXX, MS_LEFT, MS_DOWN, MS_UP,   MS_RGHT, _______,
    TG(_TAP),    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, _______,
                                   XXXXXXX, XXXXXXX, XXXXXXX, MS_BTN2, MS_BTN1, MS_BTN3
              ),

  // Symbol
  [_SYM] = LAYOUT(
             KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    _______, KC_COLN, KC_DLR,  KC_PERC, KC_CIRC, KC_PLUS, XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, _______,
    _______, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_PIPE, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                               KC_LPRN, KC_RPRN, KC_UNDS, XXXXXXX, XXXXXXX, XXXXXXX
              ),
  
  // Number
  [_NUM] = LAYOUT(
             KC_LBRC, KC_7, KC_8,   KC_9, KC_RBRC, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    _______, KC_SCLN, KC_4, KC_5,   KC_6, KC_EQL,  XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, _______,
    _______, KC_GRV,  KC_1, KC_2,   KC_3, KC_BSLS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                            KC_DOT, KC_0, KC_MINS, XXXXXXX, XXXXXXX, XXXXXXX
              ),

  // Fun
  [_FUN] = LAYOUT(
             KC_F12, KC_F7, KC_F8,   KC_F9,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    _______, KC_F11, KC_F4, KC_F5,   KC_F6,   XXXXXXX, XXXXXXX, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, TD(TD_BOOT),
    _______, KC_F10, KC_F1, KC_F2,   KC_F3,   KC_BRK,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, TG(_TAP),
                            KC_APP,  KC_SPC,  KC_TAB,  XXXXXXX, XXXXXXX, XXXXXXX
              ),  
};
// clang-format on

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case GUI_T(KC_A):
        case ALT_T(KC_S):
        case CTL_T(KC_D):
        case SFT_T(KC_F):
        case SFT_T(KC_J):
        case CTL_T(KC_K):
        case ALT_T(KC_L):
        case GUI_T(KC_SCLN):
            return 0;
        default:
            return QUICK_TAP_TERM;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        bool is_esc = (keycode == KC_ESC) || (keycode == UL_ESC && record->tap.count > 0);
        if (is_esc && (get_oneshot_mods() || get_oneshot_locked_mods() || is_oneshot_layer_active())) {
            clear_oneshot_mods();
            clear_oneshot_locked_mods();
            if (is_oneshot_layer_active()) {
                layer_off(get_oneshot_layer());
                reset_oneshot_layer();
            }
            return false;
        }
    }
    return true;
}
