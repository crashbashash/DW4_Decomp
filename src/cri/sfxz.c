/* CRI SFXZ: the Z part of an SFX handle. The lower half of a Z movie's frames is a depth: a table takes its luminance to a Z value
 * between the nearest and the farthest of that frame, which the movie's tags give, for a Z buffer cut at the application's clip
 * range. */
#include "dw4/cri/sfx.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/sj.h"

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[SFX_MAX_HN];
} SfxZLib;

static SfxZLib sfxz_work = {0};

void sfxzmv_InitLibWork(void);
SfxZHn *sfxzmv_SearchFreeHn(void);
void sfxzmv_InitHn(SfxZHn *zhn);
void sfxzmv_SetTagGrp(SfxZHn *zhn);
void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size);
void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);
void sfxzmv_MakeCnvZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *buf);
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, short *dst);
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst);
int sfxzmv_IsOkZclip(float zmin, float zmax);
void SFXZ_SetZbufType(int value);
int SFXZ_GetZbufType(void);
void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf);
void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf);
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf);
CftZFmt sfxcnv_CnvZbitToCft(int zbit);

void SFXZ_Init(void) {
    sfxzmv_InitLibWork();
}

void sfxzmv_InitLibWork(void) {
    memset(&sfxz_work, 0, sizeof(sfxz_work));
    sfxz_work.maxhn = SFX_MAX_HN;
    SFXZ_SetZbufType(0);
}

void SFXZ_Finish(void)
{
}

SfxZHn *SFXZ_Create(void) {
    SfxZHn *zhn = sfxzmv_SearchFreeHn();
    if (zhn == 0) {
        return 0;
    }
    sfxzmv_InitHn(zhn);
    sfxz_work.nhn++;
    zhn->used = 1;
    return zhn;
}

SfxZHn *sfxzmv_SearchFreeHn(void) {
    int maxhn = sfxz_work.maxhn;
    SfxZHn *tbl = sfxz_work.hn;
    SfxZHn *zhn;
    int i;

    for (i = 0; i < maxhn; i++) {
        zhn = &tbl[i];
        if (zhn->used == 0) {
            return zhn;
        }
    }
    return 0;
}

void sfxzmv_InitHn(SfxZHn *zhn) {
    zhn->zmin = 0;
    zhn->zmax = 0;
    zhn->cbfn = 0;
    zhn->cbarg = 0;
    zhn->zbit = 0;
}

void SFXZ_Destroy(SfxZHn *zhn) {
    if (zhn != 0) {
        zhn->used = 0;
        sfxz_work.nhn--;
    }
}

void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size) {
    SfxChunk *info = &zhn->info;
    info->valid = 1;
    info->data = data;
    info->size = size;
    sfxzmv_SetTagGrp(zhn);
}

void sfxzmv_SetTagGrp(SfxZHn *zhn) {
    SfxChunk *hdr = &zhn->hdr;
    SfxChunk *vfrm = &zhn->vfrm;
    SfxChunk *info = &zhn->info;
    SjChunk in;
    SjChunk out;
    if (info->data == 0) {
        hdr->size = 0;
        hdr->valid = 1;
        hdr->data = 0;
        vfrm->valid = 1;
        vfrm->data = 0;
        vfrm->size = 0;
        return;
    }
    in.data = info->data;
    in.len = info->size;
    SJ_SearchTag(&in, "ZMHDR", "SFXINFE", &out);
    hdr->data = out.data;
    hdr->size = out.len;
    hdr->valid = 1;
    SJ_SearchTag(&in, "ZMVFRM", "SFXINFE", &out);
    vfrm->valid = 1;
    vfrm->data = out.data;
    vfrm->size = out.len;
}

