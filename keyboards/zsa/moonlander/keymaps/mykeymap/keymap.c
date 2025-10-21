#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#define MOON_LED_LEVEL LED_LEVEL
#define ML_SAFE_RANGE SAFE_RANGE
#include "CirquePinnacle.h"
// #include "customI2C.h"
#include "i2c_master.h"
#include <math.h>
#include "keymap_german.h"
#include "sendstring_german.h"
#include "keymap_introspection.h"

enum custom_keycodes {
  RGB_SLD = ML_SAFE_RANGE + 32,
  ST_MACRO_0,
  ST_MACRO_1,
  ST_MACRO_2,
  ST_MACRO_3,
  ST_MACRO_4,
  ST_MACRO_5,
  ST_MACRO_6,
  ST_MACRO_7,
  ST_MACRO_8,
  ST_MACRO_9,
  ST_MACRO_10,
  ST_MACRO_11,
};

//Idea for Modifier Layers:
// Hold down Ctrl enables ctrl key until other key is pressed
// if other key does not have a modifier, it will release the ctrl key and send only the other key
// enable ctrl again once other key is released?


#define SZ_COMMA DE_COMMA
#define SZ_DOT DE_DOT
#define SZ_SS DE_SS
#define SZ_HASH DE_HASH
#define SZ_PLUS DE_PLUS
#define SZ_MINS DE_MINS

//Windows Key Combos
// Win + D = Show Desktop
// Win + E = Open Explorer
// Win + L = Lock Computer
// Win + R = Run Dialog
// Win + S = Search
// Win + X = Open Quick Link Menu
// Win + Tab = Task View
// Win + Shift + S = Snipping Tool
// Win + Ctrl + D = New Virtual Desktop
// Win + Ctrl + Left/Right = Switch Virtual Desktop
// Win + Ctrl + F4 = Close Virtual Desktop

//Ctrl Key Combos
// Ctrl + A = Select All
// Ctrl + C = Copy
// Ctrl + X = Cut
// Ctrl + V = Paste
// Ctrl + Z = Undo
// Ctrl + Y = Redo
// Ctrl + F = Find
// Ctrl + H = Replace
// Ctrl + N = New Window
// Ctrl + O = Open File
// Ctrl + P = Print
// Ctrl + S = Save File
// Ctrl + W = Close Window
// Ctrl + Arrow Keys = Move Cursor by Word
// Ctrl + Shift + Arrow Keys = Select by Word
// Ctrl + Home/End = Move to Start/End of Document

//Shift Key Combos
// Shift + Arrow Keys = Select Text
// Shift + Delete = Permanently Delete File
// Shift + F10 = Open Context Menu
// Shift + Tab = Move Focus to Previous Element
// Shift + Insert = Paste from Clipboard
// Shift + Home/End = Select to Start/End of Line
// Shift + Page Up/Page Down = Select to Start/End of Page
// Shift + F1 = Help
// Shift + F2 = Rename File
// Shift + F3 = Change Case of Selected Text
// Shift + F4 = Open Address Bar in Explorer
// Shift + F5 = Refresh Page in Browser

// Alt Key Combos
// Alt + F4 = Close Window
// Alt + Tab = Switch Between Open Applications
// Alt + Esc = Switch Between Open Applications in Order
// Alt + Space = Open Window Menu
// Alt + Enter = Open Properties for Selected Item     
// Alt + D = Select Address Bar in Browser
// Alt + Left/Right = Navigate Back/Forward in Browser


// Learned Combos:
// Ctrl + Win + X = F12 = goto definition in VSCode
// Win + Arrows =  Home/End = GOTO beginning/end of line in VSCode
// Ctrl + Win + Arrows = F3/? = Find Next/Previous Word in VSCode

// Keyboard Areas
// Top Row:
  // Left Hand: 
    // 0-5
    // extra Key: 
  // Right Hand:
    // extra Key:
    // 6-0
    // /?
// Thumb Cluster: 12-15
// Dual Function Keys: 16-17
// Layer Switch Keys: 18-21

/*
Sonderzeichen und macros:

{}          '{[' / ']}' keys
()  shift + '{[' / ']}' keys
[]  alt +   '{[' / ']}' keys
<>  ctrl +  '{[' / ']}' keys

#           ':;' key
&   ctrl  + ':;' key
'   shift + ':;' key
=>  win   + ':;' key

.           '>.' key
:   shift + '>.' key
`   win   + '>.' key

,           '<,' key
;   shift + '<,' key
´   win   + '<,' key

-           [-2, -2] key
_   shift + [-2, -2] key
+   ctrl  + [-2, -2] key
^   win   + [-2, -2] key

+           [-1, -3] key
*   shift + [-1, -3] key
|   ctrl  + [-1, -3] key
~   win   + [-1, -3] key

ß           [-1, -1] key
?   shift + [-1, -1] key
/   ctrl  + [-1, -1] key
\   alt   + [-1, -1] key

0         + '0' key
=   shift + '0' key

9         + '9' key
)   shift + '9' key
   
8         + '8' key
(   shift + '8' key

7         + '7' key
/   shift + '7' key

6         + '6' key
/   shift + '6' key

5         + '5' key
%   shift + '5' key

4         + '4' key
$   shift + '4' key

3         + '3' key
§   shift + '3' key

2         + '2' key
"   shift + '2' key

1         + '1' key
!   shift + '1' key

ESC               + '' key
°           shift + 'ESC' key
Ctrl+Alt+f4 ctrl  + 'ESC' key
Alt+F4      alt   + '' key

*/


