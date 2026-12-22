#ifndef DW4_P2_P2VIF_H
#define DW4_P2_P2VIF_H

/* STMASK patterns, two bits for each component of four vectors: write the element, take the row register or
 * keep what is there. */
enum {
    P2_VIF_MASK_W_ROW = 0x40404040,
    P2_VIF_MASK_KEEP_Y = 0x0C0C0C0C,
    P2_VIF_MASK_KEEP_XY = 0x0F0F0F0F,
    P2_VIF_MASK_KEEP_ZW = 0xF0F0F0F0,
    P2_VIF_MASK_KEEP_XZW = 0xF3F3F3F3,
    P2_VIF_MASK_KEEP_YZW = 0xFCFCFCFC,
    P2_VIF_MASK_KEEP_FIRST = 0x000000FF /* the whole of the first vector */
};

#ifdef __cplusplus
extern "C" {
#endif

/* STMOD: what an UNPACK writes, the elements alone or the row registers added to them. */
enum {
    P2_VIF_MODE_NORMAL = 0,
    P2_VIF_MODE_OFFSET = 1
};

/* The mode of the last STMOD. */
int p2GetVifMode(void);
float p2GetVifRowScale(void);
void p2InitVifRegisters(void);
void p2SetVifMode(int mode);
void p2SetVifRowScale(float scale);

#ifdef __cplusplus
}
#endif

#endif
