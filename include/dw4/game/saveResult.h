#ifndef DW4_GAME_SAVERESULT_H
#define DW4_GAME_SAVERESULT_H

/* How a save request went: _result of beSaveApi, beSvDeliver and beNDMWMcUtilCtrl. */
enum McResult {
    MC_RESULT_RUNNING = 1,
    MC_RESULT_OK = 2,
    MC_RESULT_UNUSABLE = 3,
    MC_RESULT_NOT_FOUND = 4,
    MC_RESULT_DAMAGED = 5,
    MC_RESULT_NOT_READY = 6,
    MC_RESULT_UNFORMATTED = 7,
    MC_RESULT_BROKEN = 8, /* neither copy of the save has its checksum */
    MC_RESULT_NO_SPACE = 9,
    MC_RESULT_TOO_MANY_FILES = 10,
    MC_RESULT_UNUSED = 11, /* nothing gives it */
    MC_RESULT_NO_CARD = 12 /* no PS2 card, and every failure without a result of its own */
};

#endif
