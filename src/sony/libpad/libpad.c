/* libpad.c - the controller calls (libpad.a): RPCs to padman.irx on the IOP, and reading the pad state it writes to EE
 * memory every frame. The game's controller code uses it. */
#include "dw4/sony/sif.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libpad.h"
#include <string.h>

/* One frame of the pad state padman.irx DMAs to the EE; the caller's 64-byte aligned area holds two,
   and the one with the higher frame count is the current one. */
typedef struct PadDmaData {
    unsigned char data[32];
    unsigned int actDirData[2];
    unsigned int actAlignData[2];
    unsigned char combData[4][4];
    unsigned char actData[4][4];
    unsigned short modeTable[4];
    int frame;
    int findPadRetries;
    int length;
    unsigned char modeConfig;
    unsigned char modeCurId;
    unsigned char model;
    unsigned char buttonDataReady;
    unsigned char nrOfModes;
    unsigned char modeCurOffs;
    unsigned char nrOfCombs;
    unsigned char nrOfActuators;
    unsigned char reserved[4];
    unsigned char state;
    unsigned char reqState;
    unsigned char currentTask;
    unsigned char reserved2[6];
    unsigned char buttonMask[4];
    unsigned char reserved3[3];
} PadDmaData;

/* A command the EE DMAs straight into padman.irx's pair of command buffers; the count tells a new one
   apart and its low bit picks the buffer. */
typedef struct PadIopCommand {
    int count;
    int command;
    int size;
    unsigned char data[20];
} PadIopCommand;

typedef struct PadPortState {
    PadDmaData *padData;
    PadIopCommand *command;
    PadIopCommand *iopCommand;
    int dmaId;
    int open;
    int reserved[2];
} PadPortState;

/* padman.irx's RPC servers */
#define PAD_SERVER 0x80000100
#define PAD_EXT_SERVER 0x80000101

/* the servers' one function, and the commands PAD_SERVER takes in its first word */
#define PAD_CALL 1
#define PAD_RPC_OPEN 1
#define PAD_RPC_SET_MAIN_MODE 6
#define PAD_RPC_SET_ACT_ALIGN 8
#define PAD_RPC_SET_BUTTON_INFO 10
#define PAD_RPC_SET_VREF_PARAM 11
#define PAD_RPC_GET_PORT_MAX 12
#define PAD_RPC_GET_SLOT_MAX 13
#define PAD_RPC_CLOSE 14
#define PAD_RPC_END 15
#define PAD_RPC_INIT 16
#define PAD_RPC_GET_MOD_VERSION 18
#define PAD_RPC_SET_WARNING_LEVEL 20

/* commands sent with _send_to_iop */
#define PAD_IOP_SET_ACT_DIRECT 1

#define PAD_STATE_EXECCMD 5
#define PAD_STATE_STABLE 6
#define PAD_STATE_CLOSED 99
#define PAD_RSTAT_FAILED 1
#define PAD_RSTAT_BUSY 2
#define PAD_TASK_STABLE 1

#define PAD_MODECURID 1
#define PAD_MODECUREXID 2
#define PAD_MODECUROFFS 3
#define PAD_MODETABLE 4

/* the console's controller ports, and a multitap's sockets */
#define PAD_PORTS 2
#define PAD_SLOTS 4

/* bytes of actuator data */
#define PAD_ACT_BYTES 6

/* PadDmaData.modeConfig: what the controller can do; a DUALSHOCK takes configuration commands */
#define PAD_CONFIG_NONE 1
#define PAD_CONFIG 2
/* PadDmaData.model: a DUALSHOCK 2, with pressure-sensitive buttons */
#define PAD_MODEL_PRESSURE 2
/* PadDmaData.modeCurId while the controller is being configured */
#define PAD_ID_CONFIGURING 0xf3

#define LIBPAD_VERSION_MAJOR 4
#define LIBPAD_VERSION_MINOR 0

