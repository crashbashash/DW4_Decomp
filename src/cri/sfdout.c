/* SFVOM: the video output module of an SFD handle. The application takes the decoded frames itself: SFD_GetFrm gets the next one
 * once it is due, SFD_RelFrm gives it back. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfdmods.h"

int sfvom_IsTerm(SfdPly *hn);
int sfvom_IsPrepEnd(SfdPly *hn);
int sfvom_OutputServer(SfdPly *hn);
void sfvom_ChkTermFlg(SfdPly *hn);
void sfvom_ChkPrepFlg(SfdPly *hn);

int SFVOM_Init(void) {
    return 0;
}

int SFVOM_Finish(void) {
    return 0;
}

int SFVOM_ExecServer(SfdPly *hn) {
    int result;

    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 0) {
        return 0;
    }
    sfvom_ChkTermFlg(hn);
    result = sfvom_OutputServer(hn);
    sfvom_ChkPrepFlg(hn);
    return result;
}

void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFD_TR_VIDEO_OUT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_VIDEO_OUT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFD_TR_VIDEO_OUT, 1);
    }
}

int sfvom_IsTerm(SfdPly *hn) {
    if (SFSET_GetCond(hn, SFD_COND_SYNCMODE) == SFD_SYNCMODE_NONE) {
        return 1;
    }
    return SFTIM_IsVideoTerm(hn) != 0;
}

void sfvom_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFD_TR_VIDEO_OUT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFD_TR_VIDEO_OUT].bufIn) == 1
        && sfvom_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFD_TR_VIDEO_OUT, 1);
    }
}

int sfvom_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* Nothing to put out in the server's step: the application fetches each frame with SFD_GetFrm. */
int sfvom_OutputServer(SfdPly *hn) {
    return 0;
}

int SFVOM_Create(void) {
    return 0;
}

int SFVOM_Destroy(void) {
    return 0;
}

int SFVOM_Standby(void) {
    return 0;
}

int SFVOM_Start(void) {
    return 0;
}

int SFVOM_Stop(void) {
    return 0;
}

int SFVOM_Pause(void) {
    return 0;
}

void SFVOM_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_VIDEO_OUT_NO_WRITE);
}

void SFVOM_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_VIDEO_OUT_NO_WRITE);
}

/* *frm is 0 when no frame is due. */
int SFVOM_GetRead(SfdPly *hn, SfdFrameInfo **frm) {
    int result;

    if (hn->stat != SFD_STAT_STBY && hn->stat != SFD_STAT_PLAY) {
        *frm = 0;
        return 0;
    }
    result = SFBUF_VfrmGetRead(hn, hn->trn[SFD_TR_VIDEO_OUT].bufIn, frm);
    if (result != 0) {
        return result;
    }
    result = SFTIM_IsGetFrmTime(hn, *frm);
    if (result == 0) {
        *frm = 0;
        return result;
    }
    return 0;
}

void SFVOM_AddRead(SfdPly *hn, SfdFrameInfo *frm) {
    SFBUF_VfrmAddRead(hn, hn->trn[SFD_TR_VIDEO_OUT].bufIn, frm);
}

int SFVOM_Seek(void) {
    return 0;
}

/* the module's entries (SFD_TRF_*) */
const SfdTrnFn SFD_tr_vo_manu[14] = {
    (SfdTrnFn)SFVOM_Init,
    (SfdTrnFn)SFVOM_Finish,
    (SfdTrnFn)SFVOM_ExecServer,
    (SfdTrnFn)SFVOM_Create,
    (SfdTrnFn)SFVOM_Destroy,
    (SfdTrnFn)SFVOM_Standby,
    (SfdTrnFn)SFVOM_Start,
    (SfdTrnFn)SFVOM_Stop,
    (SfdTrnFn)SFVOM_Pause,
    (SfdTrnFn)SFVOM_GetWrite,
    (SfdTrnFn)SFVOM_AddWrite,
    (SfdTrnFn)SFVOM_GetRead,
    (SfdTrnFn)SFVOM_AddRead,
    (SfdTrnFn)SFVOM_Seek
};
