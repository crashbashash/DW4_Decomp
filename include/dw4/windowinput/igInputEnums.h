#ifndef DW4_WINDOWINPUT_IGINPUTENUMS_H
#define DW4_WINDOWINPUT_IGINPUTENUMS_H

#ifdef __cplusplus
namespace Gap {
namespace Display {

/* The kit's key codes (alchemy-kit_202309 igDisplay/igKey.h), which the event receivers' and the interface manager's
 * handlers take. igKey is no reflected class of this build: the holder carries only the enum. */
class igKey {
public:
    enum KEY_VALUES {
        UNKNOWN = 0, BACKSPACE = 8, TAB = 9, RETURN = 13, CAPS_LOCK = 20, ESCAPE = 27, SPACE = 32, APOSTROPHE = 39,
        TILDE = 96, COMMA = 44, MINUS, DECIMAL, SLASH, SEMICOLON = 59, EQUAL = 61, LEFT_BRACKET = 91,
        BACKSLASH = 92, RIGHT_BRACKET,
        KEYBOARD_0 = 48, KEYBOARD_1, KEYBOARD_2, KEYBOARD_3, KEYBOARD_4, KEYBOARD_5, KEYBOARD_6, KEYBOARD_7,
        KEYBOARD_8, KEYBOARD_9,
        A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
        LEFT_ARROW = 128, UP_ARROW, RIGHT_ARROW, DOWN_ARROW, INSERT = 132, DELETE_KEY = 133, HOME, END, PAGE_UP,
        PAGE_DOWN,
        KEYPAD_0 = 144, KEYPAD_1, KEYPAD_2, KEYPAD_3, KEYPAD_4, KEYPAD_5, KEYPAD_6, KEYPAD_7, KEYPAD_8, KEYPAD_9,
        KEYPAD_DECIMAL, KEYPAD_ENTER, KEYPAD_ADD, KEYPAD_SUBTRACT, KEYPAD_MULTIPLY, KEYPAD_DIVIDE,
        F1 = 172, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        NUM_LOCK = 184, PRINT_SCREEN, SCROLL_LOCK, BREAK,
        LEFT_ALT = 200, RIGHT_ALT = 201, LEFT_SHIFT = 202, RIGHT_SHIFT = 203, LEFT_CTRL = 204, RIGHT_CTRL = 205,
        LEFT_WINDOWSKEY = 206, RIGHT_WINDOWSKEY = 207, CONTEXTMENU_WINDOWSKEY = 208
    };
};
}
}
#endif

#endif