#define DE_AE KC_QUOT
#define DE_UE KC_LBRC
#define DE_OE KC_SCLN
// #define DE_LPRN S(KC_8)
// #define DE_RPRN S(KC_9)
#define DE_LESS KC_NUBS
#define DE_MORE S(KC_NUBS)
// #define DE_EQL S(KC_0)
// #define DE_SLSH S(KC_7)
// #define DE_AMPR S(KC_6)
// #define DE_PIPE ALGR(KC_NUBS)
// #define DE_CIRC KC_GRV
#define DE_QST S(KC_MINS)
// #define DE_BSLS ALGR(KC_MINS)

#define DUAL_FUNC_0 LT(7, KC_B)
#define DUAL_FUNC_1 LT(5, KC_F15)


#define KC___ KC_NO
// #define S_

#define LAYER_BASE 0
#define LAYER_FKEYS 1
#define LAYER_SHIFT 2
#define LAYER_CTRL 3
#define LAYER_GUI 4
#define LAYER_ALT 5
#define LAYER_CODING 6
#define LAYER_CONTROL 7
#define LAYER_MODMASK (1 << LAYER_SHIFT | 1 << LAYER_CTRL | 1 << LAYER_GUI | 1 << LAYER_ALT | 1 << LAYER_CODING)

//KC_LEFT_GUI
#define M_TH_R KC_ENTER
#define M_MOUSE_GESTURE QK_USER_0
#define M_MOUSE_SCROLL QK_USER_1
#define M_ESP32 KC_DELETE//QK_USER_2
#define M_HOLD_GUI QK_USER_3
#define M_HOLD_ALT QK_USER_4

#define ESP_NAV_LEFT QK_USER_10
#define ESP_NAV_UP QK_USER_11
#define ESP_NAV_RIGHT QK_USER_12
#define ESP_NAV_DOWN QK_USER_13
#define ESP_NAV_SUBMIT QK_USER_14
#define ESP_NAV_BACK QK_USER_15
#define ESP_CONNECTION QK_USER_16

#define ESP_CMD_REQUEST_KEYMAP 0x01
#define ESP_CMD_CONNECTION_MODE 0x02
#define ESP_CMD_NAV 0x03
#define ESP_CMD_NAV_PAYLOAD(keycode) (keycode - ESP_NAV_LEFT)

#define CONNECTION_MODE_USB 0x00
#define CONNECTION_MODE_BT 0x01

float song_usb[][2]   = SONG(E__NOTE(_D5), E__NOTE(_A4), Q__NOTE(_D5));
float song_bt[][2]   = SONG(E__NOTE(_A4), E__NOTE(_D5), Q__NOTE(_A4));

#include "tap_dance_utility.h"
//                                                                      |         Single Hold                        |                Double Tap       |      double tap hold                                                            |
#define TD_F_FUNC_NUM(num) TD_F_K(TD_F_FUNC_##num, KC_##num, layer_on(LAYER_FKEYS), layer_off(LAYER_FKEYS),   layer_invert(LAYER_FKEYS), {},    swap_hands_on(); layer_on(LAYER_FKEYS), swap_hands_off(); layer_off(LAYER_FKEYS))
TD_F_FUNC_NUM(F6)
TD_F_FUNC_NUM(F7)
TD_F_FUNC_NUM(6)
TD_F_FUNC_NUM(7)
TD_F_KK(TD_F_MEDIA_BCK, KC_MEDIA_REWIND, KC_MEDIA_PREV_TRACK)
TD_F_KK(TD_F_MEDIA_FWD, KC_MEDIA_FAST_FORWARD, KC_MEDIA_NEXT_TRACK)
TD_F_LLLL(TD_F_L_CONTROL, 0, LAYER_CONTROL, LAYER_CONTROL, LAYER_CONTROL)

typedef enum {
  MOUSE,
  SCROLLWHEEL,
  GESTURE
} trackpad_mode_t;
trackpad_mode_t trackpad_mode = MOUSE;

bool holdALT = false;
bool holdGUI = false;
bool usb_enabled = false;

void SetUSBEnabled(bool enabled) {
  if (usb_enabled == enabled) {
    return; // No change, do nothing
  }
  usb_enabled = enabled;;
  if (enabled) {
    dprintf("USB Enabled\n");
    PLAY_SONG(song_usb);
  } else {
    dprintf("USB Disabled\n");
    PLAY_SONG(song_bt);
  }
}

enum tap_dance_codes {
  DANCE_K_6,
  DANCE_K_7,
  DANCE_K_F6,
  DANCE_K_F7,
  DANCE_K_MEDIA_BCK,
  DANCE_K_MEDIA_FWD,
  DANCE_K_LAYER_CONTROL,
};
tap_dance_action_t tap_dance_actions[] = {
  [DANCE_K_6] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_FUNC_6_finished, TD_F_FUNC_6_reset),
  [DANCE_K_7] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_FUNC_7_finished, TD_F_FUNC_7_reset),
  [DANCE_K_F6] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_FUNC_F6_finished, TD_F_FUNC_F6_reset),
  [DANCE_K_F7] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_FUNC_F7_finished, TD_F_FUNC_F7_reset),
  [DANCE_K_MEDIA_BCK] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_MEDIA_BCK_finished, TD_F_MEDIA_BCK_reset),
  [DANCE_K_MEDIA_FWD] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_MEDIA_FWD_finished, TD_F_MEDIA_FWD_reset),
  [DANCE_K_LAYER_CONTROL] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, TD_F_L_CONTROL_finished, TD_F_L_CONTROL_reset),
};

#define M_LSFT LM(LAYER_SHIFT, MOD_LSFT)
#define M_LCTL LM(LAYER_CTRL, MOD_LCTL)
#define M_LGUI MO(LAYER_GUI)//, MOD_LGUI)
#define M_LGUI_H LM(LAYER_GUI, MOD_LGUI)
#define M_LALT MO(LAYER_ALT)//, MOD_LALT)
#define M_LALT_H LM(LAYER_ALT, MOD_LALT)
// Readme
//Idea use Tapdance: Single Hold = M_LALT, Double Tap and Hold = M_LALT_H instead of Control layer switch, or in addition to it
#define M_CTR_GUI MO(LAYER_CODING)
#define M_TH_1 KC_SPACE
#define M_TH_2 KC_LEFT_CTRL
#define M_TH_3 TD(DANCE_K_LAYER_CONTROL) //, MOD_LCTL)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [LAYER_BASE] = LAYOUT_moonlander(
      KC_ESCAPE,      KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           TD(DANCE_K_6),            /**/                  TD(DANCE_K_7),  KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           DE_SS,          
      KC_TAB,         KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           DE_Z,                     /**/                  M_MOUSE_GESTURE,DE_Z,           KC_U,           KC_I,           KC_O,           KC_P,           KC_BSPC,        
      KC_BSPC,        KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           KC_DELETE/*M_ESP32*/,     /**/                  M_MOUSE_SCROLL, KC_H,           KC_J,           KC_K,           KC_L,           DE_HASH,        DE_PLUS,        
      M_LSFT,         DE_Y,           KC_X,           KC_C,           KC_V,           KC_B,                                     /**/                                  KC_N,           KC_M,           KC_COMMA,       KC_DOT,         DE_MINS,        M_LSFT, 
      M_LCTL,         M_LGUI,         M_LALT,         KC_LEFT,        KC_RIGHT,                                       M_TH_R,   /**/  KC___,                                          KC_UP,          KC_DOWN,        DE_LCBR,        DE_RCBR,        KC_ENTER,       
                                                                                      M_TH_1,         M_TH_2,         M_TH_3,   /**/  KC___,          KC___,          KC___
    ),
  // Function Keys instead of Numbers
  [LAYER_FKEYS] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          TD(DANCE_K_F6),             /**/                  TD(DANCE_K_F7), KC_F8,          KC_F9,          KC_F10,         KC_F11,         KC_F12,         KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                           KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD SHFT
  [LAYER_SHIFT] = LAYOUT_moonlander(
    DE_DEG,         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_QST, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_DELETE, 
    KC_DELETE,      KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_QUOT,        DE_ASTR, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, DE_SCLN,        DE_COLN,        KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LCTL,        KC_LGUI,        KC_LALT,        KC_TRANSPARENT, KC_TRANSPARENT,                           KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, LSFT(KC_8),     LSFT(KC_9),     KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD CTRL
  [LAYER_CTRL] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_SLSH, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_DELETE, 
    KC_DELETE,      KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_AMPR,        DE_PIPE, 
    KC_LSFT,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, M_CTR_GUI,      KC_LALT,        KC_TRANSPARENT, KC_TRANSPARENT,                           KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, DE_LESS,        DE_MORE,        KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD GUI
  [LAYER_GUI] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, DE_AT,          KC_TRANSPARENT, DE_EURO,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, DE_UE,          KC_TRANSPARENT, DE_OE,          KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, DE_AE,          DE_SS,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT/*=>*/, DE_TILD, 
    KC_LSFT,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, DE_ACUT,        DE_GRV,         DE_CIRC,        KC_TRANSPARENT, 
    KC_LCTL,        KC_TRANSPARENT, KC_LALT,        KC_HOME,        KC_END,                                   KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, DE_SLSH,        DE_BSLS,        KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD ALT
  [LAYER_ALT] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_BSLS, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LSFT,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LCTL,        KC_LGUI,        KC_TRANSPARENT, LALT(KC_UP),    LALT(KC_DOWN),                            KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, DE_LBRC,        DE_RBRC,        KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD CTRL + GUI
  [LAYER_CODING] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_F12,         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, S(KC_F3),       KC_F3,                                    KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
                                                                              KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  //HOLD Outer THUMB Button
  [LAYER_CONTROL] = LAYOUT_moonlander(
    ESP_CONNECTION, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, ESP_NAV_BACK,   ESP_NAV_UP,     KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, ESP_NAV_LEFT,   ESP_NAV_DOWN,   ESP_NAV_RIGHT,  ESP_NAV_SUBMIT, KC_TRANSPARENT, QK_SWAP_HANDS_TOGGLE,       /**/            QK_SWAP_HANDS_TOGGLE, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, M_HOLD_GUI,     M_HOLD_ALT,     KC_AUDIO_VOL_DOWN, KC_AUDIO_VOL_UP,                  KC_MEDIA_PLAY_PAUSE,   /**/  KC_TRANSPARENT,                             KC_AUDIO_VOL_UP, KC_AUDIO_VOL_DOWN, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
                                                              TD(DANCE_K_MEDIA_BCK), TD(DANCE_K_MEDIA_FWD),   KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  // //HOLD LGUI
  // [LAYER_GUI] = LAYOUT_moonlander(
  //   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
  //   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
  //   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,             /**/                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
  //   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                             /**/                                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
  //   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                           KC_TRANSPARENT,   /**/  KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
  //                                                                             KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,   /**/  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  // ),
};
extern rgb_config_t rgb_matrix_config;

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}

