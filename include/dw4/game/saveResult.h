#ifndef DW4_GAME_SAVERESULT_H
#define DW4_GAME_SAVERESULT_H

/* How a save request went: _result of beSaveApi, beSvDeliver and beNDMWMcUtilCtrl. The names are the original's, from the
 * GameCube program. */
enum API_RESULT {
    APIRES_NOMOVE = 0,
    APIRES_BUSY = 1,
    APIRES_OK = 2,
    APIRES_NG = 3,          /* unusable */
    APIRES_NO_DATA = 4,     /* there is no save */
    APIRES_NOT_USE = 5,     /* damaged */
    APIRES_NOT_RDY = 6,
    APIRES_NEED_FORMAT = 7,
    APIRES_BREAK_SDT = 8,   /* neither copy of the save has its checksum */
    APIRES_ENP_MEM = 9,     /* no space */
    APIRES_ENP_FILE = 10,   /* too many files */
    APIRES_ANOTHER = 11,    /* nothing gives it */
    APIRES_CONNECT_NOT = 12 /* no PS2 card, and every failure without a result of its own */
};

#endif
