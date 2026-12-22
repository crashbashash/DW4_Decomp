/* SFUO: the user output module of an SFD handle. The private streams of a movie can go into stream joints of the application: this
 * module keeps them, and the demultiplexer (sfmps_CopyUsrSj) writes into them. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfdmods.h"

void sfuo_SetUoch(SfdUoch *out, SjObj *sj, SfdUochFn begin, SfdUochFn end, void *arg);
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from);
void sfuo_InitUoch(SfdUoch *out);
int sfuo_IsTerm(SfdPly *hn);
int sfuo_IsPrepEnd(SfdPly *hn);
int sfuo_OutputServer(SfdPly *hn);
void sfuo_ChkTermFlg(SfdPly *hn);
void sfuo_ChkPrepFlg(SfdPly *hn);

/* The application wants a private stream of the movie: the packets of output `index` go into its stream joint, and `end` is
 * called with arg after each. As SFD_SetUsrSj, whose callback gets the handle instead. */
int SFD_SetSystemUsrSj(SfdPly *hn, int index, SjObj *sj, SfdUochFn end, void *arg) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_USER_OUT];
    int from;
    SfdUoch *out;
    SfainfList *list;
    long status;

    /* matching construct: without the long local two instructions change places (natural: 2 words differ) */
    status = SFLIB_CheckHn(hn);
    if (status != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_SYSTEM_USR_SJ));
    }
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_BUF);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, sj, 0, end, arg);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

/* The application wants a private stream of the movie: the packets of output `index` go into its stream joint, and `begin` is
 * called with the handle after each. Without sj the output is switched off. */
int SFD_SetUsrSj(void *sfd, int index, SjObj *sj, SfdUochFn begin) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFD_TR_USER_OUT];
    int from;
    SfdUoch *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_USR_SJ));
    }
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_BUF);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, sj, begin, 0, 0);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

int SFUO_Init(void) {
    return 0;
}

int SFUO_Finish(void) {
    return 0;
}

int SFUO_ExecServer(SfdPly *hn) {
    int result;

    sfuo_ChkTermFlg(hn);
    result = sfuo_OutputServer(hn);
    sfuo_ChkPrepFlg(hn);
    return result;
}

void sfuo_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFD_TR_USER_OUT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFD_TR_USER_OUT].bufIn) == 1
        && sfuo_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFD_TR_USER_OUT, 1);
    }
}

int sfuo_IsTerm(SfdPly *hn) {
    return 1;
}

void sfuo_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFD_TR_USER_OUT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFD_TR_USER_OUT].bufIn) == 1
        && sfuo_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFD_TR_USER_OUT, 1);
    }
}

int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* Nothing to put out in the server's step: the demultiplexer writes straight into the application's stream joints
 * (sfmps_CopyUsrSj). */
int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

/* Sets up the module of the user outputs, by which the application gets the private streams, for a new handle: its list of
 * outputs is the one in the handle, and all of them start empty. */
int SFUO_Create(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFD_TR_USER_OUT];
    SfainfList *list = &hn->uo;

    trn->hn.uo = list;
    sfuo_InitInf(hn, list, trn->bufIn);
    return 0;
}

/* Clears all outputs, in the list and in the buffer `from`, where the demultiplexer looks them up. */
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from) {
    int i;

    list->nout = 0;
    for (i = 0; i < SFD_NUOCH; i++) {
        sfuo_InitUoch(&list->out[i]);
        SFBUF_SetUoch(hn, from, i, &list->out[i]);
    }
}

void sfuo_InitUoch(SfdUoch *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}

void sfuo_SetUoch(SfdUoch *out, SjObj *sj, SfdUochFn begin, SfdUochFn end, void *arg) {
    out->sj = sj;
    out->begin = begin;
    out->end = end;
    out->arg = arg;
}

int SFUO_Destroy(void) {
    return 0;
}

int SFUO_Standby(void) {
    return 0;
}

int SFUO_Start(void) {
    return 0;
}

int SFUO_Stop(void) {
    return 0;
}

int SFUO_Pause(void) {
    return 0;
}

void SFUO_GetWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_IO);
}

void SFUO_AddWrite(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_IO);
}

void SFUO_GetRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_IO);
}

void SFUO_AddRead(SfdPly *hn) {
    SFLIB_SetErr(hn, SFD_ERR_USER_OUT_NO_IO);
}

int SFUO_Seek(void) {
    return 0;
}

/* the module's entries (SFD_TRF_*) */
const SfdTrnFn SFD_tr_uo[14] = {
    (SfdTrnFn)SFUO_Init,
    (SfdTrnFn)SFUO_Finish,
    (SfdTrnFn)SFUO_ExecServer,
    (SfdTrnFn)SFUO_Create,
    (SfdTrnFn)SFUO_Destroy,
    (SfdTrnFn)SFUO_Standby,
    (SfdTrnFn)SFUO_Start,
    (SfdTrnFn)SFUO_Stop,
    (SfdTrnFn)SFUO_Pause,
    (SfdTrnFn)SFUO_GetWrite,
    (SfdTrnFn)SFUO_AddWrite,
    (SfdTrnFn)SFUO_GetRead,
    (SfdTrnFn)SFUO_AddRead,
    (SfdTrnFn)SFUO_Seek
};