int scePadGetModVersion(void);
int padPortInit(int mode);
int scePadSetReqState(int port, int slot, int state);
int scePadSetButtonInfo(int port, int slot, int info);
int scePadGetButtonMask(int port, int slot);

static sceSifClientData padsif[2];
static PadPortState PadInfo[PAD_PORTS][PAD_SLOTS];
static PadIopCommand dma_iop_data[PAD_PORTS][PAD_SLOTS] __attribute__((aligned(64)));
static int buffer[32] __attribute__((aligned(64)));

/* the word of `buffer` in which most answers come back, and the one with the address of a port's command buffers */
#define PAD_ANSWER 3
#define PAD_ANSWER_COMMANDS 5
/* what padman.irx writes by DMA has to begin on a cache line */
#define PAD_AREA_ALIGN 64

char libpadVersion[16] = "PsIIlibpad  2800";
static int isInit = 0;
static int isWarning = 1;

/* Sends the command in `args`, whose answer comes back in the same buffer. */
static __inline__ int padCall(int *args)
{
    return sceSifCallRpc(&padsif[0], PAD_CALL, 0, args, sizeof(buffer), args, sizeof(buffer), 0, 0);
}

/* Sends the port's command by DMA alone, without waiting for an answer. */
int _send_to_iop(int port, int slot)
{
    sceSifDmaData dma[16];
    PadIopCommand *command;
    PadIopCommand *dst;
    unsigned int id;
    int count;

    command = PadInfo[port][slot].command;
    if (PadInfo[port][slot].dmaId != 0) {
        if (sceSifDmaStat(PadInfo[port][slot].dmaId) >= 0) {
            if (isWarning) scePrintf("libpad: sceSifSetDma faild\n");
            return 0;
        }
    }
    count = command->count + 1;
    dst = PadInfo[port][slot].iopCommand + (count & 1);
    command->count = count;
    SyncDCache(command, (char *)&command[1] - 1);
    dma[0].addr = (unsigned int)dst;
    dma[0].data = (unsigned int)command;
    dma[0].size = sizeof(PadIopCommand);
    dma[0].mode = 0;
    id = sceSifSetDma(dma, 1);
    if (id == 0) {
        if (isWarning) scePrintf("libpad: sceSifSetDma faild\n");
        return 0;
    }
    PadInfo[port][slot].dmaId = id;
    return 1;
}

/* Binds one of padman's servers, trying until it is there. */
#define BIND_SERVER(client, server) \
    while (1) { \
        sceSifBindRpc(&(client), server, 0); \
        if ((client).serve != 0) break; \
        spins = 0x10000; \
        while (spins--); \
    }

int scePadInit(int mode)
{
    int spins;
    int version;

    if (sizeof(PadDmaData) != 128) scePrintf("libpad: tPadDma Structure Invalid\n");
    isInit = 1;
    BIND_SERVER(padsif[0], PAD_SERVER)
    BIND_SERVER(padsif[1], PAD_EXT_SERVER)
    version = scePadGetModVersion();
    if (version >> 8 != LIBPAD_VERSION_MAJOR) {
        if (isWarning) {
            scePrintf("libpad: Module version mismatch ");
            scePrintf("[libpad.a = %d.%d, padman.irx = %d.%d]\n", LIBPAD_VERSION_MAJOR, LIBPAD_VERSION_MINOR,
                      version >> 8, version & 0xff);
        }
        return 0;
    }
    return padPortInit(mode);
}

/* Marks every slot of both ports as closed and sends padman.irx the command to begin (PAD_RPC_INIT). Returns its answer, or 0
 * if the call fails. `mode` is not looked at. */
int padPortInit(int mode)
{
    int i;

    for (i = 0; i < PAD_SLOTS; i++) {
        PadInfo[0][i].open = 0;
        PadInfo[0][i].reserved[1] = 0;
        PadInfo[0][i].reserved[0] = 0;
        PadInfo[1][i].open = 0;
        PadInfo[1][i].reserved[1] = 0;
        PadInfo[1][i].reserved[0] = 0;
    }
    buffer[0] = PAD_RPC_INIT;
    buffer[4] = 0;
    if (padCall(buffer) < 0) return 0;
    return buffer[PAD_ANSWER];
}