const HSV PROGMEM layer_colors[] = {
  // #define LAYER_BASE 0
  {.h = 79, .s = 128, .v = 64 },
  // #define LAYER_FKEYS 1
  {.h = 36, .s = 255, .v = 180 },
  // #define LAYER_SHIFT 2
  {.h = 24, .s = 255, .v = 255 },
  // #define LAYER_CTRL 3
  {.h = 6, .s = 255, .v = 255 },
  // #define LAYER_GUI 4
  {.h = 138, .s = 255, .v = 255 },
  // #define LAYER_ALT 5
  {.h = 70, .s = 255, .v = 255 },
  // #define LAYER_CODING 6
  {.h = 215, .s = 255, .v = 255 },
  // #define LAYER_CONTROL 7
  {.h = 43, .s = 255, .v = 255 },
};

HSV on_color = {.h = 0, .s = 255, .v = 255 };
HSV off_color = {.h = 0, .s = 0, .v = 0 };

const keypos_t PROGMEM ledIndex2Matrix[] = {
  {0,0},{0,1},{0,2},{0,3},{0,4},{1,0},{1,1},{1,2},{1,3},{1,4},{2,0},{2,1},{2,2},{2,3},{2,4},{3,0},{3,1},
  {3,2},{3,3},{3,4},{4,0},{4,1},{4,2},{4,3},{4,4},{5,0},{5,1},{5,2},{5,3},{6,0},{6,1},{6,2},{0,5},{1,5},
  {2,5},{3,5},{6,6},{6,7},{6,8},{6,9},{6,10},{5,6},{5,7},{5,8},{5,9},{5,10},{4,6},{4,7},{4,8},{4,9},{4,10},
  {3,6},{3,7},{3,8},{3,9},{3,10},{2,6},{2,7},{2,8},{2,9},{2,10},{1,6},{1,7},{1,8},{1,9},{0,6},{0,7},{0,8},
  {6,11},{5,11},{4,11},{3,11},
};

const int8_t PROGMEM letMatrix2Index[12][8] = {
  { 0,  5,  10, 15, 20, 25, 29, -1 },
  { 1,  6,  11, 16, 21, 26, 30, -1 },
  { 2,  7,  12, 17, 22, 27, 31, -1 },
  { 3,  8,  13, 18, 23, 28, -1, -1 },
  { 4,  9,  14, 19, 24, -1, -1, -1 },
  { 32, 33, 34, 35, -1, -1, -1, -1 },
  { 65, 61, 56, 51, 46, 41, 36, -1 },
  { 66, 62, 57, 52, 47, 42, 37, -1 },
  { 67, 63, 58, 53, 48, 43, 38, -1 },
  { -1, 64, 59, 54, 49, 44, 39, -1 },
  { -1, -1, 60, 55, 50, 45, 40, -1 },
  { -1, -1, -1, 71, 70, 69, 68, -1 },
};

bool isFKey(keypos_t key) {
  if (
    (key.row == 0 && key.col > 0) ||
    (key.row == 6 && key.col < 6)
  ) {
    return true; // No modifier keys in the Number/Function buttons first and last rows
  }
  return false;
}

bool isModKey(keypos_t key) {
  switch (key.col) {
    case 0: // Left side
      switch (key.row) {
        case 3: // LSFT
        case 4: // LCTL
          return true;
      }
      return false;
    case 1:
      return key.row == 4; // LGUI
    case 2:
      return key.row == 4; // LALT
    case 6: 
      return key.row == 9; // RALT
    default:
      return false;
  }
}

void change_right_to_left_thumb(keypos_t *key) {
    if (key->row == 11){
      if (key->col == 3)      { key->row = 5; key->col = 3; }
      else if (key->col == 4) { key->row = 5; key->col = 2; }
      else if (key->col == 5) { key->row = 5; key->col = 1; }
      else if (key->col == 6) { key->row = 5; key->col = 0; }
    }
}

//Override the keymap function to return the keycode for a given key position
uint16_t keymap_key_to_keycode(uint8_t layer, keypos_t key) {
    change_right_to_left_thumb(&key);
    
    if (key.row < MATRIX_ROWS && key.col < MATRIX_COLS) {
        uint16_t keyCode = keycode_at_keymap_location(layer, key.row, key.col);
        if (keyCode == M_LALT && holdALT) {
          return M_LALT_H; // If the holdALT is active, return LM instead of MO
        } else if (keyCode == M_LGUI && holdGUI) {
            return M_LGUI_H; // If the holdGUI is active, return LM instead of MO
        }
        return keyCode;
    }
#ifdef ENCODER_MAP_ENABLE
    else if (key.row == KEYLOC_ENCODER_CW && key.col < NUM_ENCODERS) {
        return keycode_at_encodermap_location(layer, key.col, true);
    } else if (key.row == KEYLOC_ENCODER_CCW && key.col < NUM_ENCODERS) {
        return keycode_at_encodermap_location(layer, key.col, false);
    }
#endif // ENCODER_MAP_ENABLE
#ifdef DIP_SWITCH_MAP_ENABLE
    else if (key.row == KEYLOC_DIP_SWITCH_ON && key.col < NUM_DIP_SWITCHES) {
        return keycode_at_dip_switch_map_location(key.col, true);
    } else if (key.row == KEYLOC_DIP_SWITCH_OFF && key.col < NUM_DIP_SWITCHES) {
        return keycode_at_dip_switch_map_location(key.col, false);
    }
#endif // DIP_SWITCH_MAP_ENABLE

    return KC_NO;
}

