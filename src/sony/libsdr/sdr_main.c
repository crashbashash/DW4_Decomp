/* sdr_main.c - the sound chip's remote calls: sceSdRemote sends one of libsd's calls to sdr.irx on the IOP (libsdr.a
 * sdr_main.o). */
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/sif.h"
#include "dw4/sony/libsdr.h"
#include "dw4/sony/libkernl.h"

typedef char *ArgList;
#define ARGS_START(args, last) ((args) = (ArgList)__builtin_next_arg(last) - (8 - __builtin_args_info(0)) * 8)
#define ARGS_NEXT(args, type) ((args) += 8, *(type *)((args) - 8))

/* one row of a batch, as libsd takes it */
typedef struct {
    unsigned short func;
    unsigned short entry;
    unsigned int value;
} SdBatch;

#define SD_REMOTE_SERVER 0x80000701

/* the calls sdr.irx knows that need more than their numbers sent on */
#define rSdSetEffectAttr 0x8130
#define rSdGetEffectAttr 0x8140
#define rSdSetTransIntrHandler 0x8160
#define rSdSetSpu2IntrHandler 0x8170
#define rSdSetEffectMode 0x81a0
#define rSdSetEffectModeParams 0x81b0
#define rSdProcBatch2 0x81c0
#define rSdProcBatchEx2 0x81d0
#define rSdUserCommand0 0x9000
#define rSdUserCommandF 0x90f0

static sceSifEndFunc sceSdEndFunc = 0;
static void *sceSdEndGp = 0;
char libsdrVersion[16] = "PsIIlibsdr  2800";

static unsigned int sbuff[16] __attribute__((aligned(64)));
static sceSifClientData sceSd_gCd;

/* the empty loop after each try to bind the server */
#define BIND_SPINS 10000
/* the sizes of what is sent and answered, in bytes: all of sbuff, a call's answer, a structure of effect attributes */
#define SD_CALL_BYTES 64
#define SD_ANSWER_BYTES 16
#define SD_EFFECT_ATTR_BYTES 64

/* Binds the sound server on the I/O processor. 0, or -1 if that fails. */
int sceSdRemoteInit(void)
{
    int spins;

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&sceSd_gCd, SD_REMOTE_SERVER, 0) < 0) {
            scePrintf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        spins = BIND_SPINS;
        while (spins--)
            ;
    } while (sceSd_gCd.serve == 0);
    sceSdEndFunc = 0;
    sceSdEndGp = 0;
    FlushCache(0);
    return 0;
}

int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int wait)
{
    static sceSifDmaData transData;
    unsigned int id;

    if (wait == 0) return -1;
    transData.data = src;
    transData.addr = dest;
    transData.size = size;
    transData.mode = 0;
    id = sceSifSetDma(&transData, 1);
    if (id == 0) return -1;
    if (wait == 1) {
        while (sceSifDmaStat(id) >= 0)
            ;
    }
    return 0;
}

sceSifEndFunc sceSdCallBack(sceSifEndFunc func)
{
    sceSifEndFunc prev = sceSdEndFunc;

    sceSdEndFunc = func;
    sceSdEndGp = GetGp();
    return prev;
}

/* Sends the call `command` with up to six arguments (sceSdRemote(block, command, ...)). With `block` 0 it returns at
 * once, and the function given to sceSdCallBack is called at the end; otherwise it waits. Returns the call's answer.
 *
 * Most calls go as their numbers, sixteen words there and four back. Exceptions: those that set or read the effect
 * attributes send or receive a structure, a batch sends its whole list, and a user command sends what its arguments
 * point to. The handlers of the two interrupts run on this side, so they are kept here and only the call goes over;
 * it returns the handler it replaces. */
