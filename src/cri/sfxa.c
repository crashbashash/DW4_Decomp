/* CRI SFXA: the alpha part of an SFX handle: the limits of the luminance key and the levels of the three-level alpha, and the tables
 * CFT makes from them. */
#include "dw4/cri/sfx.h"
#include <string.h>

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[SFX_MAX_HN];
} SfxaLib;

/* an output picture */
typedef struct SfxaOutBuf {
    int addr;
    int width;
    int lines;
    int pitch;
} SfxaOutBuf;

static SfxaLib sfxa_lib = {0};

SfxaHn *sfxalp_SearchFreeHn(void);
void sfxalp_InitHn(SfxaHn *hn);
void sfxalp_InitLibWork(void);

void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

void sfxalp_InitLibWork(void) {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = SFX_MAX_HN;
}

void SFXA_Finish(void) {
}

SfxaHn *SFXA_Create(void) {
    SfxaHn *hn = sfxalp_SearchFreeHn();

    if (hn == 0) {
        return 0;
    }
    sfxalp_InitHn(hn);
    sfxa_lib.nhn++;
    hn->used = 1;
    return hn;
}

SfxaHn *sfxalp_SearchFreeHn(void) {
    int maxhn = sfxa_lib.maxhn;
    SfxaHn *tbl = sfxa_lib.hn;
    SfxaHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return hn;
        }
    }
    return 0;
}

/* The defaults: black is transparent up to a luminance of 31 and opaque from 100 on. The three layers of the three-level alpha
 * are transparent, half and fully opaque: 128 is full on the PS2. */
void sfxalp_InitHn(SfxaHn *hn) {
    unsigned char *alpha = hn->alpha;
    SfxaPrm *prm = &hn->prm;

    prm->mode = 0; /* MWSFD_LUMIKEY_BLACK */
    prm->lo = 31;
    prm->hi = 100;
    hn->changed = 1;
    alpha[0] = 0;
    alpha[1] = 64;
    alpha[2] = 128;
}

void SFXA_Destroy(SfxaHn *hn) {
    if (hn != 0) {
        hn->used = 0;
        sfxa_lib.nhn--;
    }
}

void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int fno, CftColTbl *table) {
    SfxaPrm *prm = &hn->prm;

    CFT_MakeArgb8888AlpLumiTbl(prm->mode, prm->lo, prm->hi, table);
    hn->changed = 0;
}

void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int fno, CftColTbl *table) {
    CFT_MakeArgb8888Alp3110Tbl(table, hn->alpha[0], hn->alpha[1], hn->alpha[2]);
}

void SFXA_MakeAlp3211Tbl(SfxaHn *hn, int fno, CftColTbl *table) {
    CFT_MakeArgb8888Alp3211Tbl(table, hn->alpha[0], hn->alpha[1], hn->alpha[2]);
}

int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn) {
    return hn->changed;
}

void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = mode;
    prm->lo = lo;
    prm->hi = hi;
    hn->changed = 1;
}

void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode) {
    SfxaPrm *prm = &hn->prm;

    *mode = prm->mode;
    *lo = prm->lo;
    *hi = prm->hi;
}

void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2) {
    unsigned char *alpha = hn->alpha;

    alpha[0] = alpha0;
    alpha[1] = alpha1;
    alpha[2] = alpha2;
}

void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2) {
    unsigned char *alpha = hn->alpha;

    *alpha0 = alpha[0];
    *alpha1 = alpha[1];
    *alpha2 = alpha[2];
}

void SFX_SetClipping(SfxFrame *frm, int left, int top, int right, int bottom) {
    frm->width = right;
    frm->height = bottom;
    sfx_ClipFrame(frm, left, top);
}

/* For a picture upside down: begins at the last line and goes back. */
void SFX_SetBottomUpBuf(SfxaOutBuf *buf) {
    int pitch = buf->pitch;

    buf->pitch = -pitch;
    buf->addr += pitch * (buf->lines - 1);
}

void SFX_SetBottomUpPlnBuf(SfxaOutBuf *buf) {
    int pitch = buf->pitch;

    buf->pitch = -pitch;
    buf->addr += pitch * (buf->lines - 1);
}