void set_color(void) {
  //TODO handle swap hands
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    keypos_t key = ledIndex2Matrix[i];
    uint16_t keycode = KC_TRANSPARENT;
    HSV hsv = {0};
    layer_state_t layers = layer_state | default_layer_state;
    /* check top layer first */
    for (int8_t i = MAX_LAYER - 1; i >= 0; i--) {
      if (layers & ((layer_state_t)1 << i)) {
        // action = action_for_key(i, key);
        keycode = keymap_key_to_keycode(i, key);
        if (keycode != KC_TRANSPARENT){// || !isModKey(key)) {
          switch (keycode) {
            // case 
            case M_LGUI:
            case M_LGUI_H:
            case KC_LGUI:
            case KC_RGUI:
                hsv = layer_colors[LAYER_GUI];
                break;
            case M_LALT:
            case M_LALT_H:
            case KC_LALT:
            case KC_RALT:
                hsv = layer_colors[LAYER_ALT];
                break;
            case M_LSFT:
            case KC_LSFT:
            case KC_RSFT:
                hsv = layer_colors[LAYER_SHIFT];
                break;
            case M_LCTL:
            case KC_LCTL:
            case KC_RCTL:
                hsv = layer_colors[LAYER_CTRL];
                break;
            case M_CTR_GUI:
                hsv = layer_colors[LAYER_CODING];
                break;
                
            case M_HOLD_GUI:
                hsv = holdGUI ? on_color : off_color;
                break;
            case M_HOLD_ALT:
                hsv = holdALT ? on_color : off_color;
                break;
            case M_MOUSE_GESTURE:
                hsv = (trackpad_mode == GESTURE) ? on_color : off_color;
                break;
            case M_MOUSE_SCROLL:
                hsv = (trackpad_mode == SCROLLWHEEL) ? on_color : off_color;
                break;

            default:
              hsv = layer_colors[i];
              break;
          }
          break;
        }
        if (isFKey(key)) {
          // If the key is a Function key, we want to use the FKEYS layer color
          hsv = layer_colors[i];
          break;
        }
        else if (!isModKey(key)) {
          hsv = layer_colors[i];
          hsv.v = 64;
          break;
        }
      }
    }
    // dprintf("%i:(%i, %i)\n", i, key.col, key.row);
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb( hsv );
        float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
        rgb_matrix_set_color( i, f * rgb.r, f * rgb.g, f * rgb.b );   
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  if (keyboard_config.disable_layer_led) { return false; }

  set_color();
  uint8_t mods = get_mods();
  bool LED_1 = (mods & 0b1) != 0;     //CTRL
  bool LED_2 = (mods & 0b10) != 0;    //SHIFT
  bool LED_3 = (mods & 0b100) != 0;   //ALT
  bool LED_4 = (mods & 0b1000) != 0;  //GUI
  bool LED_5 = layer_state_is(LAYER_FKEYS);//(mods & 0b10000) != 0;
  bool LED_6 = swap_hands;//(mods & 0b100000) != 0;
  STATUS_LED_1(LED_1);
  STATUS_LED_2(LED_2);
  STATUS_LED_3(LED_3);
  STATUS_LED_4(LED_4);
  STATUS_LED_5(LED_5);
  STATUS_LED_6(LED_6);
  return true;
}

uint8_t cached_mods;
uint8_t temp_mods;
action_t get_layer_action(keypos_t key) {
  uint8_t layer = layer_switch_get_layer(key);
  if (layer <= LAYER_FKEYS)
    return action_for_keycode(KC_TRANSPARENT);
  return action_for_key(layer, key);
}

void clear_layer_mods(keyrecord_t *record, int layer, uint16_t key) {
  uint8_t mod = MOD_BIT(key);
  // Clear Mods from holding layer mod buttons to get clean layer override action  
  if ((layer_state & (1 << layer)) == 0)
    return;
  // action_t action = action_for_key(layer, record->event.key);
  action_t action = get_layer_action(record->event.key);
  if (action.code == ACTION_TRANSPARENT)/*  */
    return;
  if (isModKey(record->event.key)) {
    // dprintf("Not clearing Mod: %i, key is Mod\n", mod);
    return; //Don't clear if key is a Mod
  }
  if ((get_mods() & mod) == 0)
    return;
  del_mods(mod);
  cached_mods |= mod;
  // dprintf("Temporarily removing Mod: %i\n", mod);
  send_keyboard_report();
  // send_keyboard_report();
}

void add_layer_mods(keyrecord_t *record, int layer, uint16_t key) {
  // Clear Mods from holding layer mod buttons to get clean layer override action  
  if (record->event.pressed == false)
    return; //Only add on press
  if ((layer_state & (1 << layer)) == 0){
    // dprintf("Not on layer %i\n", layer);
    return;
  }
  uint8_t mod = MOD_BIT(key);
  if ((get_mods() & mod) != 0){
    dprintf("Already pressed Mod: %i\n", mod);
    return; //Already pressed
  }
  // action_t action = action_for_key(layer, record->event.key);
  action_t action = get_layer_action(record->event.key);
  if (action.code != ACTION_TRANSPARENT){
    // dprintf("Not transparent action %X4\n", action.code);
    return;
  }
  action = action_for_key(0, record->event.key);
  // if (action. == key) {
  //   // If the key is a modifier key and same as layer key, we don't want to add it as a layer mod
  //   return;
  // }
  add_mods(mod);
  if (
    // add more exceptions, where Modifier should be kept holding here
    !(mod == MOD_BIT(KC_LALT) && action.key.code == KC_TAB) &&
    !(mod == MOD_BIT(KC_RALT) && action.key.code == KC_TAB) &&
    !(mod == MOD_BIT(KC_LGUI) && action.key.code == KC_TAB)
  )
  {
    temp_mods |= mod;
  }
  // dprintf("Temporarily adding Mod: %i\n", mod);
  send_keyboard_report();
  // send_keyboard_report();
}

