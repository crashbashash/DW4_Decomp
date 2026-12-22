#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"


/* The supply module: the application writes the stream into the supply module's output channel
 * itself, so the handler only answers the write requests and marks the channel at each server call. */

int sfsup_Init(void) {
    return 0;
}

int sfsup_Finish(void) {
    return 0;
}

int sfsup_ExecServer(SfdPly *hn) {
    SFBUF_SetPrepFlg(hn, hn->trn[0].bufOut[0], 1);
    return 0;
}

int sfsup_Create(void) {
    return 0;
}

int sfsup_Destroy(void) {
    return 0;
}

int sfsup_Prep(void) {
    return 0;
}

int sfsup_Start(void) {
    return 0;
}

int sfsup_Stop(void) {
    return 0;
}

int sfsup_Pause(void) {
    return 0;
}

void sfsup_GetWrite(SfdPly *hn, SfdBufStat *stat) {
    SFBUF_RingGetWrite(hn, hn->trn[0].bufOut[0], stat);
}

void sfsup_AddWrite(SfdPly *hn, int len, int tail) {
    SFBUF_RingAddWrite(hn, hn->trn[0].bufOut[0], len, tail);
}

void sfsup_GetRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000501);
}

void sfsup_AddRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000501);
}

int sfsup_LoadRec(void) {
    return 0;
}

/* the module's entries (sftrn) */
const SfdTrnFn sfsup_handler[14] = {
    (SfdTrnFn)sfsup_Init,
    (SfdTrnFn)sfsup_Finish,
    (SfdTrnFn)sfsup_ExecServer,
    (SfdTrnFn)sfsup_Create,
    (SfdTrnFn)sfsup_Destroy,
    (SfdTrnFn)sfsup_Prep,
    (SfdTrnFn)sfsup_Start,
    (SfdTrnFn)sfsup_Stop,
    (SfdTrnFn)sfsup_Pause,
    (SfdTrnFn)sfsup_GetWrite,
    (SfdTrnFn)sfsup_AddWrite,
    (SfdTrnFn)sfsup_GetRead,
    (SfdTrnFn)sfsup_AddRead,
    (SfdTrnFn)sfsup_LoadRec
};
