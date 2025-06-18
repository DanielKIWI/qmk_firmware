#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#define MOON_LED_LEVEL LED_LEVEL
#define ML_SAFE_RANGE SAFE_RANGE
#include "CirquePinnacle.h"
// #include "customI2C.h"
#include "i2c_master.h"
#include <math.h>

enum custom_keycodes {
  RGB_SLD = ML_SAFE_RANGE,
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

#define DUAL_FUNC_0 LT(7, KC_B)
#define DUAL_FUNC_1 LT(5, KC_F15)

#define LAYER_SHFT 1
#define LAYER_CTRL 2
#define LAYER_WNDW 3
#define LAYER_ALT 4

bool scroll_wheel_mode = false; // Enable/Disable Scroll Wheel

// const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
uint16_t keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_moonlander(
    KC_ESCAPE,      KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           KC_6,                                           KC_BSPC,        KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           DE_SS,          
    KC_TAB,         KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           LT(11, KC_Y),                                   MO(11),         DE_Z,           KC_U,           KC_I,           KC_O,           KC_P,           KC_BSPC,        
    KC_BSPC,        KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           KC_DELETE,                                                                      KC_CALCULATOR,  KC_H,           KC_J,           KC_K,           KC_L,           DE_HASH,        DE_PLUS,        
    LM(5,MOD_LSFT), DE_Y,           KC_X,           KC_C,           KC_V,           KC_B,                                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         DE_MINS,        LM(5,MOD_RSFT), 
    DUAL_FUNC_0,    DUAL_FUNC_1,    LM(6,MOD_LALT), KC_LEFT,        KC_RIGHT,       KC_ENTER,                                                                                                       MT(MOD_LCTL, KC_ESCAPE),KC_UP,          KC_DOWN,        DE_LCBR,        DE_RCBR,        KC_ENTER,       
    KC_SPACE,       KC_LEFT_CTRL,   KC_LEFT_GUI,                    KC_LEFT_ALT,    KC_TAB,         KC_ENTER
  ),
  [1] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_SHIFT,  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_SHIFT,  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_CTRL,   KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [2] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_Q,           KC_W,           KC_E,           KC_R,           KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_LEFT_SHIFT,  KC_A,           KC_S,           KC_D,           KC_F,           KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_LEFT_CTRL,   KC_LEFT_ALT,    KC_X,           KC_C,           KC_V,                                                           KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_ALT,    KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_SHIFT,                  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [3] = LAYOUT_moonlander(
    KC_ESCAPE,      ST_MACRO_0,     ST_MACRO_1,     KC_F3,          KC_F4,          KC_F5,          KC_TRANSPARENT,                                 KC_LEFT,        KC_RIGHT,       KC_NUM,         DE_LPRN,        DE_RPRN,        KC_KP_SLASH,    KC_DELETE,      
    KC_TRANSPARENT, KC_HOME,        KC_UP,          KC_END,         LCTL(KC_H),     LCTL(LSFT(KC_H)),TO(0),                                          KC_TRANSPARENT, KC_UP,          KC_KP_7,        KC_KP_8,        KC_KP_9,        KC_KP_MINUS,    KC_BSPC,        
    KC_TRANSPARENT, KC_LEFT,        KC_DOWN,        KC_RIGHT,       LCTL(KC_F),     LCTL(LSFT(KC_F)),KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_DOWN,        KC_KP_4,        KC_KP_5,        KC_KP_6,        KC_KP_PLUS,     KC_KP_MINUS,    
    KC_LEFT_SHIFT,  LSFT(KC_F12),   KC_F12,         LCTL(KC_C),     LCTL(KC_V),     LCTL(KC_X),                                                     KC_COMMA,       KC_KP_1,        KC_KP_2,        KC_KP_3,        KC_KP_ASTERISK, KC_KP_SLASH,    
    KC_LEFT_CTRL,   ST_MACRO_2,     KC_LEFT_ALT,    LSFT(KC_F3),    KC_F3,          RGB_MODE_FORWARD,                                                                                                RGB_TOG,        DE_LESS,        KC_KP_0,        DE_MORE,        DE_EQL,         KC_TRANSPARENT, 
    RGB_VAD,        RGB_VAI,        TOGGLE_LAYER_COLOR,                RGB_SLD,        RGB_HUD,        RGB_HUI
  ),
  [4] = LAYOUT_moonlander(
    LALT(LCTL(KC_DELETE)),LCTL(KC_1),     LCTL(KC_2),     LCTL(KC_3),     LCTL(KC_4),     LCTL(KC_5),     LCTL(KC_6),                                     KC_TRANSPARENT, LCTL(KC_6),     LCTL(KC_7),     LCTL(KC_8),     LCTL(KC_9),     LCTL(KC_0),     DE_SLSH,        
    KC_TRANSPARENT, LCTL(KC_Q),     LCTL(KC_W),     LCTL(KC_E),     LCTL(KC_R),     LCTL(KC_T),     KC_TRANSPARENT,                                 KC_TRANSPARENT, LCTL(DE_Z),     LCTL(KC_U),     LCTL(KC_I),     LCTL(KC_O),     LCTL(KC_P),     KC_DELETE,      
    KC_DELETE,      LCTL(KC_A),     LCTL(KC_S),     LCTL(KC_D),     LCTL(KC_F),     LCTL(KC_G),     KC_TRANSPARENT,                                                                 KC_TRANSPARENT, LCTL(KC_H),     LCTL(KC_J),     LCTL(KC_K),     LCTL(KC_L),     DE_AMPR,        DE_PIPE,        
    LCTL(KC_LEFT_SHIFT),LCTL(DE_Y),     LCTL(KC_X),     LCTL(KC_C),     LCTL(KC_V),     LCTL(KC_B),                                     LCTL(KC_N),     LCTL(KC_M),     KC_TRANSPARENT, LCTL(KC_DOT),   ST_MACRO_3,     LCTL(KC_LEFT_SHIFT),
    KC_TRANSPARENT, MO(9),          LCTL(KC_LEFT_ALT),LCTL(KC_LEFT),  LCTL(KC_RIGHT), KC_F12,                                                                                                         KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_LESS,        DE_MORE,        LCTL(KC_ENTER), 
    LCTL(KC_SPACE), KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, LCTL(KC_ENTER)
  ),
  [5] = LAYOUT_moonlander(
    LSFT(DE_CIRC),  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_QST,         
    LSFT(KC_TAB),   LSFT(KC_Q),     LSFT(KC_W),     LSFT(KC_E),     LSFT(KC_R),     LSFT(KC_T),     KC_TRANSPARENT,                                 KC_TRANSPARENT, LSFT(DE_Z),     LSFT(KC_U),     LSFT(KC_I),     LSFT(KC_O),     LSFT(KC_P),     KC_DELETE,      
    KC_DELETE,      LSFT(KC_A),     LSFT(KC_S),     LSFT(KC_D),     LSFT(KC_F),     LSFT(KC_G),     ST_MACRO_4,                                                                     KC_TRANSPARENT, LSFT(KC_H),     LSFT(KC_J),     LSFT(KC_K),     LSFT(KC_L),     KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, LSFT(DE_Y),     LSFT(KC_X),     LSFT(KC_C),     LSFT(KC_V),     LSFT(KC_B),                                     LSFT(KC_N),     LSFT(KC_M),     LSFT(KC_COMMA), LSFT(KC_DOT),   LSFT(DE_MINS),  KC_TRANSPARENT, 
    LSFT(KC_LEFT_CTRL),KC_LEFT_GUI,    LSFT(KC_LEFT_ALT),KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, LSFT(KC_8),     LSFT(KC_9),     KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [6] = LAYOUT_moonlander(
    LALT(KC_F4),    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DE_BSLS,        
    LALT(KC_TAB),   LALT(KC_Q),     LALT(KC_W),     LALT(KC_E),     LALT(KC_R),     LALT(KC_T),     KC_TRANSPARENT,                                 KC_TRANSPARENT, LALT(DE_Z),     LALT(KC_U),     LALT(KC_I),     LALT(KC_O),     LALT(KC_P),     KC_TRANSPARENT, 
    LALT(LSFT(KC_TAB)),LALT(KC_A),     LALT(KC_S),     LALT(KC_D),     LALT(KC_F),     LALT(KC_G),     KC_TRANSPARENT,                                                                 KC_TRANSPARENT, LALT(KC_H),     LALT(KC_J),     LALT(KC_K),     LALT(KC_L),     KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_SHIFT,  LALT(DE_Y),     LALT(KC_X),     LALT(KC_C),     LALT(KC_V),     LALT(KC_B),                                     LALT(KC_M),     KC_M,           KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_CTRL,   KC_LEFT_GUI,    KC_TRANSPARENT, LALT(KC_UP),    LALT(KC_DOWN),  KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, LALT(LCTL(KC_8)),LALT(LCTL(KC_9)),KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [7] = LAYOUT_moonlander(
    DE_CIRC,        KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F6,                                          KC_TRANSPARENT, KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         
    LGUI(KC_TAB),   DE_AT,          LGUI(KC_W),     DE_EURO,        LGUI(KC_R),     LGUI(KC_T),     KC_TRANSPARENT,                                 KC_TRANSPARENT, LGUI(DE_Z),     DE_UE,          LGUI(KC_I),     DE_OE,          LGUI(KC_P),     KC_TRANSPARENT, 
    KC_DELETE,      DE_AE,          DE_SS,          LGUI(KC_D),     LGUI(KC_F),     LGUI(KC_G),     KC_TRANSPARENT,                                                                 KC_TRANSPARENT, LGUI(KC_H),     LGUI(KC_J),     LGUI(KC_J),     LGUI(KC_L),     ST_MACRO_5,     LALT(LCTL(DE_PLUS)),
    LGUI(KC_LEFT_SHIFT),LCTL(DE_Y),     LCTL(DE_Z),     KC_F12,         LGUI(KC_V),     LGUI(KC_B),                                     LGUI(KC_N),     LGUI(KC_M),     ST_MACRO_6,     ST_MACRO_7,     ST_MACRO_8,     KC_TRANSPARENT, 
    LGUI(KC_LEFT_CTRL),KC_TRANSPARENT, LGUI(KC_LEFT_ALT),KC_HOME,        KC_END,         KC_ENTER,                                                                                                       LALT(KC_PSCR),  KC_AUDIO_VOL_UP,KC_AUDIO_VOL_DOWN,DE_SLSH,        DE_BSLS,        KC_TRANSPARENT, 
    LGUI(KC_SPACE), KC_TRANSPARENT, KC_TRANSPARENT,                 KC_MEDIA_PLAY_PAUSE,KC_MEDIA_PREV_TRACK,KC_MEDIA_NEXT_TRACK
  ),
  [8] = LAYOUT_moonlander(
    AU_TOGG,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, QK_BOOT,        
    MU_TOGG,        KC_TRANSPARENT, KC_MS_UP,       KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    MU_NEXT,        KC_MS_LEFT,     KC_MS_DOWN,     KC_MS_RIGHT,    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PLAY_PAUSE,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PREV_TRACK,KC_MEDIA_NEXT_TRACK,KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN1,     KC_MS_BTN2,     KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_AUDIO_VOL_UP,KC_AUDIO_VOL_DOWN,KC_AUDIO_MUTE,  KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_WWW_BACK
  ),
  [9] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, ST_MACRO_9,     KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, LSFT(KC_F12),   KC_F12,         ST_MACRO_10,    ST_MACRO_11,    KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, LSFT(KC_F3),    KC_F3,          KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [10] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F6,                                          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_UP,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_LEFT,        KC_DOWN,        KC_RIGHT,       KC_TRANSPARENT, KC_TRANSPARENT, TO(0),                                                                          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_SHIFT,  KC_KP_MINUS,    KC_TRANSPARENT, KC_KP_PLUS,     KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_LEFT_CTRL,   KC_LEFT_GUI,    KC_LEFT_ALT,    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [11] = LAYOUT_moonlander(
    KC_TRANSPARENT, TO(0),          TO(1),          TO(2),          TO(3),          TO(10),         KC_TRANSPARENT,                                 KC_TRANSPARENT, TO(0),          TO(1),          TO(2),          TO(3),          TO(10),         KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
};

extern rgb_config_t rgb_matrix_config;

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}


const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [0] = { {139,255,116}, {139,255,116}, {139,255,116}, {41,255,255}, {0,245,245}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {131,255,255}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {74,255,255}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {188,255,255}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {41,255,255}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {188,255,255}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116}, {139,255,116} },