void send_command_to_esp32(uint8_t commandId, uint16_t payload);

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record)
{
  dprintf("Key Pressed: (%i, %i) - %i\n", record->event.key.col, record->event.key.row, keycode);

  clear_layer_mods(record, LAYER_SHIFT, KC_LSFT);
  clear_layer_mods(record, LAYER_CTRL, KC_LCTL);
  if (holdGUI)
    clear_layer_mods(record, LAYER_GUI, KC_LGUI);
  else
    add_layer_mods(record, LAYER_GUI, KC_LGUI);

  if (holdALT)
    clear_layer_mods(record, LAYER_ALT, KC_LALT);
  else
    add_layer_mods(record, LAYER_ALT, KC_LALT);
  // dprintf("pre process %X4\n", keycode);
  return true;
}

uint16_t lgui_press_time = 0;
uint16_t lalt_press_time = 0;
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case M_LGUI:
      if (!record->event.pressed){
        if (get_mods() & MOD_BIT(KC_LGUI))
          unregister_code16(KC_LGUI);
        else if (TIMER_DIFF_16(record->event.time, lgui_press_time) < TAPPING_TERM) { //TODO check if other key was pressed in mean time
          tap_code(KC_LGUI);
        }
      }
      else {
        lgui_press_time = record->event.time;
      }
    break;
    case M_LALT:
      if (!record->event.pressed){
        if (get_mods() & MOD_BIT(KC_LALT))
          unregister_code16(KC_LALT);
        else if (TIMER_DIFF_16(record->event.time, lalt_press_time) < TAPPING_TERM) { //TODO check if other key was pressed in mean time
          tap_code(KC_LALT);
        }
      }
      else {
        lalt_press_time = record->event.time;
      }
    break;
    case ESP_NAV_LEFT ... ESP_NAV_BACK:
      if (record->event.pressed) {
        send_command_to_esp32(ESP_CMD_NAV, ESP_CMD_NAV_PAYLOAD(keycode));
      }
      return false; // Don't process further, we handled it

    case ESP_CONNECTION:
      if (record->event.pressed) {
        SetUSBEnabled(!usb_enabled);
        send_command_to_esp32(ESP_CMD_CONNECTION_MODE, usb_enabled ? CONNECTION_MODE_USB : CONNECTION_MODE_BT);
      }
      break;
      
    case M_HOLD_GUI:
      if (record->event.pressed) {
        holdGUI = !holdGUI;
      }
      return false; // Don't process further, we handled it
    case M_HOLD_ALT:
      if (record->event.pressed) {
        holdALT = !holdALT;
      }
      return false; // Don't process further, we handled it

    case M_MOUSE_SCROLL:
      if (record->event.pressed)
        trackpad_mode = SCROLLWHEEL;
      else if (trackpad_mode == SCROLLWHEEL)
        trackpad_mode = MOUSE;
      return false;
    case M_MOUSE_GESTURE:
      if (record->event.pressed)
        trackpad_mode = GESTURE;
      else if (trackpad_mode == GESTURE)
        trackpad_mode = MOUSE;
      return false;


    case ST_MACRO_0:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_C)));
    }
    break;
    case ST_MACRO_1:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_U)));
    }
    break;
    case ST_MACRO_2:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_T)));
    }
    break;
    case ST_MACRO_3:
    if (record->event.pressed) {
      SEND_STRING(SS_TAP(X_KP_PLUS));
    }
    break;
    case ST_MACRO_4:
    if (record->event.pressed) {
      SEND_STRING(SS_LSFT(SS_TAP(X_4))SS_DELAY(100)  SS_LSFT(SS_TAP(X_2))SS_DELAY(100)  SS_LSFT(SS_TAP(X_2))SS_DELAY(100)  SS_TAP(X_LEFT));
    }
    break;
    case ST_MACRO_5:
    if (record->event.pressed) {
      SEND_STRING(SS_LSFT(SS_TAP(X_0))SS_DELAY(100)  SS_LSFT(SS_TAP(X_NUBS)));
    }
    break;
    case ST_MACRO_6:
    if (record->event.pressed) {
      SEND_STRING(SS_LALT(SS_TAP(X_KP_0) SS_TAP(X_KP_1) SS_TAP(X_KP_8) SS_TAP(X_KP_0) ));
    }
    break;
    case ST_MACRO_7:
    if (record->event.pressed) {
      SEND_STRING(SS_LALT(SS_TAP(X_KP_9) SS_TAP(X_KP_6) ));
    }
    break;
    case ST_MACRO_8:
    if (record->event.pressed) {
      SEND_STRING(SS_LALT(SS_TAP(X_KP_9) SS_TAP(X_KP_4) ));
    }
    break;
    case ST_MACRO_9:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_T)));
    }
    break;
    case ST_MACRO_10:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_C)));
    }
    break;
    case ST_MACRO_11:
    if (record->event.pressed) {
      SEND_STRING(SS_LCTL(SS_TAP(X_K))SS_DELAY(100)  SS_LCTL(SS_TAP(X_U)));
    }
    break;

    case DUAL_FUNC_0:
      if (record->tap.count > 0) {
        if (record->event.pressed) {
          register_code16(KC_LEFT_CTRL);
        } else {
          unregister_code16(KC_LEFT_CTRL);
        }
      } else {
        if (record->event.pressed) {
          layer_on(4);
        } else {
          layer_off(4);
        }  
      }  
      return false;
    case DUAL_FUNC_1:
      if (record->tap.count > 0) {
        if (record->event.pressed) {
          register_code16(KC_LEFT_GUI);
        } else {
          unregister_code16(KC_LEFT_GUI);
        }
      } else {
        if (record->event.pressed) {
          layer_on(7);
        } else {
          layer_off(7);
        }  
      }  
      return false;
    case RGB_SLD:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;
    // case 
  }
  return true;
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record)
{
  // dprintf("post process %X4\n", keycode);
  bool changed = false;
  if (cached_mods != 0){
    dprintf("Restoring Mods: %i\n", cached_mods);
    add_mods(cached_mods);
    changed = true;
    cached_mods = 0;
  }
  if (temp_mods != 0){
    dprintf("Removing temp Mods: %i\n", temp_mods);
    del_mods(temp_mods);
    changed = true;
    temp_mods = 0;
  }
  if (changed) {
    send_keyboard_report();
  }
}