void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size) {
    SfxChunk *info = &zhn->info;
    char *tag;
    int len;
    if (info->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    tag = info->data;
    len = info->size;
    *size = len;
    *data = tag;
}

/* sfxzmv_GetZfrmInf(zhn, tag, endtag, &data, &size): the part between two tags of the tag ZMVFRM, or 0 and 0 without it.
 * Assembly: no C compiles to these bytes under ee-gcc 2.96; this build was made by a later tool chain. */
__asm__(
    "\t.section .text.sfxzmv_GetZfrmInf,\"ax\",@progbits\n"
    "\t.align 3\n"
    "\t.globl sfxzmv_GetZfrmInf\n"
    "\t.ent sfxzmv_GetZfrmInf\n"
    "sfxzmv_GetZfrmInf:\n"
    "\t.frame $sp, 64, $31\n"
    "\t.mask 0x80030000, -16\n"
    "\t.set noreorder\n"
    "\taddiu $sp, $sp, -64\n"
    "\taddiu $4, $4, 40\n"             /* a0: vfrm = &zhn->vfrm */
    "\tsd $16, 32($sp)\n"
    "\tmove $16, $7\n"                 /* s0: data */
    "\tsd $17, 40($sp)\n"
    "\tmove $17, $8\n"                 /* s1: size */
    "\tsd $31, 48($sp)\n"
    "\tli $3, 1\n"
    "\tlw $2, 0($4)\n"                 /* vfrm->valid */
    "\tbnel $2, $3, .Lno_chunk\n"
    "\tsw $0, 0($16)\n"                /* *data = 0 */
    "\tlw $3, 4($4)\n"                 /* vfrm->data */
    "\tbnel $3, $0, .Lsearch\n"
    "\tlw $2, 8($4)\n"                 /* vfrm->size */
    "\tsw $0, 0($16)\n"                /* *data = 0 */
    ".Lno_chunk:\n"
    "\tb .Ldone\n"
    "\tsw $0, 0($17)\n"                /* *size = 0 */
    "\tnop\n"
    ".Lsearch:\n"
    "\tmove $4, $sp\n"                 /* &in */
    "\taddiu $7, $sp, 16\n"            /* &out */
    "\tsw $3, 0($sp)\n"                /* in.data */
    "\tjal SJ_SearchTag\n"
    "\tsw $2, 4($sp)\n"                /* in.len */
    "\tlw $3, 16($sp)\n"
    "\tlw $2, 20($sp)\n"
    "\tsw $3, 0($16)\n"                /* *data = out.data */
    "\tsw $2, 0($17)\n"                /* *size = out.len */
    ".Ldone:\n"
    "\tld $16, 32($sp)\n"
    "\tld $17, 40($sp)\n"
    "\tld $31, 48($sp)\n"
    "\tjr $31\n"
    "\taddiu $sp, $sp, 64\n"
    "\t.set reorder\n"
    "\t.end sfxzmv_GetZfrmInf\n"
    "\t.previous\n");

/* The nearest and the farthest Z of a frame. ZMFSIZE is the length of a line of ZMFDATA, which has one for each frame.
 * A bug of the original: *zfar is not set when ZMFDATA is missing. */
void SFXZ_GetZfrmRange(SfxZHn *zhn, int fno, int *znear, int *zfar) {
    char *text;
    int len;
    long long lineSize;
    long long frameNo, nearest, farthest;
    char *lines;
    sfxzmv_GetZfrmInf(zhn, "ZMFSIZE", "SFXINFE", &text, &len);
    if (text == 0) {
        *znear = 0;
        *zfar = 0x7FFFFFFF;
        return;
    }
    sscanf(text, "%lx", &lineSize);
    sfxzmv_GetZfrmInf(zhn, "ZMFDATA", "SFXINFE", &text, &len);
    lines = text;
    if (lines == 0) {
        *znear = 0x7FFFFFFF;
        return;
    }
    sscanf(lines + (int)(lineSize * fno), "%lx %lx %lx", &frameNo, &nearest, &farthest);
    *znear = nearest;
    *zfar = farthest;
}

void sfxzmv_MakeOrgZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZ32Tbl(zhn, lo, hi, tbl);
}

/* Z by luminance: 0 up to 8, then from lo at 16 to hi at 224, and the farthest from 240 on. */
void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl)
{
    int i;
    if (hi == (int)0x80000000)
        hi = 0x7FFFFFFF;
    if (lo == (int)0x80000000)
        lo = 0x7FFFFFFF;
    for (i = 0; i < 9; i++)
        tbl[i] = 0;
    for (i = 9; i < 17; i++)
        tbl[i] = lo;
    if (lo == hi) {
        for (i = 17; i < 224; i++)
            tbl[i] = lo;
    } else {
        for (i = 17; i < 224; i++)
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
    }
    for (i = 224; i < 240; i++)
        tbl[i] = hi;
    for (i = 240; i < 256; i++)
        tbl[i] = 0x7FFFFFFF;
}

void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int fno, unsigned int *buf) {
    int znear;
    int zfar;
    SFXZ_GetZfrmRange(zhn, fno, &znear, &zfar);
    sfxzmv_MakeCnvZTbl(zhn, znear, zfar, buf);
}

