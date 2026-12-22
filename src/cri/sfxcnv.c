/* CRI SFX conversion: checks a conversion format and, per composition kind, builds the lookup table the
 * conversion reads. */
#include "dw4/cri/sfx.h"

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo);

void sfxcnv_MakeZTbl(SfxHn *hn, SfxFrame *frm);
void SFXCNV_MakeCcirFromY(unsigned char *t);
void sfxcnv_MakeCcirTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlpLumiTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlp3110Tbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeAlp3Tbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeColAdjTbl(SfxHn *hn, SfxFrame *frm);
void sfxcnv_MakeYuv422ColAdjTbl(SfxHn *hn, SfxFrame *frm);
int sfxcnv_IsNeedUpdateTbl(SfxHn *hn, unsigned int compo);

int sfxcnv_IsCnvUpHalf(SfxHn *hn) {
    switch (hn->compo) {
    case 4097:
        return 0;
    case 33:
    case 257:
        return 1;
    case 17:
    case 49:
    case 65:
    case 81:
    case 97:
    case 113:
    case 241:
    case 273:
        break;
    default:
        SFXLIB_Error(0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
        break;
    }
    return 0;
}

int SFX_DecideTableAlph3(void *hn, int compo) {
    int frmcompo;

    if (compo == 81) {
        return 4;
    }
    if (compo == 97) {
        return 5;
    }
    frmcompo = SFX_GetFxType(hn);
    if (frmcompo == 81) {
        return 4;
    }
    if (frmcompo == 97) {
        return 5;
    }
    return 5;
}

void SFX_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo) {
    sfxcnv_MakeTable(hn, frm, compo);
}

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo)
{
    if (sfxcnv_IsNeedUpdateTbl(hn, compo) != 1)
        return;
    hn->tblPtn = compo;
    switch (compo) {
    case 11:
    case 13:
        sfxcnv_MakeZTbl(hn, frm);
        return;
    case 2:
        sfxcnv_MakeAlpLumiTbl(hn, frm);
        return;
    case 4:
        sfxcnv_MakeAlp3110Tbl(hn, frm);
        return;
    case 5:
        sfxcnv_MakeAlp3Tbl(hn, frm);
        return;
    case 21:
        sfxcnv_MakeColAdjTbl(hn, frm);
        return;
    case 22:
        sfxcnv_MakeYuv422ColAdjTbl(hn, frm);
        return;
    case 1:
        sfxcnv_MakeCcirTbl(hn, frm);
        return;
    case 0:
    case 100:
    default:
        SFXLIB_Error(hn, frm, "E201311: sfxcnv_MakeTable : compo is not support.");
        return;
    }
}

int sfxcnv_IsNeedUpdateTbl(SfxHn *hn, unsigned int compo)
{
    int ret = 1;
    if (hn->tblPtn == 100)
        return 0;
    if (hn->tblPtn == compo) {
        switch (compo) {
        case 2:
            if (SFXA_IsNeedUpdateLumiTbl(hn->ahn) == 1)
                break;
        case 1:
        case 4:
        case 5:
        case 21:
        case 22:
            ret = 0;
            break;
        case 0:
        case 3:
        case 6 ... 20:
        case 23 ... 100:
        default:
            break;
        }
    }
    return ret;
}

void sfxcnv_MakeZTbl(SfxHn *hn, SfxFrame *frm) {
    SFXZ_MakeCnvZTbl(hn->zhn, frm->fno, (unsigned int *)hn->tbl[0]);
}

void sfxcnv_MakeCcirTbl(SfxHn *hn, SfxFrame *frm) {
    SFXCNV_MakeCcirFromY((unsigned char *)hn->tbl[0]);
}

void SFXCNV_MakeCcirFromY(unsigned char *t) {
    int i;
    for (i = 0; i < 16; i++) {
        t[i] = 0;
    }
    for (i = 16; i < 236; i++) {
        t[i] = (unsigned int)((float)(i - 16) * 0.582f);
    }
    for (i = 236; i < 256; i++) {
        t[i] = 0x80;
    }
}

void sfxcnv_MakeAlpLumiTbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlpLumiTbl(hn->ahn, frm->fno, (CftEntry *)hn->tbl[0]);
}

void sfxcnv_MakeAlp3110Tbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlp3110Tbl(hn->ahn, frm->fno, (CftEntry *)hn->tbl[0]);
}

void sfxcnv_MakeAlp3Tbl(SfxHn *hn, SfxFrame *frm) {
    SFXA_MakeAlp3Tbl(hn->ahn, frm->fno, (CftEntry *)hn->tbl[0]);
}

void sfxcnv_MakeColAdjTbl(SfxHn *hn, SfxFrame *frm) {
    CFT_MakeArgb8888ColAdjTbl((void *)hn->tbl[0]);
}

void sfxcnv_MakeYuv422ColAdjTbl(SfxHn *hn, SfxFrame *frm) {
    CFT_MakeYcc422ColAdjTbl((void *)hn->tbl[0]);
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

int SFXINF_GetStmInf(SfxFrame *frm, char *tag)
{
    return 17;
}
