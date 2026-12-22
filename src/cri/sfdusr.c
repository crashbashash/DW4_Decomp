/* SFAOAP: the audio output module of an SFD handle, for audio modules that play by themselves, as sfadx.c does: it passes start,
 * stop and pause on to the audio module, and pan, volume and speed to the functions that one has left in SfdAoap. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfdmods.h"

int sfaoap_OutputServer(SfdPly *hn);
void sfaoap_ChkPrepFlg(SfdPly *hn);
void sfaoap_ChkTermFlg(SfdPly *hn);
void sfaoap_InitInf(SfdAoap *aoap);

void SFD_SetOutPan(void *sfd, int ch, int pan) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_OUT_PAN));
        return;
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0) {
        hn->trn[SFD_TR_AUDIO_OUT].hn.aoap->setOutPan(hn, ch, pan);
    }
}

int SFD_GetOutPan(void *sfd, int ch) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_OUT_PAN));
        return 0;
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    return hn->trn[SFD_TR_AUDIO_OUT].hn.aoap->getOutPan(hn, ch);
}

void SFD_SetOutVol(void *sfd, int vol) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_OUT_VOL));
        return;
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0) {
        hn->trn[SFD_TR_AUDIO_OUT].hn.aoap->setOutVol(hn, vol);
    }
}

int SFD_GetOutVol(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_OUT_VOL));
        return 0;
    }
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    return hn->trn[SFD_TR_AUDIO_OUT].hn.aoap->getOutVol(hn);
}

void SFAOAP_SetSpeed(void *sfd, int speed) {
    SfdPly *hn = sfd;
    void (*fn)(SfdPly *, int);
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0) {
        fn = hn->trn[SFD_TR_AUDIO_OUT].hn.aoap->setSpeed;
        if (fn != 0) {
            fn(hn, speed);
        }
    }
}

int SFAOAP_Init(void) {
    return 0;
}

int SFAOAP_Finish(void) {
    return 0;
}

void SFAOAP_ExecServer(SfdPly *hn) {
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) != 0) {
        sfaoap_OutputServer(hn);
    }
}

int sfaoap_OutputServer(SfdPly *hn) {
    sfaoap_ChkPrepFlg(hn);
    sfaoap_ChkTermFlg(hn);
    return 0;
}

void sfaoap_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFD_TR_AUDIO_OUT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFD_TR_AUDIO_OUT].bufIn) == 1) {
        SFTRN_SetPrepFlg(hn, SFD_TR_AUDIO_OUT, 1);
    }
}

void sfaoap_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFD_TR_AUDIO_OUT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_AUDIO_OUT].bufIn) == 1) {
        SFTRN_SetTermFlg(hn, SFD_TR_AUDIO_OUT, 1);
    }
}

int SFAOAP_Create(SfdPly *hn) {
    int result = SFSET_GetCond(hn, SFD_COND_AUDIO);
    SfdAoap *aoap = &hn->aoap;
    if (result != 0) {
        hn->trn[SFD_TR_AUDIO_OUT].hn.aoap = aoap;
        sfaoap_InitInf(aoap);
        result = 0;
    }
    return result;
}

/* Nothing to set here: the audio module enters its functions in the record itself (sfadx.c). */
void sfaoap_InitInf(SfdAoap *aoap) {
}

int SFAOAP_Destroy(void) {
    return 0;
}

int SFAOAP_Standby(SfdPly *hn) {
    int result = SFSET_GetCond(hn, SFD_COND_AUDIO);
    if (result != 0) {
        result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO, SFD_TRF_STANDBY, 0, 0);
    }
    return result;
}

int SFAOAP_Start(SfdPly *hn) {
    int result = SFSET_GetCond(hn, SFD_COND_AUDIO);
    if (result != 0) {
        result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO, SFD_TRF_START, 0, 0);
    }
    return result;
}

int SFAOAP_Stop(SfdPly *hn) {
    int result = SFSET_GetCond(hn, SFD_COND_AUDIO);
    if (result != 0) {
        result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO, SFD_TRF_STOP, 0, 0);
    }
    return result;
}

int SFAOAP_Pause(SfdPly *hn, int mode) {
    int result = SFSET_GetCond(hn, SFD_COND_AUDIO);
    if (result != 0) {
        result = SFTRN_CallTrtTrif(hn, SFD_TR_AUDIO, SFD_TRF_PAUSE, mode, 0);
    }
    return result;
}

void SFAOAP_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_AUDIO_OUT_NO_IO);
}

void SFAOAP_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_AUDIO_OUT_NO_IO);
}

void SFAOAP_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_AUDIO_OUT_NO_IO);
}

void SFAOAP_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_AUDIO_OUT_NO_IO);
}

int SFAOAP_Seek(void) {
    return 0;
}

/* the module's entries (SFD_TRF_*) */
const SfdTrnFn SFD_tr_ao_auto_p[14] = {
    (SfdTrnFn)SFAOAP_Init,
    (SfdTrnFn)SFAOAP_Finish,
    (SfdTrnFn)SFAOAP_ExecServer,
    (SfdTrnFn)SFAOAP_Create,
    (SfdTrnFn)SFAOAP_Destroy,
    (SfdTrnFn)SFAOAP_Standby,
    (SfdTrnFn)SFAOAP_Start,
    (SfdTrnFn)SFAOAP_Stop,
    (SfdTrnFn)SFAOAP_Pause,
    (SfdTrnFn)SFAOAP_GetWrite,
    (SfdTrnFn)SFAOAP_AddWrite,
    (SfdTrnFn)SFAOAP_GetRead,
    (SfdTrnFn)SFAOAP_AddRead,
    (SfdTrnFn)SFAOAP_Seek
};