/* Fills buf with the table that turns a luminance (0 to 255) into a value of the Z buffer, for a frame whose depths reach from
 * lo to hi: first the 31-bit depths, into the 256 entries behind the table, then from those the buffer's form, 16 or 32 bits.
 * The application can do the second step itself (cbfn). */
void sfxzmv_MakeCnvZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *buf) {
    unsigned int *tbl = buf + 256; /* the depths */
    SfxZCbFn cbfn;
    memset(buf, 0, 256 * sizeof(int));
    sfxzmv_MakeOrgZTbl(zhn, lo, hi, tbl);
    cbfn = zhn->cbfn;
    if (cbfn == 0) {
        if (zhn->zbit == 16) {
            sfxzmv_MakeZ16TblFromOrgZ32(zhn, tbl, (short *)buf);
            return;
        }
        sfxzmv_MakeZ32TblFromOrgZ32(zhn, tbl, buf);
        return;
    }
    cbfn(tbl, buf, zhn->zmin, zhn->zmax);
}

/* The table for a 16-bit Z buffer; there is only the one with the depth itself, not the reciprocal. */
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, short *dst) {
    int i;
    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = src[i] >> (31 - 16); /* the depths have 31 bits */
        }
    } else {
        SFXLIB_Error(0, 0, "E405241: sfxzmv_MakeZ16TblFromOrgZ32() is not support yet.");
    }
}

/* The table for a 32-bit Z buffer from the 31-bit depths in src. Buffer type 1: the depth itself, with one more bit. Else a
 * 24-bit reciprocal, which is what a perspective Z buffer holds: 0xFFFFFF for a depth of 1, so that near is large; the depth is
 * scaled so that the farthest value (0x7FFFFF80, the largest a float has below 2 to the 31) is the clip range's zmax. */
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst)
{
    float scale = zhn->zmax;
    int i;
    unsigned int v;
    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++)
            dst[i] = (src[i] & 0x7FFFFF80) * 2;
        return;
    }
    for (i = 0; i < 256; i++) {
        if (src[i] == 0) /* no division by 0 */
            src[i] = 1;
        v = src[i];
        dst[i] = 16777215.0f / (scale * v / 2147483520.0f); /* 0xFFFFFF, 0x7FFFFF80 */
    }
}

void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax) {
    if (sfxzmv_IsOkZclip(zmin, zmax) != 1) {
        SFXLIB_Error(0, 0, "E201314: SFXZ_SetZclip : zclip is invalid.");
    }
    zhn->zmin = zmin;
    zhn->zmax = zmax;
}

/* Whether the clip range is valid: the farthest lies behind the nearest. The second test changes nothing, since it is true only
 * when the first is. The GameCube's library asks whether zmin is below -14 (re4 decompilation); that was probably meant. */
int sfxzmv_IsOkZclip(float zmin, float zmax) {
    int ok;
    ok = 1;
    if (zmax <= zmin) {
        ok = 0;
    }
    if ((zmax - zmin) < -14.0f) {
        ok = 0;
    }
    return ok;
}

void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax) {
    *zmin = zhn->zmin;
    *zmax = zhn->zmax;
}

/* Whether the application has set a clip range; both ends are 0 before. */
int SFXZ_IsSetZclip(SfxZHn *zhn) {
    float zmin = zhn->zmin;
    float zmax = zhn->zmax;
    int set = 1;
    if (zmin == 0.0f && zmax == 0.0f) {
        set = 0;
    }
    return set;
}

void SFXZ_SetZbufType(int value) {
    sfxz_work.zbufType = value;
}

int SFXZ_GetZbufType(void) {
    return sfxz_work.zbufType;
}

void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int zbuf) {
    SFX_SetZbit(hn, 16);
    sfxcnv_CnvFrmZcmn(hn, frm, 16, zbuf);
}

void SFX_CnvFrmZ24(SfxHn *hn, SfxFrame *frm, int zbuf) {
    SFX_SetZbit(hn, 24);
    sfxcnv_CnvFrmZcmn(hn, frm, 24, zbuf);
}