    [1] = { {16,255,255}, {16,255,255}, {122,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {43,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {43,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {43,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {43,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {43,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255}, {16,255,255} },

    [2] = { {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {21,255,255}, {168,218,204}, {168,218,204}, {168,218,204}, {21,255,255}, {21,255,255}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {21,255,255}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204}, {168,218,204} },

    [3] = { {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {41,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {41,255,255}, {41,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {41,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {139,255,116}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {131,255,255}, {131,255,255}, {188,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {131,255,255}, {131,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {188,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {131,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {131,255,255}, {41,255,255}, {139,255,116}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255} },

    [4] = { {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {215,255,255}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245}, {0,245,245} },

    [5] = { {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255}, {41,255,255} },

    [6] = { {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {74,255,255} },

    [7] = { {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {74,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {74,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {131,255,255}, {74,255,255}, {74,255,255}, {74,255,255}, {131,255,255} },

    [9] = { {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255}, {215,255,255} },

    [10] = { {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175}, {103,255,175} },

    [11] = { {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {139,255,116}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {36,227,201}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {92,252,196}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {188,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {103,255,175}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {103,255,175}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {188,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {92,255,199}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {36,227,196}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {209,248,165}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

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
  switch (biton32(layer_state)) {
    case 0:
      set_layer_color(0);
      break;
    case 1:
      set_layer_color(1);
      break;
    case 2:
      set_layer_color(2);
      break;
    case 3:
      set_layer_color(3);
      break;
    case 4:
      set_layer_color(4);
      break;
    case 5:
      set_layer_color(5);
      break;
    case 6:
      set_layer_color(6);
      break;
    case 7:
      set_layer_color(7);
      break;
    case 9:
      set_layer_color(9);
      break;
    case 10:
      set_layer_color(10);
      break;
    case 11:
      set_layer_color(11);
      break;
   default:
    if (rgb_matrix_get_flags() == LED_FLAG_NONE)
      rgb_matrix_set_color_all(0, 0, 0);
    break;
  }
  return true;
}


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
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



    case KC_CALCULATOR:
      scroll_wheel_mode = record->event.pressed;
      return false;
  }
  return true;
}



//Custom Code

#define I2C_ESP32_ADDRESS 0x55 << 1

#define FLAG_REQUEST_KEYMAP 0b01
#define FLAG_ENABLE_USB 0b10
#define FLAG_DISABLE_USB 0b100

bool disableUSB = 0;
int16_t flags;
unsigned long frameIndex = 0;

typedef struct __attribute__((packed)) {
   int16_t dx;
   int16_t dy;
   int16_t flags;
} mouse_data_t;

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

binary_semaphore_t i2c_semaphore;


// If using I2C, then use the following line (not the line above)
// PinnacleTouchI2C trackpad(PINNACLE_SW_DR);
// an object to hold data reported by the Cirque trackpad
RelativeReport data;

// void communicate_with_esp32(void) {
//   mouse_data_t mouse_data = {0};
//   if (!chBSemWaitTimeout (&i2c_semaphore, 10))
//     return;
//   i2c_status_t status = i2c_receive(I2C_ESP32_ADDRESS, (uint8_t*)&mouse_data, sizeof(*&mouse_data), 100);
//   chBSemSignal(&i2c_semaphore);
//   if (status == I2C_STATUS_SUCCESS) {
//     // mouse_report.x = -mouse_data.dx;
//     // mouse_report.y = mouse_data.dy;
//     flags = mouse_data.flags;
//   }
// }

void pointing_device_driver_init(void) {
   i2c_init();
   chBSemObjectInit(&i2c_semaphore, false);
   
   is_trackpad_initialized();
}

float xmod;
float ymod;

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
  if (!is_trackpad_initialized()){
    return mouse_report;  // return empty report if trackpad is not initialized
  }
  if (trackpad_available()) {  // is there new data?
    // dprintln("Trackpad new data.");
    trackpad_read(&data, true);  // get new data
    mouse_report.buttons = data.buttons << scroll_wheel_mode;
    if (data.x || data.y || data.scroll) {
      data.x = -data.x;  // invert the x-axis
      data.y = -data.y;  // invert the y-axis
      // invert the x-axis, use the others as is
      double angle = 45.0f * M_PI / 180.0f;
      double factor = scroll_wheel_mode ? 0.1f : 1.5f;
      float xx = factor * (data.x * cos(angle) - data.y * sin(angle)) + xmod;
      float yy = -factor *(data.x * sin(angle) + data.y * cos(angle)) + ymod;
      int x = round(xx);
      int y = round(yy);
      xmod = xx - x;  // store the remainder for next time
      ymod = yy - y;  // store the remainder for next time
      if (x > 127) x = 127;  // limit to max value
      if (x < -127) x = -127;  // limit to min value
      if (y > 127) y = 127;  // limit to max value
      if (y < -127) y = -127;  // limit to min value
      if (scroll_wheel_mode){
        mouse_report.v = y;
        mouse_report.h = x;
      }
      else {
        mouse_report.x = x;
        mouse_report.y = y;
      }
      // Serial.println("DeltaX: " + String(x) + ", DeltaY: " + String(y) + ", Scroll: " + String(data.scroll));
    }
  }  // end if trackpad_available()
  else {
    // dprintln("Trackpad NO NEW DATA!");
  }
  // // communicate_with_esp32();

  return mouse_report;
}

bool send_keyboard_report_custom(report_keyboard_t *keyboard_report) {
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, (uint8_t*)keyboard_report, sizeof(*keyboard_report), 100);
  chBSemSignal(&i2c_semaphore);
  if (status == I2C_STATUS_SUCCESS) {
    return disableUSB;
  }
  return false;
}

bool sendPressedKeysData(void) {
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, (uint8_t*)&pressedKeysData, sizeof(pressedKeysData), 100);
  chBSemSignal(&i2c_semaphore);
  if (status == I2C_STATUS_SUCCESS) {
    return true;
  }
  return false;
}

void matrix_onchanged_custom(matrix_row_t new_matrix[]) {
  memcpy(&pressedKeysData.matrix, new_matrix, MATRIX_ROWS * sizeof(uint8_t));
  pressed_keys_changed = true;
}

bool send_keymaps(uint8_t layer, uint8_t row){
  if (!chBSemWaitTimeout (&i2c_semaphore, 100))
    return false;
  keymapsPayload[0] = layer;
  keymapsPayload[1] = row;
  memcpy(&keymapsPayload[2], (uint8_t*)&keymaps[layer][row], MATRIX_COLS * 2);
  // uint8_t *bytes = (uint8_t*)keymaps;
  i2c_status_t status = i2c_transmit(I2C_ESP32_ADDRESS, keymapsPayload, sizeof(keymapsPayload), 100);
  chBSemSignal(&i2c_semaphore);
  if (status == I2C_STATUS_SUCCESS) {
    return true;
  }
  return false;
}

layer_state_t lastLayerState;
void housekeeping_task_user(void) {
  frameIndex++;
  // if (frameIndex > 10000000UL)
  //   frameIndex = 0;
  layer_state_t layers = layer_state | default_layer_state;
  if ((pressed_keys_changed || layers != lastLayerState) && (frameIndex % 10) == 0){
    pressedKeysData.layer = layers;
    if (sendPressedKeysData()){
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
  }
  else if ((flags & FLAG_REQUEST_KEYMAP) != 0) {
    sending_keymaps = true;
    send_keymaps_layer = 0;
    send_keymaps_row = 0;
  }

  if ((flags & FLAG_DISABLE_USB) != 0) {
    disableUSB = 1;
  }
  if ((flags & FLAG_ENABLE_USB) != 0) {
    disableUSB = 0;
  }
  flags = 0;
}


