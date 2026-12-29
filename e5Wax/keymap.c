#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

enum custom_keycodes {
  CKC_BEGIN = ZSA_SAFE_RANGE, // no longer required since sm_td 5.0
  RGB_SLD,
  HSV_169_255_255,
  ST_MACRO_0,
};
#include "sm_td.h"

#define MOD_BIT_MEH MOD_BIT(KC_LEFT_SHIFT) | MOD_BIT(KC_LEFT_ALT) | MOD_BIT(KC_LEFT_CTRL)
smtd_resolution on_smtd_action(uint16_t keycode, smtd_action action, uint8_t tap_count) {
  switch(keycode){
    SMTD_MT(KC_A, KC_LEFT_GUI, 1)
    SMTD_MT(KC_S, KC_LEFT_ALT, 1)
    SMTD_MT(KC_D, KC_LEFT_CTRL, 1)
    SMTD_MT(KC_F, KC_LEFT_SHIFT, 1)
    // SMTD_MT(KC_G, MOD_BIT_MEH, 1)
    // SMTD_MT(KC_H, MOD_BIT_MEH, 1)
    SMTD_MT(KC_J, KC_RIGHT_SHIFT, 1)
    SMTD_MT(KC_K, KC_RIGHT_CTRL, 1)
    SMTD_MT(KC_L, KC_LEFT_ALT, 1)
    SMTD_MT(KC_SCLN, KC_LEFT_GUI, 1)
    SMTD_LT(KC_ENTER, 1)
    SMTD_LT(KC_SPACE, 2)
  }
  return SMTD_RESOLUTION_UNHANDLED;
}

uint32_t get_smtd_timeout(uint16_t keycode, smtd_timeout timeout) {
  uint32_t default_timeout = get_smtd_timeout_default(timeout);
  uint32_t really_dangerous_extend = 150;
  uint32_t dangerous_extend = 50;
  switch (keycode) {
    case KC_L:
    case KC_S:
      switch(timeout) {
        case SMTD_TIMEOUT_TAP:
          return default_timeout + really_dangerous_extend;
        case SMTD_TIMEOUT_RELEASE:
          return default_timeout - (really_dangerous_extend >> 3);
        default:
          break;
      }

    case KC_SCLN:
    case KC_A:
      switch(timeout) {
        case SMTD_TIMEOUT_TAP:
          return default_timeout + dangerous_extend;
        case SMTD_TIMEOUT_RELEASE:
          return default_timeout - (dangerous_extend >> 3);
        default:
          break;
      }
  }

  return default_timeout;
}

bool smtd_feature_enabled(uint16_t keycode, smtd_feature feature) {
  switch (keycode) {
    case KC_J:
    case KC_K:
      // These keys participate in a QMK Combo. Avoid reprocessing their
      // resolved taps through the Combo pipeline a second time.
      if (feature == SMTD_FEATURE_PIPELINE_TAPS) {
        return false;
      }
      break;
  }

  return smtd_feature_enabled_default(keycode, feature);
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LALT_T(KC_S):
        case LALT_T(KC_L):
            return TAPPING_TERM + 50;
        default:
            return TAPPING_TERM;
    }
}

#ifdef qmk_alt
#define CH_S LALT_T(KC_S)
#define CH_L LALT_T(KC_L)
#else
#define CH_S KC_S
#define CH_L KC_L
#endif


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_voyager(
    KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,                                          KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         
    CW_TOGG,        KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,                                           KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_BSLS,        
    KC_ESCAPE,      KC_A,           CH_S,           KC_D,           KC_F,           KC_G,                                           KC_H,           KC_J,           KC_K,           CH_L,           KC_SCLN,        KC_QUOTE,
    KC_SPACE,       KC_Z,           KC_X,           KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         KC_SLASH,       LALT(LSFT(KC_INSERT)),
                                                    KC_ENTER,       KC_TAB,                                         KC_BSPC,        KC_SPC
  ),
  [1] = LAYOUT_voyager(
    KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,                                          KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         
    KC_TILD,        KC_EXLM,        KC_AT,          KC_HASH,        KC_DLR,         KC_PERC,                                        KC_SLASH,       KC_7,           KC_8,           KC_9,           KC_MINUS,       KC_F12,         
    KC_TRANSPARENT, KC_GRAVE,       KC_LBRC,        KC_LCBR,        KC_LPRN,        KC_AMPR,                                        KC_ASTR,        KC_4,           KC_5,           KC_6,           KC_EQUAL,       ST_MACRO_0,     
    KC_NO,          KC_UNDS,        KC_RBRC,        KC_RCBR,        KC_RPRN,        KC_CIRC,                                        KC_PLUS,        KC_1,           KC_2,           KC_3,           KC_DOT,         KC_ENTER,       
                                                    KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_DELETE,      KC_0
  ),
  [2] = LAYOUT_voyager(
    RGB_MODE_FORWARD,KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,                                          KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         
    TOGGLE_LAYER_COLOR,KC_TRANSPARENT, KC_AUDIO_VOL_DOWN,KC_AUDIO_VOL_UP,KC_AUDIO_MUTE,  RGB_SLD,                                        KC_PAGE_UP,     KC_HOME,        KC_UP,          KC_END,         KC_MS_BTN5,     KC_F12,         
    RGB_TOG,        KC_LEFT_GUI,    KC_LEFT_ALT,    KC_LEFT_CTRL,   KC_LEFT_SHIFT,  KC_TRANSPARENT,                                 KC_PGDN,        KC_LEFT,        KC_DOWN,        KC_RIGHT,       KC_MS_BTN4,     KC_F2,          
    KC_NO,          RGB_VAD,        RGB_VAI,        KC_TRANSPARENT, KC_TRANSPARENT, HSV_169_255_255,                                MEH(KC_F11),     LALT(KC_1),     KC_INSERT,      LALT(KC_F1),    MEH(KC_F12),    LSFT(KC_F2),    
                                                    KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [3] = LAYOUT_voyager(
    KC_GRAVE,       KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TAB,         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_A,           KC_S,           KC_D,           KC_F,           KC_G,                                           KC_H,           KC_J,           KC_K,           KC_L,           KC_SCLN,        KC_TRANSPARENT, 
    KC_LEFT_SHIFT,  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_RIGHT_SHIFT, 
                                                    KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_SPACE
  ),
};


