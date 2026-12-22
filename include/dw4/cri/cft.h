/* CRI CFT: the conversions of picture formats SFX is built on: YCC with a table to RGB, macroblocks to a Z buffer. Most of them are
 * empty in this build. */
#ifndef DW4_CRI_CFT_H
#define DW4_CRI_CFT_H

/* What one value of Y, Cb or Cr adds to a pixel, in 1/64. */
typedef struct CftEntry {
    short r;
    short g;
    short b;
    short a;
} CftEntry;

/* A conversion table from YCC to ARGB8888: the pixel is y[Y] + cb[Cb] + cr[Cr]. */
typedef struct CftColTbl {
    CftEntry y[256];
    CftEntry cb[256];
    CftEntry cr[256];
} CftColTbl;

/* The Z buffer formats of the Z conversions. */
typedef enum CftZFmt {
    CFT_ZFMT_NONE = 0,
    CFT_ZFMT_Z16 = 1,
    CFT_ZFMT_Z24 = 2,
    CFT_ZFMT_Z32 = 3
} CftZFmt;

/* The destination image of a conversion: its format, buffer, stride and size. */
typedef struct CftImage {
    CftZFmt zfmt;
    int *base;
    int stride;         /* pixels from line to line */
    int lines;          /* its height; not read */
    int width;          /* the pixels to convert */
    int height;
} CftImage;

/* A frame in ARGB8888 macroblocks, column by column. */
typedef struct CftArgb8888mb {
    int addr;
    int pitch;
    int height;
    int mbPitch;        /* bytes of a line in a macroblock */
    int pad16[4];
} CftArgb8888mb;

/* A planar YCC 4:2:0 source of the conversions: the three plane addresses and their pitches. */
typedef struct CftYccPln {
    char *y;
    char *u;
    char *v;
    int ypitch;
    int upitch;
    int vpitch;
    void *rsv;          /* 0 */
} CftYccPln;

void CFT_SetFunctionName(char *name);
char *CFT_GetFunctionName(void);
void CFT_SetOptimizeSpeed(int sw);
int CFT_GetOptimizeSpeed(void);
void CFT_Init(void);
void CFT_Finish(void);
void CFT_SetMaxAlpha(int max);
int CFT_GetMaxAlpha(void);
void CFT_Ycc420plnToArgb8888Init(void);
void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table);
void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table);
void CFT_Argb8888mbToZ32(CftArgb8888mb *src, CftImage *img, int *table);
void CFT_MakeArgb8888ColAdjTbl(void *dst);
void CFT_MakeYcc422ColAdjTbl(void *dst);
void CFT_MakeArgb8888AlpLumiTbl(int mode, int lo, int hi, CftColTbl *t);
void CFT_MakeArgb8888Alp3110Tbl(CftColTbl *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);
void CFT_MakeArgb8888Alp3211Tbl(CftColTbl *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

#endif
