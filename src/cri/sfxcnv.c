/* CRI SFX: makes the table a conversion needs (SFX_TBL_*), unless the handle has it already. */
#include "dw4/cri/sfx.h"

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int ptn);

void sfxcnv_MakeZTbl(SfxHn *hn, SfxFrame *frm);
void SFXCNV_MakeCcirFromY(unsigned char *t);
void sfxcnv_MakeCcirTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlpLumiTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlp3110Tbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlp3211Tbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxHn *hn, SfxFrame *frm);
int sfxcnv_IsNeedUpdateTbl(SfxHn *hn, unsigned int ptn);

/* Whether only the upper half of the frames is shown. */
int sfxcnv_IsCnvUpHalf(SfxHn *hn) {
    switch (hn->compo) {
    case SFX_COMPO_1001:
        return 0;
    case SFX_COMPO_ALPHFULL:
    case SFX_COMPO_Z:
        return 1;
    case SFX_COMPO_OPAQ:
    case SFX_COMPO_ALPHLUMI:
    case SFX_COMPO_ALPH3:
    case SFX_COMPO_ALPH3_110:
    case SFX_COMPO_ALPH3_211:
    case SFX_COMPO_71:
    case SFX_COMPO_F1:
    case SFX_COMPO_111:
        break;
    default:
        SFXLIB_Error(0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
        break;
    }
    return 0;
}

/* The table for a three-level alpha: as the mode says, or else the movie's header. */
int SFX_DecideTableAlph3(SfxHn *hn, int compo) {
    int fxtype;

    if (compo == SFX_COMPO_ALPH3_110) {
        return SFX_TBL_ALPH3_110;
    }
    if (compo == SFX_COMPO_ALPH3_211) {
        return SFX_TBL_ALPH3_211;
    }
    fxtype = SFX_GetFxType(hn);
    if (fxtype == SFX_COMPO_ALPH3_110) {
        return SFX_TBL_ALPH3_110;
    }
    if (fxtype == SFX_COMPO_ALPH3_211) {
        return SFX_TBL_ALPH3_211;
    }
    return SFX_TBL_ALPH3_211;
}

void SFX_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int ptn) {
    sfxcnv_MakeTable(hn, frm, ptn);
}

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int ptn)
{
    if (sfxcnv_IsNeedUpdateTbl(hn, ptn) != 1)
        return;
    hn->tblPtn = ptn;
    switch (ptn) {
    case SFX_TBL_Z16:
    case SFX_TBL_Z32:
        sfxcnv_MakeZTbl(hn, frm);
        return;
    case SFX_TBL_ALPHLUMI:
        sfxcnv_MakeAlpLumiTbl(hn, frm);
        return;
    case SFX_TBL_ALPH3_110:
        sfxcnv_MakeAlp3110Tbl(hn, frm);
        return;
    case SFX_TBL_ALPH3_211:
        sfxcnv_MakeAlp3211Tbl(hn, frm);
        return;
    case SFX_TBL_COLADJ_ARGB8888:
        sfxcnv_MakeColAdjTbl(hn, frm);
        return;
    case SFX_TBL_COLADJ_YCC422:
        sfxcnv_MakeYuv422ColAdjTbl(hn, frm);
        return;
    case SFX_TBL_CCIR:
        sfxcnv_MakeCcirTbl(hn, frm);
        return;
    case SFX_TBL_NONE:
    case SFX_TBL_USER:
    default:
        SFXLIB_Error(hn, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}

/* Whether table ptn (SFX_TBL_*) has to be made before a conversion: not when it is the one the handle holds, except the
 * luminance key's after a change of its limits, and the depth tables, which are another for each frame. The application's own
 * table is never made. */
int sfxcnv_IsNeedUpdateTbl(SfxHn *hn, unsigned int ptn)
{
    int ret = 1;
    if (hn->tblPtn == SFX_TBL_USER)
        return 0;
    if (hn->tblPtn == ptn) {
        switch (ptn) {
        case SFX_TBL_ALPHLUMI:
            if (SFXA_IsNeedUpdateLumiTbl(hn->ahn) == 1)
                break;
        case SFX_TBL_CCIR:
        case SFX_TBL_ALPH3_110:
        case SFX_TBL_ALPH3_211:
        case SFX_TBL_COLADJ_ARGB8888:
        case SFX_TBL_COLADJ_YCC422:
            ret = 0;
            break;
        case SFX_TBL_NONE:
        /* matching construct: the numbers without a table, up to SFX_TBL_USER (natural: no jump table, 13 words more) */
        case 3:
        case 6 ... 20:
        case 23 ... SFX_TBL_USER:
        default:
            break;
        }
    }
    return ret;
}

void sfxcnv_MakeZTbl(SfxHn *hn, SfxFrame *frm) {
    SFXZ_MakeCnvZTbl(hn->zhn, frm->fno, hn->tbl[0]);
}

void sfxcnv_MakeCcirTbl(SfxHn *hn, SfxFrame *frm) {
    SFXCNV_MakeCcirFromY(hn->tbl[0]);
}

/* An alpha (0 to 128) for each luminance: black is 16 and below, white 236 and above, as in the video standards. */
void SFXCNV_MakeCcirFromY(unsigned char *alpha) {
    int i;
    for (i = 0; i < 16; i++) {
        alpha[i] = 0;
    }
    for (i = 16; i < 236; i++) {
        alpha[i] = (unsigned int)((float)(i - 16) * 0.582f); /* 128 / 220 */
    }
    for (i = 236; i < 256; i++) {
        alpha[i] = 0x80; /* opaque on the PS2 */
    }
}

void sfxcnv_MakeAlpLumiTbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlpLumiTbl(hn->ahn, frm->fno, hn->tbl[0]);
}

/* The colour tables of the movies whose luminance holds three levels of alpha, for the encoder's two ways to divide it up
 * (3_110 and 3_211); the levels are the handle's (SFX_SetAlp3Prm). */
void sfxcnv_MakeAlp3110Tbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlp3110Tbl(hn->ahn, frm->fno, hn->tbl[0]);
}

void sfxcnv_MakeAlp3211Tbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlp3211Tbl(hn->ahn, frm->fno, hn->tbl[0]);
}

void sfxcnv_MakeColAdjTbl(SfxHn *hn, SfxFrame *frm) {
    CFT_MakeArgb8888ColAdjTbl(hn->tbl[0]);
}

void sfxcnv_MakeYuv422ColAdjTbl(SfxHn *hn, SfxFrame *frm) {
    CFT_MakeYcc422ColAdjTbl(hn->tbl[0]);
}

void SFX_MakeTblZ16(SfxHn *hn, SfxFrame *frm) {
    if (SFXZ_IsSetZclip(hn->zhn) != 1) {
        SFXLIB_Error(hn, frm, "E202282: SFX_MakeTblZ16 : zclip is not set.");
        return;
    }
    SFX_SetZbit(hn, 16);
    sfxcnv_MakeZTbl(hn, frm);
}

void SFX_MakeTblZ32(SfxHn *hn, SfxFrame *frm) {
    if (SFXZ_IsSetZclip(hn->zhn) != 1) {
        SFXLIB_Error(hn, frm, "E202281: SFX_MakeTblZ32 : zclip is not set.");
        return;
    }
    SFX_SetZbit(hn, 32);
    sfxcnv_MakeZTbl(hn, frm);
}

/* The composition mode the movie's tags ask for: not read in this build. */
int SFXINF_GetStmInf(SfxFrame *frm, char *tag)
{
    return SFX_COMPO_OPAQ;
}
