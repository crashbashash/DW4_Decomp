; Masks for the flags an instruction leaves behind. An upper instruction's flags are read four pairs after it.

; -- FSAND, the status flags: what holds for some component of the result, and the last division
#define STATUS_ZERO     0x001
#define STATUS_SIGN     0x002       /* below 0 */
#define STATUS_DIVIDE   0x030       /* division by 0, or 0 by 0 */

; -- FMAND, the MAC flags: a sign and a zero bit for each component
#define MAC_ZERO_W      0x01
#define MAC_ZERO_X      0x08
#define MAC_NOT_ABOVE_0_X 0x88      /* x is 0 or below */
#define MAC_NOT_ABOVE_0_XYZ 0xee    /* x, y or z is 0 or below */

; -- the clip flags: six bits for each CLIPw, a bit for each plane; the last CLIPw's are the lowest. FCGET gives two CLIPws'
#define LAST_1          0x00003f    /* any plane of the last vertex */
#define LAST_2          0x000fff
#define LAST_3          0x03ffff
#define FIRST_OF_3      0x03f000    /* any plane of the vertex three CLIPws ago */
#define FIRST_OF_2      0xfc0       /* of the one before the last, in what FCGET gives */

; FCAND: some of the last two or three vertices are beyond the plane: +x right, -x left, +y top, -y bottom, +z far, -z near
#define SOME_RIGHT_2    0x000041
#define SOME_LEFT_2     0x000082
#define SOME_TOP_2      0x000104
#define SOME_BOTTOM_2   0x000208
#define SOME_RIGHT_3    0x001041
#define SOME_LEFT_3     0x002082
#define SOME_TOP_3      0x004104
#define SOME_BOTTOM_3   0x008208
#define SOME_FAR_3      0x010410
#define SOME_NEAR_3     0x020820

; FCOR: all of them are. FCOR gives 1 when mask and flags together have every bit, so these are the masks above turned round.
#define ALL_RIGHT_2     0xffffbe
#define ALL_LEFT_2      0xffff7d
#define ALL_TOP_2       0xfffefb
#define ALL_BOTTOM_2    0xfffdf7
#define ALL_RIGHT_3     0xffefbe
#define ALL_LEFT_3      0xffdf7d
#define ALL_TOP_3       0xffbefb
#define ALL_BOTTOM_3    0xff7df7
#define ALL_FAR_3       0xfefbef
#define ALL_NEAR_3      0xfdf7df
; the last vertex alone: a sprite's two corners have the same depth
#define LAST_FAR        0xffffef
#define LAST_NEAR       0xffffdf