/* Ends the pad module's service. 1 when it has. */
int scePadEnd(void)
{
    int result;

    buffer[0] = PAD_RPC_END;
    if (padCall(buffer) < 0) return 0;
    result = buffer[PAD_ANSWER];
    if (result == 1) isInit = 0;
    return result;
}

/* Opens a slot of a port. `area` is the caller's 64-byte aligned pair of pad frames, which padman.irx fills from
 * then on; its answer carries the address of its own pair of command buffers. Returns 0 if the area is not aligned,
 * the slot is open already or the call fails, otherwise padman.irx's answer. */
int scePadPortOpen(int port, int slot, void *area)
{
    PadDmaData *pad;
    int i;

    if ((unsigned int)area & (PAD_AREA_ALIGN - 1)) {
        if (isWarning) scePrintf("libpad: buffer addr is not 64 byte align. %08x\n", area);
        return 0;
    }
    if (PadInfo[port][slot].open == 1) {
        if (isWarning) scePrintf("libpad: pad port is already open [%d][%d]\n", port, slot);
        return 0;
    }
    /* until the first frame comes: still busy, and every data bit set, which for the buttons means not pressed */
    pad = area;
    for (i = 0; i < 2; i++, pad++) {
        pad->frame = 0;
        pad->state = PAD_STATE_EXECCMD;
        pad->reqState = PAD_RSTAT_BUSY;
        pad->buttonDataReady = 0;
        memset(pad->data, 0xff, sizeof(pad->data));
        pad->length = 0;
    }
    buffer[0] = PAD_RPC_OPEN;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = (int)area;
    if (padCall(buffer) < 0) return 0;
    PadInfo[port][slot].open = 1;
    PadInfo[port][slot].padData = area;
    PadInfo[port][slot].iopCommand = *(PadIopCommand **)&buffer[PAD_ANSWER_COMMANDS];
    PadInfo[port][slot].command = &dma_iop_data[port][slot];
    PadInfo[port][slot].command->count = 0;
    PadInfo[port][slot].dmaId = 0;
    return buffer[PAD_ANSWER];
}

int scePadPortClose(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    buffer[0] = PAD_RPC_CLOSE;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = 1;
    if (padCall(buffer) < 0) return 0;
    PadInfo[port][slot].open = 0;
    return buffer[PAD_ANSWER];
}

PadDmaData *padGetDmaStr(int port, int slot)
{
    PadDmaData *pad;
    int current;

    pad = PadInfo[port][slot].padData;
    SyncDCache(pad, (char *)&pad[2] - 1);
    current = pad[0].frame < pad[1].frame;
    return pad + current;
}

int scePadGetFrameCount(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    return padGetDmaStr(port, slot)->frame;
}

int scePadRead(int port, int slot, unsigned char *rdata)
{
    PadDmaData frame;
    PadDmaData *pad;
    int interrupts;

    if (PadInfo[port][slot].open == 0) return 0;
    interrupts = DIntr();
    pad = &frame;
    *pad = *padGetDmaStr(port, slot);
    memcpy(rdata, pad->data, pad->length);
    if (interrupts == 1) EIntr();
    return pad->length;
}

int scePadGetState(int port, int slot)
{
    PadDmaData *pad;

    if (PadInfo[port][slot].open == 0) return PAD_STATE_CLOSED;
    pad = padGetDmaStr(port, slot);
    if (pad->state == PAD_STATE_STABLE) {
        if (pad->reqState == PAD_RSTAT_BUSY) return PAD_STATE_EXECCMD;
    }
    return pad->state;
}