int sceSdRemote(int block, ...)
{
    int ret, i;
    unsigned int mode, command;
    ArgList args;
    sceSifEndFunc end = 0;
    int previous;
    void *gp = 0;

    ARGS_START(args, block);
    mode = block;
    command = ARGS_NEXT(args, int);
    sbuff[0] = (int)sbuff;
    for (i = 1; i < 7; i++) {
        sbuff[i] = ARGS_NEXT(args, int);
    }
    /* block 0 is the RPC's mode 1, "do not wait" */
    if (mode == 0) {
        mode = 1;
        end = sceSdEndFunc;
    } else {
        mode = 0;
    }
    previous = 0;
    if (command == rSdSetTransIntrHandler) {
        if (sbuff[1] == 0) {
            previous = (int)_sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = (void *)sbuff[2];
            _sce_sdr_transIntr0Arg = (void *)sbuff[3];
            _sce_sdr_transIntr0Gp = GetGp();
        } else {
            previous = (int)_sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = (void *)sbuff[2];
            _sce_sdr_transIntr1Arg = (void *)sbuff[3];
            _sce_sdr_transIntr1Gp = GetGp();
        }
    } else if (command == rSdSetSpu2IntrHandler) {
        previous = (int)_sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = (void *)sbuff[1];
        _sce_sdr_spu2IntrArg = (void *)sbuff[2];
        _sce_sdr_spu2IntrGp = GetGp();
    }
    /* the end function runs with the global pointer it was registered under */
    ret = 0;
    if (command == rSdSetEffectAttr || command == rSdSetEffectMode || command == rSdSetEffectModeParams) {
        if (end != 0) gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command | sbuff[1], mode, (void *)sbuff[2],
                     SD_EFFECT_ATTR_BYTES, sbuff, SD_CALL_BYTES, end, (void *)sbuff[0]);
        if (end != 0) (void)SetGp(gp);
        ret = sbuff[0];
    } else if (command == rSdGetEffectAttr) {
        if (end != 0) gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command | sbuff[1], mode, &sbuff[0], SD_CALL_BYTES, (void *)sbuff[2],
                     SD_EFFECT_ATTR_BYTES, end, (void *)sbuff[2]);
        if (end != 0) (void)SetGp(gp);
    } else if (command == rSdProcBatch2 || command == rSdProcBatchEx2) {
        SdBatch *batch;
        unsigned int results;
        int resultsSize;

        /* list, number of rows, results, their size: the row ahead of the list carries the number. Without a place
         * for the results the last one comes back as the answer. */
        batch = (SdBatch *)sbuff[1];
        batch[0].entry = sbuff[2];
        if (command == rSdProcBatchEx2) {
            batch[0].value = sbuff[5];
        }
        results = sbuff[3];
        resultsSize = sbuff[4];
        if (sbuff[3] == 0) {
            results = (unsigned int)&ret;
            resultsSize = sizeof(ret);
        }
        if (end != 0) gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, mode, (void *)sbuff[1],
                     (int)(sizeof(SdBatch) * (sbuff[2] + 1)), (void *)results, resultsSize, end,
                     (void *)sbuff);
        if (end != 0) (void)SetGp(gp);
        if (sbuff[3] != 0) {
            ret = (int)*(unsigned int *)sbuff[3];
        }
    } else if (command >= rSdUserCommand0 && command <= rSdUserCommandF) {
        if (end != 0) gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, mode, (void *)sbuff[1], (int)sbuff[2], &sbuff[0],
                     SD_ANSWER_BYTES, end, &sbuff[0]);
        if (end != 0) (void)SetGp(gp);
        ret = sbuff[0];
    } else {
        if (end != 0) gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, mode, &sbuff[0], SD_CALL_BYTES, &sbuff[0], SD_ANSWER_BYTES, end,
                     &sbuff[0]);
        if (end != 0) (void)SetGp(gp);
        ret = sbuff[0];
    }
    switch (command) {
    case rSdSetTransIntrHandler:
    case rSdSetSpu2IntrHandler:
        ret = previous;
        break;
    }
    return ret;
}