const uint16_t PROGMEM combo0[] = { KC_BSLS, KC_QUOTE, KC_F11, COMBO_END};
const uint16_t PROGMEM combo_jk[] = { KC_J, KC_K, COMBO_END};

combo_t key_combos[COMBO_COUNT] = {
    COMBO_ACTION(combo0),
    COMBO_ACTION(combo_jk),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
  switch(combo_index) {
    case 0:
      if (pressed) {
        layer_invert(3);
      }
      break;
    case 1: // JK
      if (pressed) {
        tap_code16(KC_RIGHT_ALT);
      }
      break;
  }
}

bool get_combo_must_tap(uint16_t combo_index, combo_t *combo) {
  return true;
}


extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
  RGB rgb = hsv_to_rgb( hsv );
  float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
  return (RGB){ f * rgb.r, f * rgb.g, f * rgb.b };
}

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}

const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [1] = { {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219}, {139,238,219} },

    [2] = { {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245} },

    [3] = { {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191}, {215,113,191} },

};

void set_layer_color(int layer) {
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb_with_value(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  if (!keyboard_config.disable_layer_led) {
    switch (biton32(layer_state)) {
      case 1:
        set_layer_color(1);
        break;
      case 2:
        set_layer_color(2);
        break;
      case 3:
        set_layer_color(3);
        break;
     default:
        if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
          rgb_matrix_set_color_all(0, 0, 0);
        }
    }
  } else {
    if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
      rgb_matrix_set_color_all(0, 0, 0);
    }
  }

  return true;
}




// The bottom left key is a plain, holdable space. sm_td identifies keys by
// keycode, so KC_SPACE there would match the thumb key's SMTD_LT(KC_SPACE, 2).
// Presenting the key to sm_td as a keycode that on_smtd_action() doesn't handle
// makes sm_td replay the keymap's own keycode on press and release instead.
// It must still go through sm_td to stay in order with undecided tap-hold keys.
static bool process_smtd_by_position(uint16_t keycode, keyrecord_t *record) {
  const keypos_t bottom_left = MAKE_KEYPOS(3, 1);
  if (KEYEQ(record->event.key, bottom_left)) {
    return smtd_process_desired(keycode, record, KC_TRANSPARENT);
  }
  return process_smtd(keycode, record);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (!process_smtd_by_position(keycode, record)) {
    return false;
  }

  switch (keycode) {
  case QK_MODS ... QK_MODS_MAX:
    // Mouse and consumer keys (volume, media) with modifiers work inconsistently across operating systems,
    // this makes sure that modifiers are always applied to the key that was pressed.
    if (IS_MOUSE_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode)) || IS_CONSUMER_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
    if (record->event.pressed) {
        add_mods(QK_MODS_GET_MODS(keycode));
        send_keyboard_report();
        wait_ms(2);
        register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
        return false;
      } else {
        wait_ms(2);
        del_mods(QK_MODS_GET_MODS(keycode));
      }
    }
    break;
    case ST_MACRO_0:
    if (record->event.pressed) {
      SEND_STRING(SS_TAP(X_EQUAL)SS_DELAY(100)  SS_LSFT(SS_TAP(X_DOT)));
    }
    break;

    case RGB_SLD:
      if (record->event.pressed) {
        rgblight_mode(1);
      }
      return false;
    case HSV_169_255_255:
      if (record->event.pressed) {
        rgblight_mode(1);
        rgblight_sethsv(169,255,255);
      }
      return false;
  }
  return true;
}