// Cirque Trackpad Mouse Report

typedef enum {
  G_NONE,
  G_DOWN,
  // G_MOVE,
  // G_UP,
} gesture_state_t;

RelativeReport trackpad_data;
float xmod;
float ymod;

gesture_state_t gesture_state = G_NONE;
int gesture_delta_x = 0;
int gesture_delta_y = 0;

void pointing_device_driver_init(void) {
   i2c_init();
#if USE_SEMAPHORE
  chBSemObjectInit(&i2c_semaphore, false);
#endif
  //  chB
  //  tx_queue_create()
   
   is_trackpad_initialized();
}

void adjust_mouse(float factor){
  trackpad_data.x = -trackpad_data.x;  // invert the x-axis
  trackpad_data.y = -trackpad_data.y;  // invert the y-axis
  double angle = 45.0f * M_PI / 180.0f;
  //New calc without x-1 should be same. TODO: test later
  // double angle = -135.0f * M_PI / 180.0f;
  // invert the x-axis, use the others as is
  float xx = factor * (trackpad_data.x * cos(angle) - trackpad_data.y * sin(angle)) + xmod;
  float yy = -factor *(trackpad_data.x * sin(angle) + trackpad_data.y * cos(angle)) + ymod;

  int x = round(xx);
  int y = round(yy);
  xmod = xx - x;  // store the remainder for next time
  ymod = yy - y;  // store the remainder for next time
  if (x > 127) x = 127;  // limit to max value
  if (x < -127) x = -127;  // limit to min value
  if (y > 127) y = 127;  // limit to max value
  if (y < -127) y = -127;  // limit to min value
  trackpad_data.x = x;
  trackpad_data.y = y;
}

void adjust_scrollWheel(void) {
  int singleDirectionThreshold = 8;  // threshold for single direction movement
  trackpad_data.y = -trackpad_data.y;  // invert the y-axis for scroll wheel mode
  if (abs(trackpad_data.x) > singleDirectionThreshold && abs(trackpad_data.y) > singleDirectionThreshold) {
    
  }
  else if (abs(trackpad_data.x) > abs(trackpad_data.y)) {
    trackpad_data.y = 0;
  }
  else if (abs(trackpad_data.x) < abs(trackpad_data.y)) {
    trackpad_data.x = 0;
  }
  else {
    trackpad_data.x = 0;
    trackpad_data.y = 0;
  }
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
  if (!is_trackpad_initialized()){
    return mouse_report;  // return empty report if trackpad is not initialized
  }
  if (trackpad_available()) {  // is there new data?
    trackpad_read(&trackpad_data, true);  // get new data
    dprintf("Trackpad raw data: %i, %i\n", trackpad_data.x, trackpad_data.y);
    switch (trackpad_mode) {
      case MOUSE:
        adjust_mouse(1.5f);
        mouse_report.buttons = trackpad_data.buttons;
        if (trackpad_data.x || trackpad_data.y){
          mouse_report.x = trackpad_data.x;
          mouse_report.y = trackpad_data.y;
        }
        break;

      case SCROLLWHEEL:
        mouse_report.buttons = trackpad_data.buttons << 1;
        adjust_mouse(0.08f);
        adjust_scrollWheel();
        if (trackpad_data.x || trackpad_data.y){
          mouse_report.h = trackpad_data.x;
          mouse_report.v = trackpad_data.y;
        }
        break;
        
      case GESTURE:
        adjust_mouse(1.0f);
        if (trackpad_data.x || trackpad_data.y){
          if (gesture_state == G_NONE)
            gesture_state = G_DOWN;
          gesture_delta_x += trackpad_data.x;
          gesture_delta_y += trackpad_data.y;
        }
        else {
          if (gesture_state == G_DOWN){
            gesture_state = G_NONE;
          }
          gesture_delta_x = 0;
          gesture_delta_y = 0;
        }
      break;
    }
    
    dprintf("Trackpad adjusted data: %i, %i\n", trackpad_data.x, trackpad_data.y);
  }  // end if trackpad_available()
  else {
    // dprintln("Trackpad NO NEW DATA!");
  }

  return mouse_report;
}


//Custom Code

#define I2C_ESP32_ADDRESS 0x55 << 1

unsigned long frameIndex = 0;
bool request_keymap = false;

typedef struct __attribute__((packed)) {
  uint8_t commandId;
  uint16_t payload;
  // uint8_t checksum;
} esp_command_t;

typedef struct __attribute__((packed)) {
  layer_state_t layer;
  matrix_row_t matrix[MATRIX_ROWS];
} pressed_keys_t;

bool pressed_keys_changed = false;
bool sending_keymaps = false;
uint8_t send_keymaps_layer = 0;
uint8_t send_keymaps_row = 0;

