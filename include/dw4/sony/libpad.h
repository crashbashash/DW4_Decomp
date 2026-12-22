/* libpad.h - Sony libpad: the controller ports padman.irx serves, their state, modes and actuators. */
#ifndef DW4_SONY_LIBPAD_H
#define DW4_SONY_LIBPAD_H

#ifdef __cplusplus
extern "C" {
#endif

/* scePadGetState: no controller; one that takes no mode changes; ready. */
#define scePadStateDiscon 0
#define scePadStateFindCTP1 2
#define scePadStateStable 6
/* scePadGetReqState */
#define scePadReqStateComplete 0
#define scePadReqStateFaild 1
/* scePadInfoMode's term: the terminal id now, the one of the main mode, 0 when there is only one. */
#define InfoModeCurID 1
#define InfoModeCurExID 2
/* Terminal ids: the plain controller, and one with its sticks on. */
#define PAD_ID_DIGITAL 4
#define PAD_ID_ANALOG 7
/* scePadSetMainMode's lock: whether the controller's ANALOG button still switches. */
#define PAD_MODE_UNLOCK 2
#define PAD_MODE_LOCK 3

/* scePadRead's reply: status, terminal id, buttons (a set bit is released), right and left stick, pressures. */
struct scePadData {
    unsigned char status;
    unsigned char mode;
    short buttons;
    unsigned char rightX;
    unsigned char rightY;
    unsigned char leftX;
    unsigned char leftY;
    unsigned char pressure[12];
    unsigned char reserved[12];
};

int scePadInit(int mode);
int scePadRead(int port, int slot, unsigned char *reply);
int scePadPortOpen(int port, int slot, void *area);
int scePadPortClose(int port, int slot);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoComb(int port, int slot, int term, int offs);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif
