#ifndef DW4_GFX_PSX2BLENDEQUATION_H
#define DW4_GFX_PSX2BLENDEQUATION_H

/* One row of the PS2 blend-equation tables igPsx2VisualContext keeps: for a source blend function (the table
 * entry) and a destination blend function (the row), the GS ALPHA register's A, B, C and D selectors and its FIX
 * value, the arguments of p2SetBlendEquation. */
struct Psx2BlendEquation {
    int a;
    int b;
    int c;
    int d;
    int fix;
};
enum {
    BLEND_CS = 0, BLEND_CD = 1, BLEND_ZERO = 2,     /* a, b and d: the source colour, the destination's, none */
    BLEND_AS = 0, BLEND_AD = 1, BLEND_FIX = 2,      /* c: the source alpha, the destination's, fix (128 is 1) */
    NO_EQUATION = -1, FIX_IS_CONSTANT = -2,         /* fix */
    BLEND_FIX_ONE = 128                             /* fix: a factor of 1 */
};

#endif
