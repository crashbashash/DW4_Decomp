/* SFSET: the conditions of a handle (SFD_COND_*) and what it tells about itself. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfset_SetCondAll(int index, int value);
void sfset_SetUsrCond(SfdPly *hn, int index, int value);
int sfset_IsCondValid(SfdPly *hn, int index, int value);
void SFSET_GetTrHn(SfdPly *hn, int index, int *out);

int SFD_GetSvrStat(void)
{
    return SFPLY_DecideSvrStat();
}

int SFD_GetHnStat(void *sfd)
{
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_HN_STAT));
    }
    return hn->stat;
}

int SFD_SetCond(void *sfd, int index, int value)
{
    SfdPly *hn = sfd;
    if (hn == 0) {
        sfset_SetCondAll(index, value);
        SFLIB_libwork.cond[index] = value;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_COND));
        }
        SFSET_SetCond(hn, index, value);
        sfset_SetUsrCond(hn, index, value);
    }
    return 0;
}

void sfset_SetCondAll(int index, int value)
{
    SfdPly **handles = SFLIB_libwork.hn;
    int i;
    for (i = 0; i < SFD_NHN; i++) {
        if (handles[i] != 0) {
            SFSET_SetCond(handles[i], index, value);
        }
    }
}

void SFSET_SetCond(void *sfd, int index, int value)
{
    SfdPly *hn = sfd;
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond[index] = value;
    }
}

void sfset_SetUsrCond(SfdPly *hn, int index, int value)
{
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond2[index] = value;
    }
}

int sfset_IsCondValid(SfdPly *hn, int index, int value)
{
    if (index == SFD_COND_AUDIO && value == 1 && SFTRN_IsSetup(hn, SFD_TR_AUDIO) == 0) {
        return 0;
    }
    if (index == SFD_COND_VIDEO && value == 1 && SFTRN_IsSetup(hn, SFD_TR_VIDEO) == 0) {
        return 0;
    }
    return 1;
}

int SFD_GetCond(void *sfd, int index, int *out)
{
    SfdPly *hn = sfd;
    if (hn == 0) {
        *out = SFLIB_libwork.cond[index];
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_COND));
        }
        *out = SFSET_GetCond(hn, index);
    }
    return 0;
}

int SFSET_GetCond(void *sfd, int index)
{
    SfdPly *hn = sfd;
    return hn->cond[index];
}

/* What is known of the movie by now: sizes, frame rate, streams. */
int SFD_GetMvInf(void *sfd, SfdMvInf *out)
{
    SfdPly *hn = sfd;
    int err = SFLIB_CheckHn(hn);
    if (err != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_MV_INF));
    }
    *out = hn->mvInf;
    return err;
}

int SFD_GetPlyInf(void *sfd, SfdPlyInf *out)
{
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_PLY_INF));
    }
    *out = hn->plyInf;
    return 0;
}

/* The decoding times of all pictures are added up in tsum[0]. */
int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf)
{
    int i;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_TMR_INF));
    }
    *inf = hn->tmr;
    for (i = M2V_PICTYPE_I; i <= M2V_PICTYPE_B; i++) {
        inf->tsum[0].sum += inf->tsum[i].sum;
        inf->tsum[0].min = (inf->tsum[i].min < inf->tsum[0].min) ? inf->tsum[i].min : inf->tsum[0].min;
        inf->tsum[0].max = (inf->tsum[0].max < inf->tsum[i].max) ? inf->tsum[i].max : inf->tsum[0].max;
        inf->tsum[0].count += inf->tsum[i].count;
    }
    return 0;
}

/* The library handle inside a stream module, for example the ADXT player of SFD_TR_AUDIO; 0 without one. It is the first word of
 * the module's own data. */
int SFD_GetTrHn(void *sfd, int index, int *out)
{
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_TR_HN));
    }
    SFSET_GetTrHn(hn, index, out);
    return 0;
}

/* The first word of a module's work: the handle of the library behind it (MPS, MPV, ADXT). */
void SFSET_GetTrHn(SfdPly *hn, int index, int *out)
{
    int *value = hn->trn[index].hn.obj;
    if (value == 0) {
        *out = 0;
        return;
    }
    *out = *value;
}

/* The packet with CRI's header of the movie; 0 and 0 when none has come. */
int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size)
{
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_SOFDEC_HEADER));
    }
    if (hn->hdr.valid != 0) {
        *data = hn->hdr.data;
        *size = hn->hdr.size;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
