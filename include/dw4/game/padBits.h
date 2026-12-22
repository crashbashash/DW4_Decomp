#ifndef DW4_GAME_PADBITS_H
#define DW4_GAME_PADBITS_H

/* The buttons in bePadData's _button, _trigger and _repeat, as libpad reports them. */
enum PadButton {
    PAD_START = 0x0008,
    PAD_UP = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_DOWN = 0x0040,
    PAD_LEFT = 0x0080,
    PAD_DIRECTIONS = PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT,
    PAD_L2 = 0x0100,
    PAD_R2 = 0x0200,
    PAD_L1 = 0x0400,
    PAD_R1 = 0x0800,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000
};

/* The directions in its stick words (_lStk, _lTrg, _lRpt and the same of the right stick). */
enum StickDirection { STICK_UP = 0x1, STICK_RIGHT = 0x2, STICK_DOWN = 0x4, STICK_LEFT = 0x8 };

#endif
