/* CRI ADXPD (ADX packet decoder): decodes a run of ADX blocks for ADXB; src/cri/adxpd.c. */
#ifndef DW4_CRI_ADXPD_H
#define DW4_CRI_ADXPD_H

#ifdef __cplusplus
extern "C" {
#endif

#define ADXPD_MAX_OBJ 16

enum AdxPdStat {
    ADXPD_STAT_STOP = 0,
    ADXPD_STAT_START = 1,
    ADXPD_STAT_DECODE = 2,
    ADXPD_STAT_DECEND = 3
};

/* Which decoder the run takes. A Pro Logic II voice is a mono one. */
enum AdxPdChannels {
    ADXPD_CH_MONO = 1,
    ADXPD_CH_STEREO = 2
};

/* What one run decodes, and where to. */
typedef struct AdxXpndParam {
    int nch;                /* AdxPdChannels */
    unsigned char *ibuf;
    int nblk;               /* blocks to decode, both channels counted */
    short *obuf_l;
    short *obuf_r;
} AdxXpndParam;

typedef struct AdxPdObj {
    int used;
    int xno;
    int mode;               /* never read; the kit of 2002 has an ADXPD_SetMode, and no reader either */
    int stat;               /* AdxPdStat */
    int ndecblk;            /* blocks the last run decoded */
    AdxXpndParam xprm;
    short dly[2][2];        /* per channel, the last two samples */
    short k[2];             /* the predictor's coefficients */
    short key;              /* the key stream: key = key * km + ka per block */
    short km;
    short ka;
} AdxPdObj;

void ADXPD_Init(void);
void ADXPD_Finish(void);
AdxPdObj *ADXPD_Create(void);
void ADXPD_SetCoef(AdxPdObj *pd, int sfreq, int cutoff);
void ADXPD_SetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2);
void ADXPD_GetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2);
void ADXPD_SetExtPrm(AdxPdObj *pd, short key, short km, short ka);
void ADXPD_GetExtPrm(AdxPdObj *pd, unsigned short *key, unsigned short *km, unsigned short *ka);
void ADXPD_Destroy(AdxPdObj *pd);
void ADXPD_SetMode(AdxPdObj *pd, int mode);
int ADXPD_GetStat(AdxPdObj *pd);
int ADXPD_EntryMono(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obuf_l, short *obuf_r);
int ADXPD_EntrySte(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obuf_l, short *obuf_r);
int ADXPD_EntryPl2(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obuf_l, short *obuf_r);
void ADXPD_Start(AdxPdObj *pd);
void ADXPD_Stop(AdxPdObj *pd);
void ADXPD_Reset(AdxPdObj *pd);
int ADXPD_GetNumBlk(AdxPdObj *pd);
void ADXPD_ExecHndl(AdxPdObj *pd);
void ADXPD_ExecServer(void);

#ifdef __cplusplus
}
#endif

#endif