uint8_t keymapsPayload[2 + MATRIX_COLS * 2];
pressed_keys_t pressedKeysData;

const uint16_t keymaps_layer_count = sizeof(keymaps) / (MATRIX_ROWS * MATRIX_COLS * sizeof(uint16_t));

#if USE_SEMAPHORE
binary_semaphore_t i2c_semaphore;
#endif


// If using I2C, then use the following line (not the line above)
// PinnacleTouchI2C trackpad(PINNACLE_SW_DR);
// an object to hold data reported by the Cirque trackpad
RelativeReport trackpad_data;

void communicate_with_esp32(void) {
#if USE_SEMAPHORE
  if (!chBSemWaitTimeout (&i2c_semaphore, 10))
    return;
#endif
  esp_command_t command_data = {0};
  i2c_status_t status = i2c_receive(I2C_ESP32_ADDRESS, (uint8_t*)&command_data, sizeof(command_data), 100);
  if (command_data.commandId != 0 || command_data.payload != 0)
    dprintf("Received command from ESP32: %X, %i\n", command_data.commandId, command_data.payload);
#if USE_SEMAPHORE
  chBSemSignal(&i2c_semaphore);
#endif
  if (status == I2C_STATUS_SUCCESS) {
    switch (command_data.commandId) {
      case ESP_CMD_REQUEST_KEYMAP:
        request_keymap = true;
        break;
      case ESP_CMD_CONNECTION_MODE:
        switch (command_data.payload) {
          case CONNECTION_MODE_USB:
            SetUSBEnabled(true);
            break;
          case CONNECTION_MODE_BT:
            SetUSBEnabled(false);
            break;
          default:
            break;
        }
        break;
      default:
        break;
    }
  }
}

bool send_keyboard_report_custom(report_keyboard_t *keyboard_report) {
  // dprintf("Sending keyboard report: %X, %X, %X, %X, %X, %X, %X\n", 
  //   keyboard_report->mods, keyboard_report->keys[0], keyboard_report->keys[1], keyboard_report->keys[2], keyboard_report->keys[3], keyboard_report->keys[4], keyboard_report->keys[5]);
#if USE_SEMAPHORE
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
#endif
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, (uint8_t*)keyboard_report, sizeof(*keyboard_report), 100);
#if USE_SEMAPHORE
  chBSemSignal(&i2c_semaphore);
#endif
  if (status == I2C_STATUS_SUCCESS) {
    return !usb_enabled;
    //TODO reenable when esp connection works or testing it
  }
  return false;
}

bool send_pressed_keys_data(void) {
  //DISABLED for now
  // return false;
#if USE_SEMAPHORE
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
#endif
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, (uint8_t*)&pressedKeysData, sizeof(pressedKeysData), 100);
#if USE_SEMAPHORE
  chBSemSignal(&i2c_semaphore);
#endif
  if (status == I2C_STATUS_SUCCESS) {
    return true;
  }
  return false;
}

void matrix_onchanged_custom(matrix_row_t new_matrix[]) {
  memcpy(&pressedKeysData.matrix, new_matrix, MATRIX_ROWS * sizeof(uint8_t));
  pressed_keys_changed = true;
}

void send_command_to_esp32(uint8_t commandId, uint16_t payload) {
  esp_command_t command_data = { .commandId = commandId, .payload = payload };
#if USE_SEMAPHORE
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return;
#endif
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, (uint8_t*)&command_data, sizeof(command_data), 100);
#if USE_SEMAPHORE
  chBSemSignal(&i2c_semaphore);
#endif
  if (status == I2C_STATUS_SUCCESS) {
    dprintf("Command sent to ESP32: %X, %X\n", commandId, payload);
  } else {
    dprintf("Failed to send command to ESP32: %X, %X\n", commandId, payload);
  }
}

bool send_keymaps(uint8_t layer, uint8_t row){
#if USE_SEMAPHORE
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
#endif
  keymapsPayload[0] = layer;
  keymapsPayload[1] = row;
  memcpy(&keymapsPayload[2], (uint8_t*)&keymaps[layer][row], MATRIX_COLS * 2);
  // uint8_t *bytes = (uint8_t*)keymaps;
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, keymapsPayload, sizeof(keymapsPayload), 100);
#if USE_SEMAPHORE
  chBSemSignal(&i2c_semaphore);
#endif
  if (status == I2C_STATUS_SUCCESS) {
    return true;
  }
  return false;
}

layer_state_t lastLayerState;
void housekeeping_task_user(void) {
  frameIndex++;
  communicate_with_esp32();
  // if (frameIndex > 10000000UL)
  //   frameIndex = 0;
  layer_state_t layers = layer_state | default_layer_state;

  if ((pressed_keys_changed || layers != lastLayerState) && (frameIndex % 10) == 0){
    pressedKeysData.layer = layers;
    if (send_pressed_keys_data()){
      lastLayerState = layers;
      pressed_keys_changed = false;
    }
  }
  if (sending_keymaps && (frameIndex % 10) == 0){
    if (send_keymaps(send_keymaps_layer, send_keymaps_row)){
      send_keymaps_row++;
      if (send_keymaps_row >= MATRIX_ROWS){
        send_keymaps_layer++;
        if (send_keymaps_layer >= keymaps_layer_count){
          sending_keymaps = false;
        }
        else
          send_keymaps_row = 0;
      }
    }
    request_keymap = false;
  }
  else if (request_keymap) {
    sending_keymaps = true;
    send_keymaps_layer = 0;
    send_keymaps_row = 0;
    request_keymap = false;
  }
}


