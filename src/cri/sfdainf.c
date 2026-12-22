/* The additional-information channel: the handler of stream graph slot 8. It hands up to three
 * user outputs (a stream joint and its callbacks each) the data of the buffer channel the slot reads;
 * its errors are 0xFF0006xx. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfdmods.h"


#define SFAINF_SLOT 8
#define SFAINF_NOUT 3

void sfuo_SetUoch(SfdUoch *out, SfdSj *sj, SfdUochFn begin, SfdUochFn end, void *arg);
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from);
void sfuo_InitUoch(SfdUoch *out);
int sfuo_IsTerm(SfdPly *hn);
int sfuo_IsPrepEnd(SfdPly *hn);
int sfuo_OutputServer(SfdPly *hn);
void sfuo_ChkTermFlg(SfdPly *hn);
void sfuo_ChkPrepFlg(SfdPly *hn);

int SFD_SetSystemUsrSj(SfdPly *hn, int index, SfdSj *sj, SfdUochFn end, void *arg) {
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfdUoch *out;
    SfainfList *list;
    long status;

    /* matching construct: an int status orders the error block differently */
    status = SFLIB_CheckHn(hn);
    if (status != 0) {
        return sfd_ReportError(0, 0xFF000192);
    }
    /* The list pointer is read before the channel test, as retail does. */
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFAINF_SLOT) {
        return sfd_ReportError(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, sj, 0, end, arg);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

int SFD_SetUsrSj(void *sfd, int index, SfdSj *sj, SfdUochFn begin) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfdUoch *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000191);
    }
    /* The list pointer is read before the channel test, as retail does. */
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFAINF_SLOT) {
        return sfd_ReportError(hn, 0xFF000602);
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
    if (SFTRN_GetTermFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFAINF_SLOT, 1);
    }
}

int sfuo_IsTerm(SfdPly *hn) {
    return 1;
}

void sfuo_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFAINF_SLOT, 1);
    }
}

int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}

int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

int SFUO_Create(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    SfainfList *list = &hn->uo;

    trn->hn.uo = list;
    sfuo_InitInf(hn, list, trn->bufIn);
    return 0;
}

void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from) {
    int i;

    list->nout = 0;
    for (i = 0; i < SFAINF_NOUT; i++) {
        sfuo_InitUoch(&list->out[i]);
        SFBUF_SetUoch(hn, from, i, &list->out[i]);
    }
}

void sfuo_InitUoch(SfdUoch *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}

void sfuo_SetUoch(SfdUoch *out, SfdSj *sj, SfdUochFn begin, SfdUochFn end, void *arg) {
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
    sfd_ReportError(hn, 0xFF000601);
}

void SFUO_AddWrite(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000601);
}

void SFUO_GetRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000601);
}

void SFUO_AddRead(SfdPly *hn) {
    sfd_ReportError(hn, 0xFF000601);
}

int SFUO_Seek(void) {
    return 0;
}

/* the module's entries (sftrn) */
const SfdTrnFn sfuo_handler[14] = {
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
