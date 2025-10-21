#pragma once

// uint16_t
//  0   0   0   0   0   0   0   0   0   0   0   0   0   0   0   0
//                                  | Key:  KC_A - KC_RIGHT_GUI |
//                                  |       0x04 - 0xE7         |
typedef enum {
    TD_NONE,
    TD_UNKNOWN,
    TD_SINGLE_TAP,
    TD_SINGLE_HOLD,
    TD_DOUBLE_TAP,
    TD_DOUBLE_HOLD,
    TD_DOUBLE_SINGLE_TAP,
    TD_TRIPLE_TAP,
    TD_TRIPLE_HOLD
} td_state_t;

typedef struct {
    bool is_press_action;
    td_state_t state;
} td_tap_t;

td_state_t cur_dance(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (!state->pressed) return TD_SINGLE_TAP;
        // if (state->interrupted || !state->pressed) return TD_SINGLE_TAP;
        // Key has not been interrupted, but the key is still held. Means you want to send a 'HOLD'.
        else return TD_SINGLE_HOLD;
    } else if (state->count == 2) {
        // TD_DOUBLE_SINGLE_TAP is to distinguish between typing "pepper", and actually wanting a double tap
        // action when hitting 'pp'. Suggested use case for this return value is when you want to send two
        // keystrokes of the key, and not the 'double tap' action/macro.
        if (state->interrupted) return TD_DOUBLE_SINGLE_TAP;
        else if (state->pressed) return TD_DOUBLE_HOLD;
        else return TD_DOUBLE_TAP;
    }

    // Assumes no one is trying to type the same letter three times (at least not quickly).
    // If your tap dance key is 'KC_W', and you want to type "www." quickly - then you will need to add
    // an exception here to return a 'TD_TRIPLE_SINGLE_TAP', and define that enum just like 'TD_DOUBLE_SINGLE_TAP'
    if (state->count == 3) {
        if (state->interrupted || !state->pressed) return TD_TRIPLE_TAP;
        else return TD_TRIPLE_HOLD;
    } else return TD_UNKNOWN;
}

#define TD_F(name, str, dstr, shr, dtr, dhr, stu, shu, dtu, dhu) \
static td_tap_t name##tap_state = {\
    .is_press_action = true,\
    .state = TD_NONE\
};\
void name##_finished(tap_dance_state_t *state, void *user_data) {\
    name##tap_state.state = cur_dance(state);\
    dprintf("Tap Dance %s: %d\n", #name, name##tap_state.state);\
    switch (name##tap_state.state) {\
        case TD_SINGLE_TAP: str; break;\
        case TD_SINGLE_HOLD: shr; break;\
        case TD_DOUBLE_TAP: dtr; break;\
        case TD_DOUBLE_HOLD: dhr; break;\
        case TD_DOUBLE_SINGLE_TAP: dstr; break;\
        default: break;\
    }\
}\
void name##_reset(tap_dance_state_t *state, void *user_data) {\
    switch (name##tap_state.state) {\
        case TD_SINGLE_TAP: stu; break;\
        case TD_SINGLE_HOLD: shu; break;\
        case TD_DOUBLE_TAP: dtu; break;\
        case TD_DOUBLE_HOLD: dhu; break;\
        case TD_DOUBLE_SINGLE_TAP: stu; break;\
        default: break;\
    }\
    name##tap_state.state = TD_NONE;\
}


#define TD_F_K(name, st, shr, shu, dtr, dtu, dhr, dhu) TD_F(name, register_code(st), tap_code(st); register_code(st), shr, dtr, dhr, unregister_code(st), shu, dtu, dhu)
#define TD_F_KKKK(name, st, sh, dt, dh) TD_F(name, register_code(st), tap_code(st); register_code(st), register_code(sh), register_code(dt), register_code(dh), unregister_code(st), unregister_code(sh), unregister_code(dt), unregister_code(dh))
#define TD_F_KK(name, st, dt) TD_F(name, register_code(st), tap_code(st); register_code(st), register_code(st) , register_code(dt), register_code(dt), unregister_code(st), unregister_code(st), unregister_code(dt), unregister_code(dt))
#define TD_F_KLLL(name, st, lsh, ldt, ldh) TD_F(name, register_code(st), tap_code(st); register_code(st), layer_on(sh), layer_on(dt), layer_on(dh), unregister_code(st), layer_off(sh), layer_off(dt), layer_off(dh))
// hold and release always ends with layer off. might change layer_on and layer_off to layer_invert?
#define TD_F_LLLL(name, lst, lsh, ldt, ldh) TD_F(name, layer_invert(lst), layer_invert(lst), layer_on(lsh), layer_invert(ldt), layer_on(ldh), , layer_off(lsh), , layer_off(ldh))