static char *PadStateStr[] = {"DISCONNECT", "", "FINDCTP1", "", "", "EXECCMD", "STABLE", "ERROR"};
static char *ReqStateStr[] = {"COMPLETE", "FAILED", "BUSY"};

void scePadStateIntToStr(unsigned int state, char *str)
{
    if (state < 8) {
        strcpy(str, PadStateStr[state]);
        return;
    }
    strcpy(str, "");
}

int scePadSetReqState(int port, int slot, int state)
{
    if (PadInfo[port][slot].open == 0) return 0;
    padGetDmaStr(port, slot)->reqState = state;
    return 1;
}

int scePadGetReqState(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    return padGetDmaStr(port, slot)->reqState;
}

void scePadReqIntToStr(unsigned int state, char *str)
{
    if (state < 4) { /* one past the last name */
        strcpy(str, ReqStateStr[state]);
        return;
    }
    strcpy(str, "");
}

/* `term` -1 asks for the count, otherwise `offs` 1..4 picks one of the combination's four bytes. */
int scePadInfoComb(int port, int slot, int term, int offs)
{
    PadDmaData *pad;

    if (PadInfo[port][slot].open == 0) return 0;
    pad = padGetDmaStr(port, slot);
    if (pad->currentTask != PAD_TASK_STABLE) return 0;
    if (pad->modeConfig < PAD_CONFIG) return 0;
    if (term >= pad->nrOfCombs) return 0;
    if (term == -1) return pad->nrOfCombs;
    switch (offs) {
    case 1:
        return pad->combData[term][0];
    case 2:
        return pad->combData[term][1];
    case 3:
        return pad->combData[term][2];
    case 4:
        return pad->combData[term][3];
    }
    return 0;
}

/* `actuator` -1 asks for the count, otherwise `cmd` -1..2 picks one of the actuator's four bytes. */
int scePadInfoAct(int port, int slot, int actuator, int cmd)
{
    PadDmaData *pad;

    if (PadInfo[port][slot].open == 0) return 0;
    pad = padGetDmaStr(port, slot);
    if (pad->currentTask != PAD_TASK_STABLE) return 0;
    if (pad->modeConfig < PAD_CONFIG) return 0;
    if (actuator == -1) return pad->nrOfActuators;
    if (actuator >= pad->nrOfActuators) return 0;
    switch (cmd) {
    case -1:
        return pad->actData[actuator][0];
    case 0:
        return pad->actData[actuator][1];
    case 1:
        return pad->actData[actuator][2];
    case 2:
        return pad->actData[actuator][3];
    }
    return 0;
}

int scePadInfoMode(int port, int slot, int term, int offs)
{
    PadDmaData *pad;

    if (PadInfo[port][slot].open == 0) return 0;
    pad = padGetDmaStr(port, slot);
    if (pad->currentTask != PAD_TASK_STABLE) return 0;
    if (pad->reqState == PAD_RSTAT_BUSY) return 0;
    switch (term) {
    case PAD_MODECURID:
        if (pad->modeCurId == PAD_ID_CONFIGURING) return 0;
        return pad->modeCurId >> 4;
    case PAD_MODECUREXID:
        if (pad->modeConfig == PAD_CONFIG_NONE) return 0;
        return pad->modeTable[pad->modeCurOffs];
    case PAD_MODECUROFFS:
        if (pad->modeConfig == PAD_CONFIG_NONE) return 0;
        return pad->modeCurOffs;
    case PAD_MODETABLE:
        if (pad->modeConfig == PAD_CONFIG_NONE) return 0;
        if (offs == -1) return pad->nrOfModes;
        if (offs < pad->nrOfModes) return pad->modeTable[offs];
        return 0;
    }
    return 0;
}

int scePadSetMainMode(int port, int slot, int offs, int lock)
{
    buffer[0] = PAD_RPC_SET_MAIN_MODE;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = offs;
    buffer[4] = lock;
    if (padCall(buffer) < 0) return 0;
    if (buffer[5] == 1) scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    return buffer[5];
}

