/* CRI ADXAMP: measures the peak amplitude of each channel of decoded samples, one frame at a time, and writes
 * one record per frame to the channel's output stream joint. */
#include "dw4/cri/sj.h"
#include <string.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"

#define ADXAMP_MAX_OBJ 16
#define ADXAMP_MAX_CH 2
#define ADXAMP_DEF_FRMLEN 0.1f

enum AdxAmpStat {
    ADXAMP_STAT_STOP = 0,
    ADXAMP_STAT_EXEC = 2
};

/* One measured frame, as the output joint carries it. */
typedef struct AdxAmpRec {
    int peak;
    int nsmpl;      /* samples before it */
    int sfreq;
    int frmsmpl;    /* samples in it */
} AdxAmpRec;

typedef struct AdxAmpObj {
    signed char used;               /* 0x00 */
    signed char stat;               /* 0x01: AdxAmpStat */
    signed char maxnch;             /* 0x02 */
    char rsv;                       /* 0x03 */
    SjObj *sji[ADXAMP_MAX_CH];      /* 0x04: decoded samples in */
    SjObj *sjo[ADXAMP_MAX_CH];      /* 0x0c: amplitude records out */
    int nsmpl[ADXAMP_MAX_CH];       /* 0x14: samples measured, per channel */
    int nch;                        /* 0x1c */
    int sfreq;                      /* 0x20 */
    float frmlen;                   /* 0x24: seconds per measured frame */
    float frmprd;                   /* 0x28: seconds from frame to frame; not used */
    int nfrm;                       /* 0x2c: frames measured */
} AdxAmpObj;

static int adxamp_init_cnt = 0;
static AdxAmpObj adxamp_obj[ADXAMP_MAX_OBJ] = {0};

void adxamp_extract(AdxAmpObj *amp);

