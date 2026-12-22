/* SFMEM: the input module of an SFD handle. The application writes the stream into the handle's first ring; the module only hands
 * out the free space (SFD_GetWritePtr) and takes the count of what was written (SFD_AddWritePtr). */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"

int SFMEM_Init(void) {
    return 0;
}

int SFMEM_Finish(void) {
    return 0;
}

int SFMEM_ExecServer(SfdPly *hn) {
    SFBUF_SetPrepFlg(hn, hn->trn[SFD_TR_INPUT].bufOut[0], 1);
    return 0;
}

int SFMEM_Create(void) {
    return 0;
}

int SFMEM_Destroy(void) {
    return 0;
}

int SFMEM_Standby(void) {
    return 0;
}

int SFMEM_Start(void) {
    return 0;
}

int SFMEM_Stop(void) {
    return 0;
}

int SFMEM_Pause(void) {
    return 0;
}

void SFMEM_GetWrite(SfdPly *hn, SfdBufStat *stat) {
    SFBUF_RingGetWrite(hn, hn->trn[SFD_TR_INPUT].bufOut[0], stat);
}

void SFMEM_AddWrite(SfdPly *hn, int len, int tail) {
    SFBUF_RingAddWrite(hn, hn->trn[SFD_TR_INPUT].bufOut[0], len, tail);
}

void SFMEM_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_INPUT_NO_READ);
}

void SFMEM_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_INPUT_NO_READ);
}

int SFMEM_Seek(void) {
    return 0;
}

/* the module's entries (SFD_TRF_*) */
const SfdTrnFn SFD_tr_in_mem[14] = {
    (SfdTrnFn)SFMEM_Init,
    (SfdTrnFn)SFMEM_Finish,
    (SfdTrnFn)SFMEM_ExecServer,
    (SfdTrnFn)SFMEM_Create,
    (SfdTrnFn)SFMEM_Destroy,
    (SfdTrnFn)SFMEM_Standby,
    (SfdTrnFn)SFMEM_Start,
    (SfdTrnFn)SFMEM_Stop,
    (SfdTrnFn)SFMEM_Pause,
    (SfdTrnFn)SFMEM_GetWrite,
    (SfdTrnFn)SFMEM_AddWrite,
    (SfdTrnFn)SFMEM_GetRead,
    (SfdTrnFn)SFMEM_AddRead,
    (SfdTrnFn)SFMEM_Seek
};