int scePadSetActDirect(int port, int slot, const unsigned char *data)
{
    int i;
    PadIopCommand *command;

    if (padGetDmaStr(port, slot)->currentTask != PAD_TASK_STABLE) return 0;
    command = PadInfo[port][slot].command;
    for (i = 0; i < PAD_ACT_BYTES; i++) command->data[i] = data[i];
    command->command = PAD_IOP_SET_ACT_DIRECT;
    command->size = PAD_ACT_BYTES;
    if (_send_to_iop(port, slot) != 1) return 0;
    return 1;
}

int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    int i;
    int *args;
    unsigned char *align;

    args = buffer;
    args[0] = PAD_RPC_SET_ACT_ALIGN;
    args[1] = port;
    args[2] = slot;
    align = (unsigned char *)&args[3];
    for (i = 0; i < PAD_ACT_BYTES; i++) align[i] = data[i];
    if (padCall(args) < 0) return 0;
    if (args[5] == 1) scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    return args[5];
}

int scePadGetButtonMask(int port, int slot)
{
    PadDmaData *pad;

    if (PadInfo[port][slot].open == 0) return 0;
    pad = padGetDmaStr(port, slot);
    if (pad->currentTask != PAD_TASK_STABLE) return 0;
    if (pad->modeConfig < PAD_CONFIG) return 0;
    if (pad->model < PAD_MODEL_PRESSURE) return 0;
    return pad->buttonMask[0] + ((unsigned long)pad->buttonMask[1] << 8) +
           ((unsigned long)pad->buttonMask[2] << 16) + ((unsigned long)pad->buttonMask[3] << 24);
}

int scePadSetButtonInfo(int port, int slot, int info)
{
    buffer[0] = PAD_RPC_SET_BUTTON_INFO;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = info;
    if (padCall(buffer) < 0) return 0;
    if (buffer[4] == 1) scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    return buffer[4];
}

/* bits of the button mask: the twelve pressure bytes, and with them the buttons and the sticks */
#define PAD_PRESSURE_BUTTONS 0xfff
#define PAD_BUTTONS_AND_STICKS 0x3ffff

/* whether the controller can report pressure */
int scePadInfoPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    return scePadGetButtonMask(port, slot) == PAD_BUTTONS_AND_STICKS;
}

int scePadEnterPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    return scePadSetButtonInfo(port, slot, PAD_PRESSURE_BUTTONS);
}

int scePadExitPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0) return 0;
    return scePadSetButtonInfo(port, slot, 0);
}

typedef struct PadVrefParam {
    unsigned char param[12];
} PadVrefParam;

int scePadSetVrefParam(int port, int slot, const PadVrefParam *param)
{
    int *args;

    args = buffer;
    args[0] = PAD_RPC_SET_VREF_PARAM;
    args[1] = port;
    args[2] = slot;
    *(PadVrefParam *)&args[3] = *param;
    if (padCall(args) < 0) return 0;
    if (args[7] == 1) scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    return args[7];
}

int scePadGetPortMax(void)
{
    buffer[0] = PAD_RPC_GET_PORT_MAX;
    if (padCall(buffer) < 0) return 0;
    return buffer[PAD_ANSWER];
}

int scePadGetSlotMax(int port)
{
    buffer[0] = PAD_RPC_GET_SLOT_MAX;
    buffer[1] = port;
    if (padCall(buffer) < 0) return 0;
    return buffer[PAD_ANSWER];
}

int scePadGetModVersion(void)
{
    buffer[0] = PAD_RPC_GET_MOD_VERSION;
    if (padCall(buffer) < 0) return 0;
    return buffer[PAD_ANSWER];
}

int scePadSetWarningLevel(int level)
{
    buffer[0] = PAD_RPC_SET_WARNING_LEVEL;
    buffer[1] = level;
    if (padCall(buffer) < 0) return 0;
    return buffer[2];
}