void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int zbuf) {
    SFX_SetZbit(hn, 32);
    sfxcnv_CnvFrmZcmn(hn, frm, 32, zbuf);
}

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf) {
    if (hn->compo == SFX_COMPO_AUTO) {
        hn->compo = SFXINF_GetStmInf(frm, "COMPO");
    }
    if (SFXZ_IsSetZclip(hn->zhn) != 1) {
        SFXLIB_Error(hn, frm, "E201315: sfxcnv_CnvFrmZcmn : zclip is not set.");
        return;
    }
    switch (frm->frmfmt) {
    case SFX_FRMFMT_PLN_YCC420:
        sfxcnv_CnvFrmYcc420plnToZ(hn, frm, zbit, zbuf);
        return;
    case SFX_FRMFMT_MB_ARGB8888:
        sfxcnv_CnvFrmArgb8888mbToZ(hn, frm, zbit, zbuf);
        return;
    case SFX_FRMFMT_MB_YCC420:
    default:
        SFXLIB_Error(hn, frm, "E201191: SFX_CnvFrmZcmn : frmfmt is not support.");
        return;
    }
}

void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf) {
    SfxPlane *py = &frm->plane[0];
    SfxPlane *pu = &frm->plane[1];
    SfxPlane *pv = &frm->plane[2];
    CftYccPln src;
    CftImage dst;
    int pitch;
    int height;
    int ofs;

    src.rsv = 0;
    ofs = py->pitch * py->height / 2;
    src.y = (char *)py->addr + ofs;
    src.u = (char *)pu->addr + ofs / 2;
    src.v = (char *)pv->addr + ofs / 2;
    src.ypitch = py->pitch;
    src.upitch = pu->pitch;
    src.vpitch = pv->pitch;
    if (hn->width == 0)
        pitch = py->pitch;
    else
        pitch = hn->width;
    if (hn->height == 0)
        height = py->height / 2;
    else
        height = hn->height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)zbuf;
    dst.stride = pitch;
    dst.lines = height;
    dst.width = py->pitch;
    dst.height = py->height / 2;
    switch (zbit) {
    case 16:
        SFX_MakeTable(hn, frm, SFX_TBL_Z16);
        CFT_Ycc420plnToZ16(&src, &dst, hn->tbl[0]);
        break;
    case 32:
        SFX_MakeTable(hn, frm, SFX_TBL_Z32);
        CFT_Ycc420plnToZ32(&src, &dst, hn->tbl[0]);
        break;
    }
}

/* Writes the lower half of an ARGB8888 frame, whose luminance is a depth, into the Z buffer at zbuf, 16 or 32 bits deep. Without
 * a size of its own (width and height 0) the output is as large as the picture. A 16-bit buffer is not made from this format:
 * nothing happens. */
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int zbuf) {
    SfxPlane *pln = &frm->plane[0];
    int width = hn->width;
    int height = hn->height;
    CftArgb8888mb src;
    CftImage dst;
    int pitch;
    int lines;

    src.addr = pln->addr;
    src.pitch = pln->pitch;
    src.height = pln->height;
    src.mbPitch = 64; /* 16 pixels of 4 bytes */
    if (width == 0)
        pitch = pln->pitch;
    else
        pitch = width;
    if (height == 0)
        lines = pln->height / 2; /* the lower half only */
    else
        lines = height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)zbuf;
    dst.stride = pitch;
    dst.lines = lines;
    dst.width = pln->pitch;
    dst.height = pln->height / 2;
    switch (zbit) {
    case 16:
        break;
    case 32:
        SFX_MakeTable(hn, frm, SFX_TBL_Z32);
        CFT_Argb8888mbToZ32(&src, &dst, hn->tbl[0]);
        break;
    }
}

/* The bits of a Z buffer's entry as CFT's format. */
CftZFmt sfxcnv_CnvZbitToCft(int zbit) {
    CftZFmt zfmt;
    switch ((unsigned int)zbit) {
    case 16: zfmt = CFT_ZFMT_Z16; break;
    case 24: zfmt = CFT_ZFMT_Z24; break;
    case 32: zfmt = CFT_ZFMT_Z32; break;
    case 8: /* matching construct: named besides (natural: 12 words differ) */
    default:
        SFXLIB_Error(0, 0, "E201313: sfxcnv_CnvZbitToCft : zbit is invalid.");
        zfmt = CFT_ZFMT_NONE;
        break;
    }
    return zfmt;
}

void *SFX_SetZbit(void *sfx, int zbit) {
    SfxHn *hn = sfx;
    SfxZHn *zhn = hn->zhn;
    zhn->zbit = zbit;
    return zhn;
}

int SFX_GetZbit(SfxHn *hn) {
    return hn->zhn->zbit;
}