void ADXAMP_Init(void)
{
    if (adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
    adxamp_init_cnt++;
}

void ADXAMP_Finish(void)
{
    if (--adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
}

AdxAmpObj *ADXAMP_Create(int maxnch, SjObj **sji, SjObj **sjo)
{
    AdxAmpObj *amp;
    int i;
    int ch;

    for (i = 0; i < ADXAMP_MAX_OBJ; i++) {
        if (adxamp_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXAMP_MAX_OBJ) {
        return 0;
    }
    ADXCRS_Lock();
    amp = &adxamp_obj[i];
    amp->maxnch = maxnch;
    for (ch = 0; ch < maxnch; ch++) {
        amp->nsmpl[ch] = 0;
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
    }
    amp->sfreq = ADX_DEF_SFREQ;
    amp->stat = ADXAMP_STAT_STOP;
    amp->nfrm = 0;
    amp->frmlen = ADXAMP_DEF_FRMLEN;
    amp->nch = maxnch;
    amp->frmprd = ADXAMP_DEF_FRMLEN;
    amp->used = 1;
    ADXCRS_Unlock();
    return amp;
}

void ADXAMP_Destroy(AdxAmpObj *amp)
{
    if (amp != 0) {
        ADXCRS_Lock();
        memset(amp, 0, sizeof(AdxAmpObj));
        ADXCRS_Unlock();
    }
}

int ADXAMP_GetStat(AdxAmpObj *amp)
{
    return amp->stat;
}

/* Empties every input and output stream joint and starts measuring. */
void ADXAMP_Start(AdxAmpObj *amp)
{
    SjChunk ck;
    SjObj *sj;
    int ch;

    for (ch = 0; ch < amp->maxnch; ch++) {
        amp->nsmpl[ch] = 0;
    }
    amp->nfrm = 0;
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sji[ch];
        SJ_Reset(sj);
        SJ_GetChunk(sj, SJ_LIN_FREE, SJ_GetNumData(sj, SJ_LIN_FREE), &ck);
        memset(ck.data, 0, ck.len);
        SJ_UngetChunk(sj, SJ_LIN_FREE, &ck);
    }
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sjo[ch];
        SJ_Reset(sj);
        SJ_GetChunk(sj, SJ_LIN_FREE, SJ_GetNumData(sj, SJ_LIN_FREE), &ck);
        memset(ck.data, 0, ck.len);
        SJ_UngetChunk(sj, SJ_LIN_FREE, &ck);
    }
    amp->stat = ADXAMP_STAT_EXEC;
}

void ADXAMP_Stop(AdxAmpObj *amp)
{
    amp->stat = ADXAMP_STAT_STOP;
}

void ADXAMP_ExecHndl(AdxAmpObj *amp)
{
    if (amp->stat == ADXAMP_STAT_EXEC) {
        adxamp_extract(amp);
    }
}

void ADXAMP_ExecServer(void)
{
    AdxAmpObj *amp;
    int i;

    for (i = 0, amp = adxamp_obj; i < ADXAMP_MAX_OBJ; i++, amp++) {
        if (amp->used == 1) {
            ADXAMP_ExecHndl(amp);
        }
    }
}

int ADXAMP_GetExtractNumSmpl(AdxAmpObj *amp)
{
    return amp->nsmpl[0];
}

void ADXAMP_SetSfreq(AdxAmpObj *amp, int sfreq)
{
    amp->sfreq = sfreq;
}

int ADXAMP_GetSfreq(AdxAmpObj *amp)
{
    return amp->sfreq;
}

void ADXAMP_SetFrmLen(AdxAmpObj *amp, float frmlen)
{
    amp->frmlen = frmlen;
}

float ADXAMP_GetFrmLen(AdxAmpObj *amp)
{
    return amp->frmlen;
}

void ADXAMP_SetFrmPrd(AdxAmpObj *amp, float frmprd)
{
    amp->frmprd = frmprd;
}

float ADXAMP_GetFrmPrd(AdxAmpObj *amp)
{
    return amp->frmprd;
}

/* As many whole frames as the input holds and the output has room for: the peak of the absolute sample values of
 * each. */
void adxamp_extract(AdxAmpObj *amp)
{
    SjChunk ck;
    SjChunk ckrec;
    short *sample;
    AdxAmpRec *rec;
    int ch;
    int frmsmpl = (int)(amp->sfreq * amp->frmlen);
    int nready;
    int nroom;
    int nfrm;
    int got;
    int nsmpl;
    int peak;
    int level;
    int i;
    int k;

    for (ch = 0; ch < amp->nch; ch++) {
        nready = SJ_GetNumData(amp->sji[ch], SJ_LIN_DATA) / (int)sizeof(short) / frmsmpl;
        nroom = SJ_GetNumData(amp->sjo[ch], SJ_LIN_FREE) / (int)sizeof(AdxAmpRec);
        nfrm = nready < nroom ? nready : nroom;
        for (i = 0; i < nfrm; i++) {
            peak = 0;
            for (got = 0; got < frmsmpl; got += nsmpl) {
                SJ_GetChunk(amp->sji[ch], SJ_LIN_DATA, (frmsmpl - got) * 2, &ck);
                nsmpl = ck.len / 2;
                for (sample = (short *)ck.data, k = 0; k < nsmpl; k++, sample++) {
                    level = *sample;
                    if (level < 0) {
                        level = -level;
                    }
                    if (peak < level) {
                        peak = level;
                    }
                }
                SJ_PutChunk(amp->sji[ch], SJ_LIN_FREE, &ck);
            }
            SJ_GetChunk(amp->sjo[ch], SJ_LIN_FREE, sizeof(AdxAmpRec), &ckrec);
            if (ckrec.len == 0) {
                for (;;) {
                }
            }
            rec = (AdxAmpRec *)ckrec.data;
            rec->peak = peak;
            rec->nsmpl = amp->nsmpl[ch];
            rec->sfreq = amp->sfreq;
            rec->frmsmpl = frmsmpl;
            SJ_PutChunk(amp->sjo[ch], SJ_LIN_DATA, &ckrec);
            amp->nsmpl[ch] += frmsmpl;
            amp->nfrm++;
        }
    }
}
