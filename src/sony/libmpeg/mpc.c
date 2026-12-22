/* mpc.c - macroblock decoding (libmpeg.a mpc.o): slices, macroblock modes, motion vectors, motion compensation, and the
 * bit reader on the image processing unit. Sony adapted slices, modes and vectors from mpeg2decode 1.2 (getpic.c and
 * motion.c of the MPEG Software Simulation Group, 1996), which the names follow; section numbers are those of the
 * MPEG-2 standard, ISO/IEC 13818-2. */
#include "dw4/sony/asm_line.h"
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"

/* VDEC tables */
#define VDEC_MBAI 0
#define VDEC_MB_TYPE 1
#define VDEC_MOTION_CODE 2
#define VDEC_DMVECTOR 3

/* macroblock_type */
#define MACROBLOCK_INTRA 1
#define MACROBLOCK_PATTERN 2
#define MACROBLOCK_MOTION_BACKWARD 4
#define MACROBLOCK_MOTION_FORWARD 8
#define MACROBLOCK_QUANT 0x10

/* frame_motion_type and field_motion_type */
#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8 2
#define MC_DMV 3

/* mv_format */
#define MV_FIELD 0
#define MV_FRAME 1

/* what the VDEC table of address increments gives beside 1 to 33 */
#define MBAI_STUFFING 34
#define MBAI_ESCAPE 35
#define MBAI_ESCAPE_STEP 33
/* MPEG-1's stuffing code and its length in bits. MPEG-2 has none, but one in an MPEG-2 stream is skipped too. */
#define MPEG1_STUFFING_CODE 15
#define MPEG1_STUFFING_BITS 11
/* so many zero bits begin every start code and nothing else */
#define START_CODE_ZEROS 23

/* the lengths of two fixed-length fields */
#define MOTION_TYPE_BITS 2
#define QUANTISER_SCALE_BITS 5

/* where an IPU command holds its number, a BDEC its flags (intra, clear the DC predictors, field DCT) and the quantiser
 * scale, and a VDEC its table */
#define IPU_CMD_NUMBER_SHIFT 28
#define IPU_BDEC_INTRA_SHIFT 27
#define IPU_BDEC_DC_RESET_SHIFT 26
#define IPU_BDEC_DCT_TYPE_SHIFT 25
#define IPU_BDEC_QUANTISER_SHIFT 16
#define IPU_VDEC_TABLE_SHIFT 26
/* IPU_BP's bit position within a 32-bit word */
#define IPU_BP_BIT_IN_WORD 0x1f

/* polls of a busy IPU before the program is asked for more of the stream */
#define POLLS_PER_NODATA 5000

/* slice_start_code runs over these */
#define SLICE_START_CODE_MIN 0x101
#define SLICE_START_CODE_MAX 0x1af

/* _slice0's answers */
enum {
    SLICE_PICTURE_DONE,
    SLICE_RESYNC, /* an error: go on at the next slice */
    SLICE_GIVE_UP, /* an error: go on at the next picture */
    SLICE_ENDED, /* before the picture's last macroblock */
    SLICE_ABORTED
};

void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                 int motion_vertical_field_select[2][2], int dmvector[2]);
void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows, int x,
              int y, int mvx, int mvy, int fieldMode, int average);
void _doMC(_sceMpegDecoder *dec, int buffer);
int _waitBdec(_sceMpegDecoder *dec);
int _ipuVdec(_sceMpegDecoder *dec, int table);
void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector);
void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy);

/* The motion-compensation kernels, Sony's assembly (LINE: asm_line.h). _rix_ builds the 16 x 16 luma block and _ri0_
 * the two 8 x 8 chroma blocks. The three digits are flags: average with the prediction already there, half a sample
 * to the right, half a sample down. */
static void _rix_000(_sceMpegMcFetch *fetch);
static void _ri0_000(_sceMpegMcFetch *fetch);
static void _rix_001(_sceMpegMcFetch *fetch);
static void _ri0_001(_sceMpegMcFetch *fetch);
static void _rix_010(_sceMpegMcFetch *fetch);
static void _ri0_010(_sceMpegMcFetch *fetch);
static void _rix_011(_sceMpegMcFetch *fetch);
static void _ri0_011(_sceMpegMcFetch *fetch);
static void _rix_100(_sceMpegMcFetch *fetch);
static void _ri0_100(_sceMpegMcFetch *fetch);
static void _rix_101(_sceMpegMcFetch *fetch);
static void _ri0_101(_sceMpegMcFetch *fetch);
static void _rix_110(_sceMpegMcFetch *fetch);
static void _ri0_110(_sceMpegMcFetch *fetch);
static void _rix_111(_sceMpegMcFetch *fetch);
static void _ri0_111(_sceMpegMcFetch *fetch);
static void _copyAddRefImage(unsigned char *dst, short *pred, short *coeffs);
static void _copyRefImage(unsigned char *dst, short *src);

/* by those flags as a number */
static _sceMpegMcKernel _rix[8] = {_rix_000, _rix_001, _rix_010, _rix_011, _rix_100, _rix_101, _rix_110, _rix_111};
static _sceMpegMcKernel _ri0[8] = {_ri0_000, _ri0_001, _ri0_010, _ri0_011, _ri0_100, _ri0_101, _ri0_110, _ri0_111};

/* Whether an IPU command leaves the cached bits stale, by command number */
static int _invalidatesBits[10] = {
    1, /* BCLR */
    1, /* IDEC */
    0, /* BDEC */
    0, /* VDEC */
    0, /* FDEC */
    1, /* SETIQ */
    1, /* SETVQ */
    1, /* CSC */
    1, /* PACK */
    1, /* SETTH */
};

/* Stops the IPU's DMA channels and resets it when the stream is aborted. */
#define ABORT_IPU()                                         \
    {                                                       \
        int intr = DIntr();                                 \
        D_ENABLEW = D_ENABLER | D_ENABLE_CPND;              \
        D4_CHCR = 0;                                        \
        D3_CHCR = 0;                                        \
        D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;             \
        if (intr) {                                         \
            EIntr();                                        \
        }                                                   \
        D3_QWC = 0;                                         \
        D4_QWC = 0;                                         \
        IPU_CTRL = IPU_CTRL_RST;                            \
    }

/* Waits for the IPU to finish a command, feeding the stream every so often. */
#define IPU_WAIT(dec)                                                                    \
    {                                                                                    \
        int polls = 0;                                                                   \
        while ((IPU_CTRL & (IPU_CTRL_BUSY | IPU_CTRL_ECD)) == IPU_CTRL_BUSY && !(dec)->abort) { \
            if (polls++ > POLLS_PER_NODATA) {                                            \
                _sceMpegDispatchMpegCbNodata((dec)->mp);                                 \
                polls = 0;                                                               \
            }                                                                            \
        }                                                                                \
    }

/* Places the decoded macroblock: starts motion compensation for a predicted one and points its buffer at
   its spot in the picture being decoded. */
int _motionCompensation(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int motion_vertical_field_select[2][2], int dmvector[2])
{
    int intra = macroblock_type & MACROBLOCK_INTRA;
    int bx = MBA % dec->mb_width;
    int by = MBA / dec->mb_width;
    int x = bx * 16;
    int y = by * 16;
    _sceMpegPicture *picture;

    if (intra) {
        while (D_CHCR_RUNNING(D9_CHCR))
            ;
        dec->spr[dec->mb_buffer].predicted = 0;
    } else {
        if (motion_type < MC_FIELD || motion_type > MC_DMV) {
            _sceMpegError1(dec, "Invalid modion type -- ignored(%d)", motion_type);
            dec->error = 1;
            return 0;
        }
        _getAllRefs(dec, x, y, macroblock_type, motion_type, PMV, motion_vertical_field_select, dmvector);
        while (D_CHCR_RUNNING(D9_CHCR))
            ;
        _dmaRefImage(dec);
        dec->spr[dec->mb_buffer].predicted = 1;
    }
    if (MBAinc == 1 && (macroblock_type & MACROBLOCK_PATTERN)) {
        dec->spr[dec->mb_buffer].skipped = MBAinc;
    } else {
        dec->spr[dec->mb_buffer].skipped = 0;
    }
    dec->spr[dec->mb_buffer].intra = intra;
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        dec->spr[dec->mb_buffer].dest =
            dec->slots[SLOT_FRAME].decode->base + (bx * dec->slots[SLOT_FRAME].decode->mb_height + by) * MB_BYTES;
    } else {
        picture = dec->picture_structure == MPEG_BOTTOM_FIELD ? dec->slots[SLOT_BOTTOM].decode
            : dec->slots[SLOT_TOP].decode;
        dec->spr[dec->mb_buffer].dest = picture->base + (bx * picture->mb_height + by) * MB_BYTES;
    }
    return 1;
}

/* Works out what a predicted macroblock is built from: which reference picture or field each prediction reads and
 * where, forward first, then backward averaged with it.
 *
 * The arrays are the standard's: PMV[r][s][t] is motion vector r (a macroblock may have two), s 0 forward and 1
 * backward, t 0 across and 1 down; motion_vertical_field_select[r][s] is the field it points into, 0 the top one. A
 * vector into a field of a frame counts rows of the frame, hence the halves. In dual prime one vector serves for
 * both fields, and the field of the other parity, by a corrected vector (DMV), is averaged in.
 *
 * The bare numbers in the calls of _getRef0: after the picture, the parity of the field read and of the field
 * written (0 top, 1 bottom, 0 also for a whole picture), the first row written in the macroblock and the number of
 * rows; at the end, whether the reference is one field of a frame and whether the prediction is averaged with the one
 * before. */
void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                 int motion_vertical_field_select[2][2], int dmvector[2])
{
    int bottom;
    /* matching construct: 1 where a field picture reads the first field of its own frame, and then the backward
     * prediction's field mode; as two variables the function is a word shorter */
    int flag = 1;
    int average = 0;
    int DMV[2][2];
    _sceMpegPicture *refs[2][2];

    dec->spr[dec->mb_buffer].pred_count = 0;
    if ((macroblock_type & MACROBLOCK_MOTION_FORWARD) || dec->picture_coding_type == P_TYPE) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (motion_type == MC_FRAME || !(macroblock_type & MACROBLOCK_MOTION_FORWARD)) {
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == MC_FIELD) {
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, motion_vertical_field_select[0][0], 0, 0, 8, x, y,
                         PMV[0][0][0], PMV[0][0][1] >> 1, 1, 0);
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, motion_vertical_field_select[1][0], 1, 0, 8, x, y,
                         PMV[1][0][0], PMV[1][0][1] >> 1, 1, 0);
            } else if (motion_type == MC_DMV) {
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1,
                         0);
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, 1, 0, 0, 8, x, y, DMV[0][0], DMV[0][1], 1, 1);
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1,
                         0);
                _getRef0(dec, dec->slots[SLOT_FRAME].ref_image, 0, 1, 0, 8, x, y, DMV[1][0], DMV[1][1], 1, 1);
            } else {
                _sceMpegError1(dec, "(a) invalid motion_type(%d)-0", motion_type);
            }
        } else {
            /* by frame and parity: refs[0] is the reference frame before this one, refs[1] the frame being decoded,
             * whose first field the second may read */
            refs[0][0] = dec->slots[SLOT_TOP].ref_image;
            refs[0][1] = dec->slots[SLOT_BOTTOM].ref_image;
            refs[1][0] = dec->slots[SLOT_TOP].prev_image;
            refs[1][1] = dec->slots[SLOT_BOTTOM].prev_image;
            bottom = dec->picture_structure == MPEG_BOTTOM_FIELD;
            if (dec->picture_coding_type == P_TYPE && dec->second_field
                && bottom != motion_vertical_field_select[0][0]) {
                flag = 1;
            } else {
                flag = 0;
            }
            if (motion_type == MC_FIELD || !(macroblock_type & MACROBLOCK_MOTION_FORWARD)) {
                _getRef0(dec, refs[flag][motion_vertical_field_select[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0],
                         PMV[0][0][1], 0, 0);
            } else if (motion_type == MC_16X8) {
                _getRef0(dec, refs[flag][motion_vertical_field_select[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0],
                         PMV[0][0][1], 0, 0);
                if (dec->picture_coding_type == P_TYPE && dec->second_field
                    && bottom != motion_vertical_field_select[1][0]) {
                    flag = 1;
                } else {
                    flag = 0;
                }
                _getRef0(dec, refs[flag][motion_vertical_field_select[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0],
                         PMV[1][0][1], 0, 0);
            } else if (motion_type == MC_DMV) {
                if (dec->second_field) {
                    flag = 1;
                } else {
                    flag = 0;
                }
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(dec, refs[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(dec, refs[flag][!bottom], 0, 0, 0, 16, x, y, DMV[0][0], DMV[0][1], 0, 1);
            } else {
                _sceMpegError1(dec, "(b) invalid motion_type(%d)-1", motion_type);
            }
        }
        average = 1;
    }
    if (macroblock_type & MACROBLOCK_MOTION_BACKWARD) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            flag = 1;
            if (motion_type == MC_FRAME) {
                _getRef0(dec, dec->slots[SLOT_FRAME].prev_image, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0,
                         average);
            } else {
                _getRef0(dec, dec->slots[SLOT_FRAME].prev_image, motion_vertical_field_select[0][1], 0, 0, 8, x, y,
                         PMV[0][1][0], PMV[0][1][1] >> 1, flag, average);
                _getRef0(dec, dec->slots[SLOT_FRAME].prev_image, motion_vertical_field_select[1][1], 1, 0, 8, x, y,
                         PMV[1][1][0], PMV[1][1][1] >> 1, flag, average);
            }
        } else if (motion_type == MC_FIELD) {
            _getRef0(dec,
                     motion_vertical_field_select[0][1] ? dec->slots[SLOT_BOTTOM].prev_image
                                                        : dec->slots[SLOT_TOP].prev_image,
                     0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
        } else if (motion_type == MC_16X8) {
            _getRef0(dec,
                     motion_vertical_field_select[0][1] ? dec->slots[SLOT_BOTTOM].prev_image
                                                        : dec->slots[SLOT_TOP].prev_image,
                     0, 0, 0, 8, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
            _getRef0(dec,
                     motion_vertical_field_select[1][1] ? dec->slots[SLOT_BOTTOM].prev_image
                                                        : dec->slots[SLOT_TOP].prev_image,
                     0, 0, 8, 8, x, y, PMV[1][1][0], PMV[1][1][1], 0, average);
        } else {
            _sceMpegError1(dec, "(c) invalid motion_type(%d)-2", motion_type);
        }
    }
}

/* the pixels of a macroblock's Y part */
#define LUMA_PIXELS (16 * 16)

/* Sets up one prediction: `rows` rows of 16 pixels of `ref`, as far from the macroblock's place (x, y) as the motion
 * vector (mvx, mvy), in half pixels, says. The rows begin dstRow rows down in the macroblock. With fieldMode the
 * reference is one field of a frame, every second row from refParity on; dstParity is the field the prediction goes
 * to. `average` mixes it with the prediction that is there already.
 *
 * Pictures are stored macroblock by macroblock, down the columns. A prediction touches up to four of them, which are
 * fetched into the scratchpad: the one the vector lands in, the one below it, and the same two of the column to the
 * right. The kernels need the row to start with in the left and in the right column, and how many rows lie in the
 * upper macroblock and how many below. A vector that ends in a half (halfX, halfY) averages a pixel with the next one,
 * right or below; halfY takes one row more. Then the same for the colours, which are half as wide and high. */
void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows,
              int x, int y, int mvx, int mvy, int fieldMode, int average)
{
    unsigned int work;
    int prediction;
    _sceMpegMcFetch *luma;
    _sceMpegMcFetch *chroma;
    int pixelX;
    int pixelY;
    int mbColumn;
    int mbRow;
    int rowInMb;
    int halfX;
    int halfY;
    int mode;
    int block;
    unsigned char *buffer;
    unsigned char *chromaBuffer;
    int chromaMvx;
    int chromaMvy;
    int chromaMbColumn;
    int chromaMbRow;
    int chromaDstRow;
    int chromaRows;

    /* luma: the pixel the vector points at, and the macroblock it lies in */
    work = dec->mc_work;
    prediction = dec->spr[dec->mb_buffer].pred_count;
    luma = &dec->spr[dec->mb_buffer].luma[prediction];
    chroma = &dec->spr[dec->mb_buffer].chroma[prediction];
    pixelX = (mvx >> 1) + x;
    if (fieldMode) {
        pixelY = ((mvy >> 1) << 1) + (dstRow + refParity) + y;
    } else {
        pixelY = (mvy >> 1) + (dstRow + refParity) + y;
    }
    halfY = mvy & 1;
    halfX = mvx & 1;
    mbColumn = pixelX >> 4;
    mbRow = pixelY >> 4;
    block = mbColumn * ref->mb_height + mbRow;
    luma->column = pixelX - (mbColumn << 4);
    luma->dst = (short *)(work + ((dstParity + dstRow) << 5));
    rowInMb = pixelY - (mbRow << 4);
    /* do the rows end in this macroblock? With halfY the kernel reads one more than it writes. */
    if (halfY) {
        if (rowInMb + (rows << fieldMode) >= 16) {
            luma->rows = (16 >> fieldMode) - (rowInMb >> fieldMode) - 1;
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    } else {
        if (rowInMb + (rows << fieldMode) >= 17) {
            luma->rows = (16 >> fieldMode) - (rowInMb >> fieldMode);
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    }
    /* the four macroblocks in the scratchpad: the left column's two, then the right column's */
    buffer = (unsigned char *)dec->spr[dec->mb_buffer].src + prediction * MC_FETCH_BYTES;
    luma->left = buffer + rowInMb * 16;
    luma->right = buffer + (rowInMb * 16 + 2 * MB_BYTES);
    luma->pitch = 16 << fieldMode;
    mode = (average << 2) | (halfX << 1) | halfY;
    /* chroma: half the vector, half the size. pixelX, pixelY, halfX and halfY are used again, now for the colours. */
    chromaMvy = mvy / 2;
    chromaRows = rows >> 1;
    chromaMvx = mvx / 2;
    pixelX = (chromaMvx >> 1) + (x >> 1);
    chromaDstRow = dstRow >> 1;
    if (fieldMode) {
        pixelY = ((chromaMvy >> 1) << 1) + (chromaDstRow + refParity) + (y >> 1);
    } else {
        pixelY = (chromaMvy >> 1) + (chromaDstRow + refParity) + (y >> 1);
    }
    chromaMbRow = pixelY >> 3;
    pixelY -= chromaMbRow << 3;
    chromaMbColumn = pixelX >> 3;
    halfX = chromaMvx & 1;
    halfY = chromaMvy & 1;
    chroma->column = pixelX - (chromaMbColumn << 3);
    chroma->dst = (short *)(work + LUMA_PIXELS * sizeof(short) + ((dstParity + chromaDstRow) << 4));
    if (halfY) {
        if (pixelY + (chromaRows << fieldMode) >= 8) {
            chroma->rows = (8 >> fieldMode) - (pixelY >> fieldMode) - 1;
            chroma->rows_below = chromaRows - chroma->rows;
        } else {
            chroma->rows = chromaRows;
            chroma->rows_below = 0;
        }
    } else {
        if (pixelY + (chromaRows << fieldMode) >= 9) {
            chroma->rows = (8 >> fieldMode) - (pixelY >> fieldMode);
            chroma->rows_below = chromaRows - chroma->rows;
        } else {
            chroma->rows = chromaRows;
            chroma->rows_below = 0;
        }
    }
    /* rounding may put the colours into another of the four macroblocks than the luma */
    chromaBuffer = buffer + ((chromaMbColumn - mbColumn) * 2 + (chromaMbRow - mbRow)) * MB_BYTES;
    chroma->left = chromaBuffer + (pixelY * 8 + CHROMA_OFFSET);
    chroma->right = chromaBuffer + (pixelY * 8 + 2 * MB_BYTES + CHROMA_OFFSET);
    chroma->pitch = 8 << fieldMode;
    /* what is to be fetched, and the kernels for it */
    dec->spr[dec->mb_buffer].block[prediction] = (unsigned char *)ref->base + block * MB_BYTES;
    dec->spr[dec->mb_buffer].block_right[prediction] = (unsigned char *)ref->base + (block + ref->mb_height) * MB_BYTES;
    dec->spr[dec->mb_buffer].luma_kernel[prediction] = _rix[mode];
    dec->spr[dec->mb_buffer].chroma_kernel[prediction] = _ri0[(average << 2) | (halfX << 1) | halfY];
    dec->spr[dec->mb_buffer].pred_count++;
}

/* Runs the prediction kernels of a decoded macroblock and adds the coefficients into its picture. */
void _doMC(_sceMpegDecoder *dec, int buffer)
{
    int n;

    if (dec->spr[buffer].predicted) {
        for (n = 0; n < dec->spr[buffer].pred_count; n++) {
            dec->spr[buffer].luma_kernel[n](&dec->spr[buffer].luma[n]);
            dec->spr[buffer].chroma_kernel[n](&dec->spr[buffer].chroma[n]);
        }
    }
    if (dec->spr[buffer].intra && dec->spr[buffer].empty) {
        _sceMpegError(dec, "intra && skip MB");
    }
    if (dec->spr[buffer].intra) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->spr[buffer].dst);
    } else if (dec->spr[buffer].empty) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work);
    } else {
        _copyAddRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work,
                         (short *)dec->spr[buffer].dst);
    }
}

/* offsets in a _sceMpegMcFetch */
#define FETCH_DST 0
#define FETCH_COLUMN 4
#define FETCH_ROWS 8
#define FETCH_ROWS_BELOW 12
#define FETCH_PITCH 16
#define FETCH_LEFT 20
#define FETCH_RIGHT 24
/* A macroblock holds 256 bytes of Y, 64 of Cb and 64 of Cr. From the end of one part to the same part of the macroblock
 * below; and from Cb to Cr, in the picture and in the prediction, whose pixels are 16 bits wide. */
#define LUMA_TO_BELOW 128
#define CHROMA_TO_BELOW 320
#define CB_TO_CR 64
#define CB_TO_CR_OUT 128

/* the registers all sixteen use alike */
#define fetchArgs $4 /* the _sceMpegMcFetch */
#define left      $5 /* the row in the left macroblock */
#define right     $6 /* the row in the one to its right */
#define rows      $7 /* rows still to do in this block */
#define column    $13 /* where the prediction starts in the row, 0 to 15 (chroma 0 to 7) */
#define out       $14 /* the prediction, 16 bits a pixel */

/* Luma: the pixels as they are. */
static void _rix_000(_sceMpegMcFetch *fetch)
{
#define pitch      $12
#define outPitch   $11
#define firstBlock $15  /* -1, then 0 for the block below */
#define leftPart   $8
#define rightPart  $9
#define pixels     $10
#define low        $8
#define high       $9
#define more       $10
    __asm__(
        LINE(.set noreorder)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(li firstBlock, -1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE($Lrix_000_row:)
        LINE(lq leftPart, 0(left))
        LINE(addi rows, rows, -1)
        LINE(lq rightPart, 0(right))
        LINE(addu left, left, pitch)
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(pextub high, $0, pixels)
        LINE(sq low, 0(out))
        LINE(addu right, right, pitch)
        LINE(sq high, 16(out))
        LINE(bgtz rows, $Lrix_000_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_000_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: the pixels as they are. */
static void _ri0_000(_sceMpegMcFetch *fetch)
{
#define pitch      $12
#define outPitch   $11
#define firstPlane $24  /* -1 for Cb, then 0 for Cr */
#define firstBlock $15  /* -1, then 0 for the block below */
#define leftPart   $8
#define rightPart  $9
#define both       $8
#define pixels     $9
#define row        $8
#define more       $10
    __asm__(
        LINE(.set noreorder)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(addiu firstPlane, $0, -1)
        LINE($Lri0_000_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(li firstBlock, -1)
        LINE($Lri0_000_row:)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(sq row, 0(out))
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(addu out, out, outPitch)
        LINE(bgtz rows, $Lri0_000_row)
        LINE(  addu right, right, pitch)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lri0_000_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(bne firstPlane, $0, $Lri0_000_plane)                       /* the same for Cr */
        LINE(  daddu firstPlane, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + 1) / 2 of each pixel and the one below it. */
static void _rix_001(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $24
#define leftPartAbove  $8
#define outPitch       $12
#define rightPartAbove $9
#define pixelsAbove    $10
#define aboveLow       $8
#define firstBlock     $11  /* -1, then 0 for the block below */
#define aboveHigh      $9
#define leftPart       $10
#define rightPart      $15
#define pixels         $2
#define low            $10
#define high           $15
#define sumLow         $2
#define sumHigh        $3
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(lq leftPartAbove, 0(left))
        LINE(sll outPitch, pitch, 1)
        LINE(lq rightPartAbove, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, rightPartAbove, leftPartAbove)          /* the row from the column on */
        LINE(pextlb aboveLow, $0, pixelsAbove)                          /* to halfwords */
        LINE(addiu firstBlock, $0, -1)
        LINE(beq rows, $0, $Lrix_001_below)                             /* no rows in this block */
        LINE(  pextub aboveHigh, $0, pixelsAbove)
        LINE($Lrix_001_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(paddh sumLow, aboveLow, low)                               /* and the same of the row above */
        LINE(paddh sumHigh, aboveHigh, high)
        LINE(por aboveLow, low, $0)                                     /* for the row below */
        LINE(por aboveHigh, high, $0)
        LINE(paddh sumLow, sumLow, rounding)
        LINE(paddh sumHigh, sumHigh, rounding)
        LINE(psrlh sumLow, sumLow, 1)
        LINE(psrlh sumHigh, sumHigh, 1)
        LINE(sq sumLow, 0(out))
        LINE(sq sumHigh, 16(out))
        LINE(bgtz rows, $Lrix_001_row)
        LINE(  addu out, out, outPitch)
        LINE($Lrix_001_below:)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_001_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + 1) / 2 of each pixel and the one below it. */
static void _ri0_001(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define todo           $11  /* bit 0: Cr is to come; bit 15: the block below is */
#define outPitch       $24
#define leftPartAbove  $8
#define rightPartAbove $9
#define bothAbove      $8
#define pixelsAbove    $8
#define above          $15
#define leftPart       $8
#define rightPart      $9
#define both           $8
#define pixels         $8
#define row            $10
#define sum            $9
#define rounded        $10
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu todo, $0, 1)                                         /* bit 0: Cr is to come */
        LINE(sll outPitch, pitch, 1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE($Lri0_001_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(ld leftPartAbove, 0(left))
        LINE(ld rightPartAbove, 0(right))
        LINE(pcpyld bothAbove, rightPartAbove, leftPartAbove)
        LINE(qfsrv pixelsAbove, bothAbove, bothAbove)                   /* the row from the column on */
        LINE(ori todo, todo, 0x8000)                                    /* bit 15: the block below is to come */
        LINE(beq rows, $0, $Lri0_001_below)                             /* no rows in this block */
        LINE(  pextlb above, $0, pixelsAbove)                           /* to halfwords */
        LINE($Lri0_001_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(paddh sum, row, above)                                     /* and the same of the row above */
        LINE(por above, row, $0)                                        /* for the row below */
        LINE(paddh rounded, sum, rounding)
        LINE(psrlh rounded, rounded, 1)
        LINE(sq rounded, 0(out))
        LINE(bgtz rows, $Lri0_001_row)
        LINE(  addu out, out, outPitch)
        LINE($Lri0_001_below:)
        LINE(psrah more, todo, 15)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(and more, more, rows)
        LINE(bne more, $0, $Lri0_001_row)                               /* the rows that lie in the block below */
        LINE(  andi todo, todo, 0x7fff)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(andi more, todo, 1)
        LINE(bne more, $0, $Lri0_001_plane)                             /* the same for Cr */
        LINE(  andi todo, todo, 0xfffe)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + 1) / 2 of each pixel and the one to its right. */
static void _rix_010(_sceMpegMcFetch *fetch)
{
#define rounding   $25  /* half of the divisor, in each halfword */
#define one        $24
#define pitch      $9
#define outPitch   $8
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $10
#define rightPart  $15
#define pixels     $2
#define wrapped    $3
#define low        $10
#define high       $15
#define next       $3
#define nextLow    $2
#define nextHigh   $3
#define sumLow     $2
#define sumHigh    $3
#define more       $12
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(addiu firstBlock, $0, -1)
        LINE($Lrix_010_row:)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(qfsrv wrapped, leftPart, rightPart)                        /* and what follows it */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, wrapped, pixels)                               /* the same, one pixel to the right */
        LINE(pextlb nextLow, $0, next)                                  /* to halfwords */
        LINE(pextub nextHigh, $0, next)
        LINE(paddh low, low, nextLow)                                   /* each pixel and the next */
        LINE(paddh high, high, nextHigh)
        LINE(paddh sumLow, low, rounding)
        LINE(paddh sumHigh, high, rounding)
        LINE(psrlh sumLow, sumLow, 1)
        LINE(psrlh sumHigh, sumHigh, 1)
        LINE(sq sumLow, 0(out))
        LINE(sq sumHigh, 16(out))
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(bgtz rows, $Lrix_010_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_010_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + 1) / 2 of each pixel and the one to its right. */
static void _ri0_010(_sceMpegMcFetch *fetch)
{
#define rounding   $25  /* half of the divisor, in each halfword */
#define one        $24
#define firstPlane $12  /* -1 for Cb, then 0 for Cr */
#define pitch      $3
#define outPitch   $2
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $8
#define rightPart  $9
#define both       $8
#define pixels     $8
#define row        $9
#define next       $10
#define nextRow    $8
#define sum        $10
#define more       $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(addiu firstPlane, $0, -1)
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE($Lri0_010_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(addiu firstBlock, $0, -1)
        LINE($Lri0_010_row:)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, $0, pixels)                                    /* the same, one pixel to the right */
        LINE(pextlb nextRow, $0, next)                                  /* to halfwords */
        LINE(paddh sum, row, nextRow)                                   /* each pixel and the next */
        LINE(paddh sum, sum, rounding)
        LINE(psrlh sum, sum, 1)
        LINE(sq sum, 0(out))
        LINE(bgtz rows, $Lri0_010_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lri0_010_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(bne firstPlane, $0, $Lri0_010_plane)                       /* the same for Cr */
        LINE(  daddu firstPlane, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + c + d + 2) / 4 of each square of four pixels. */
static void _rix_011(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define one            $24
#define leftPartAbove  $8
#define rightPartAbove $9
#define pixelsAbove    $10
#define wrappedAbove   $15
#define aboveLow       $8
#define aboveHigh      $9
#define firstBlock     $11  /* -1, then 0 for the block below */
#define nextAbove      $15
#define nextAboveLow   $10
#define nextAboveHigh  $15
#define leftPart       $10
#define rightPart      $15
#define pixels         $2
#define wrapped        $3
#define low            $10
#define high           $15
#define next           $3
#define nextLow        $2
#define nextHigh       $3
#define sumLow         $2
#define sumHigh        $3
#define outPitch       $10
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(psllh rounding, rounding, 1)                               /* a 2 in each */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(lq leftPartAbove, 0(left))
        LINE(lq rightPartAbove, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, rightPartAbove, leftPartAbove)          /* the row from the column on */
        LINE(qfsrv wrappedAbove, leftPartAbove, rightPartAbove)         /* and what follows it */
        LINE(pextlb aboveLow, $0, pixelsAbove)                          /* to halfwords */
        LINE(pextub aboveHigh, $0, pixelsAbove)
        LINE(addiu firstBlock, $0, -1)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv nextAbove, wrappedAbove, pixelsAbove)                /* the same, one pixel to the right */
        LINE(pextlb nextAboveLow, $0, nextAbove)                        /* to halfwords */
        LINE(pextub nextAboveHigh, $0, nextAbove)
        LINE(paddh aboveLow, aboveLow, nextAboveLow)                    /* each pixel and the next */
        LINE(beq rows, $0, $Lrix_011_below)                             /* no rows in this block */
        LINE(  paddh aboveHigh, aboveHigh, nextAboveHigh)
        LINE($Lrix_011_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(qfsrv wrapped, leftPart, rightPart)                        /* and what follows it */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, wrapped, pixels)                               /* the same, one pixel to the right */
        LINE(pextlb nextLow, $0, next)                                  /* to halfwords */
        LINE(pextub nextHigh, $0, next)
        LINE(paddh low, low, nextLow)                                   /* each pixel and the next */
        LINE(paddh high, high, nextHigh)
        LINE(paddh sumLow, aboveLow, low)                               /* and the same of the row above */
        LINE(paddh sumHigh, aboveHigh, high)
        LINE(por aboveLow, low, $0)                                     /* for the row below */
        LINE(por aboveHigh, high, $0)
        LINE(paddh sumLow, sumLow, rounding)
        LINE(paddh sumHigh, sumHigh, rounding)
        LINE(psrlh sumLow, sumLow, 2)
        LINE(psrlh sumHigh, sumHigh, 2)
        LINE(sq sumLow, 0(out))
        LINE(sll outPitch, pitch, 1)
        LINE(sq sumHigh, 16(out))
        LINE(bgtz rows, $Lrix_011_row)
        LINE(  addu out, out, outPitch)
        LINE($Lrix_011_below:)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_011_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + c + d + 2) / 4 of each square of four pixels. */
static void _ri0_011(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define one            $24
#define todo           $11  /* bit 0: Cr is to come; bit 15: the block below is */
#define leftPartAbove  $8
#define rightPartAbove $9
#define bothAbove      $8
#define pixelsAbove    $8
#define rowAbove       $9
#define nextAbove      $10
#define nextAboveRow   $8
#define above          $15
#define leftPart       $8
#define rightPart      $9
#define both           $8
#define pixels         $8
#define row            $9
#define next           $10
#define nextRow        $8
#define pair           $10
#define sum            $9
#define rounded        $10
#define outPitch       $8
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(psllh rounding, rounding, 1)                               /* a 2 in each */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(addiu todo, $0, 1)                                         /* bit 0: Cr is to come */
        LINE($Lri0_011_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(ld leftPartAbove, 0(left))
        LINE(ld rightPartAbove, 0(right))
        LINE(pcpyld bothAbove, rightPartAbove, leftPartAbove)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, bothAbove, bothAbove)                   /* the row from the column on */
        LINE(pextlb rowAbove, $0, pixelsAbove)                          /* to halfwords */
        LINE(addu left, left, pitch)
        LINE(ori todo, todo, 0x8000)                                    /* bit 15: the block below is to come */
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv nextAbove, $0, pixelsAbove)                          /* the same, one pixel to the right */
        LINE(pextlb nextAboveRow, $0, nextAbove)                        /* to halfwords */
        LINE(beq rows, $0, $Lri0_011_below)                             /* no rows in this block */
        LINE(  paddh above, rowAbove, nextAboveRow)                     /* each pixel and the next */
        LINE($Lri0_011_row:)
        LINE(addu right, right, pitch)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, $0, pixels)                                    /* the same, one pixel to the right */
        LINE(pextlb nextRow, $0, next)                                  /* to halfwords */
        LINE(paddh pair, row, nextRow)                                  /* each pixel and the next */
        LINE(paddh sum, pair, above)                                    /* and the same of the row above */
        LINE(por above, pair, $0)                                       /* for the row below */
        LINE(paddh rounded, sum, rounding)
        LINE(sll outPitch, pitch, 1)
        LINE(psrlh rounded, rounded, 2)
        LINE(sq rounded, 0(out))
        LINE(bgtz rows, $Lri0_011_row)
        LINE(  addu out, out, outPitch)
        LINE($Lri0_011_below:)
        LINE(psrah more, todo, 15)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(and more, more, rows)
        LINE(bne more, $0, $Lri0_011_row)                               /* the rows that lie in the block below */
        LINE(  andi todo, todo, 0x7fff)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(andi more, todo, 1)
        LINE(bne more, $0, $Lri0_011_plane)                             /* the same for Cr */
        LINE(  andi todo, todo, 0xfffe)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: the pixels as they are, then (p + that + 1) / 2 with the prediction p. */
static void _rix_100(_sceMpegMcFetch *fetch)
{
#define pitch      $9
#define outPitch   $8
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $10
#define rightPart  $15
#define pixels     $2
#define low        $10
#define high       $15
#define oldLow     $2
#define oldHigh    $3
#define sumLow     $2
#define sumHigh    $3
#define rounding   $25  /* half of the divisor, in each halfword */
#define rounded    $10
#define more       $12
    __asm__(
        LINE(.set noreorder)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(addiu firstBlock, $0, -1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE($Lrix_100_row:)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(pextub high, $0, pixels)
        LINE(lq oldLow, 0(out))                                         /* the prediction that is there */
        LINE(lq oldHigh, 16(out))
        LINE(paddh sumLow, oldLow, low)
        LINE(paddh sumHigh, oldHigh, high)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(paddh rounded, sumLow, rounding)
        LINE(psrlh sumLow, rounded, 1)
        LINE(paddh rounded, sumHigh, rounding)
        LINE(psrlh sumHigh, rounded, 1)
        LINE(sq sumLow, 0(out))
        LINE(sq sumHigh, 16(out))
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(addu out, out, outPitch)
        LINE(bgtz rows, $Lrix_100_row)
        LINE(  addu right, right, pitch)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_100_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: the pixels as they are, then (p + that + 1) / 2 with the prediction p. */
static void _ri0_100(_sceMpegMcFetch *fetch)
{
#define firstPlane $12  /* -1 for Cb, then 0 for Cr */
#define pitch      $3
#define outPitch   $2
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $8
#define rightPart  $9
#define both       $8
#define pixels     $8
#define row        $9
#define old        $8
#define sum        $10
#define carry      $9
#define more       $10
    __asm__(
        LINE(.set noreorder)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(addiu firstPlane, $0, -1)
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE($Lri0_100_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(addiu firstBlock, $0, -1)
        LINE($Lri0_100_row:)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(lq old, 0(out))                                            /* the prediction that is there */
        LINE(paddh sum, row, old)
        LINE(pcgth carry, sum, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh sum, sum, carry)
        LINE(psrlh sum, sum, 1)
        LINE(sq sum, 0(out))
        LINE(bgtz rows, $Lri0_100_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lri0_100_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(bne firstPlane, $0, $Lri0_100_plane)                       /* the same for Cr */
        LINE(  daddu firstPlane, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + 1) / 2 of each pixel and the one below it, then (p + that + 1) / 2 with the prediction p. */
static void _rix_101(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define leftPartAbove  $8
#define rightPartAbove $9
#define pixelsAbove    $10
#define outPitch       $24
#define aboveLow       $8
#define firstBlock     $11  /* -1, then 0 for the block below */
#define aboveHigh      $9
#define leftPart       $10
#define rightPart      $15
#define pixels         $2
#define low            $10
#define high           $15
#define sumLow         $2
#define sumHigh        $3
#define oldLow         $10
#define oldHigh        $15
#define rounded        $10
#define carry          $10
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(lq leftPartAbove, 0(left))
        LINE(lq rightPartAbove, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, rightPartAbove, leftPartAbove)          /* the row from the column on */
        LINE(sll outPitch, pitch, 1)
        LINE(pextlb aboveLow, $0, pixelsAbove)                          /* to halfwords */
        LINE(addiu firstBlock, $0, -1)
        LINE(beq rows, $0, $Lrix_101_below)                             /* no rows in this block */
        LINE(  pextub aboveHigh, $0, pixelsAbove)
        LINE($Lrix_101_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(paddh sumLow, aboveLow, low)                               /* and the same of the row above */
        LINE(paddh sumHigh, aboveHigh, high)
        LINE(por aboveLow, low, $0)                                     /* for the row below */
        LINE(por aboveHigh, high, $0)
        LINE(paddh sumLow, sumLow, rounding)
        LINE(paddh sumHigh, sumHigh, rounding)
        LINE(psrlh sumLow, sumLow, 1)
        LINE(psrlh sumHigh, sumHigh, 1)
        LINE(lq oldLow, 0(out))                                         /* the prediction that is there */
        LINE(lq oldHigh, 16(out))
        LINE(paddh sumLow, sumLow, oldLow)
        LINE(paddh sumHigh, sumHigh, oldHigh)
        LINE(paddh rounded, sumLow, rounding)
        LINE(psrlh sumLow, rounded, 1)
        LINE(pcgth carry, sumHigh, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh rounded, sumHigh, carry)
        LINE(psrlh sumHigh, rounded, 1)
        LINE(sq sumLow, 0(out))
        LINE(sq sumHigh, 16(out))
        LINE(bgtz rows, $Lrix_101_row)
        LINE(  addu out, out, outPitch)
        LINE($Lrix_101_below:)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_101_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + 1) / 2 of each pixel and the one below it, then (p + that + 1) / 2 with the prediction p. */
static void _ri0_101(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define todo           $11  /* bit 0: Cr is to come; bit 15: the block below is */
#define outPitch       $24
#define leftPartAbove  $8
#define rightPartAbove $9
#define bothAbove      $8
#define pixelsAbove    $8
#define above          $15
#define leftPart       $8
#define rightPart      $9
#define both           $8
#define pixels         $8
#define row            $10
#define sum            $9
#define rounded        $10
#define old            $8
#define carry          $9
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu todo, $0, 1)                                         /* bit 0: Cr is to come */
        LINE(sll outPitch, pitch, 1)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE($Lri0_101_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(ld leftPartAbove, 0(left))
        LINE(ld rightPartAbove, 0(right))
        LINE(pcpyld bothAbove, rightPartAbove, leftPartAbove)
        LINE(qfsrv pixelsAbove, bothAbove, bothAbove)                   /* the row from the column on */
        LINE(ori todo, todo, 0x8000)                                    /* bit 15: the block below is to come */
        LINE(beq rows, $0, $Lri0_101_below)                             /* no rows in this block */
        LINE(  pextlb above, $0, pixelsAbove)                           /* to halfwords */
        LINE($Lri0_101_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(paddh sum, row, above)                                     /* and the same of the row above */
        LINE(por above, row, $0)                                        /* for the row below */
        LINE(paddh rounded, sum, rounding)
        LINE(psrlh rounded, rounded, 1)
        LINE(lq old, 0(out))                                            /* the prediction that is there */
        LINE(paddh rounded, rounded, old)
        LINE(pcgth carry, rounded, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh rounded, rounded, carry)
        LINE(psrlh rounded, rounded, 1)
        LINE(sq rounded, 0(out))
        LINE(bgtz rows, $Lri0_101_row)
        LINE(  addu out, out, outPitch)
        LINE($Lri0_101_below:)
        LINE(psrah more, todo, 15)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(and more, more, rows)
        LINE(bne more, $0, $Lri0_101_row)                               /* the rows that lie in the block below */
        LINE(  andi todo, todo, 0x7fff)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(andi more, todo, 1)
        LINE(bne more, $0, $Lri0_101_plane)                             /* the same for Cr */
        LINE(  andi todo, todo, 0xfffe)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + 1) / 2 of each pixel and the one to its right, then (p + that + 1) / 2 with the prediction p. */
static void _rix_110(_sceMpegMcFetch *fetch)
{
#define rounding   $25  /* half of the divisor, in each halfword */
#define one        $24
#define pitch      $9
#define outPitch   $8
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $10
#define rightPart  $15
#define pixels     $2
#define wrapped    $3
#define low        $10
#define high       $15
#define next       $3
#define nextLow    $2
#define nextHigh   $3
#define sumLow     $2
#define sumHigh    $3
#define oldLow     $10
#define oldHigh    $15
#define rounded    $10
#define carry      $10
#define more       $12
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE(addiu firstBlock, $0, -1)
        LINE($Lrix_110_row:)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(qfsrv wrapped, leftPart, rightPart)                        /* and what follows it */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, wrapped, pixels)                               /* the same, one pixel to the right */
        LINE(pextlb nextLow, $0, next)                                  /* to halfwords */
        LINE(pextub nextHigh, $0, next)
        LINE(paddh low, low, nextLow)                                   /* each pixel and the next */
        LINE(paddh high, high, nextHigh)
        LINE(paddh sumLow, low, rounding)
        LINE(paddh sumHigh, high, rounding)
        LINE(psrlh sumLow, sumLow, 1)
        LINE(psrlh sumHigh, sumHigh, 1)
        LINE(lq oldLow, 0(out))                                         /* the prediction that is there */
        LINE(lq oldHigh, 16(out))
        LINE(paddh sumLow, sumLow, oldLow)
        LINE(paddh sumHigh, sumHigh, oldHigh)
        LINE(paddh rounded, sumLow, rounding)
        LINE(psrlh sumLow, rounded, 1)
        LINE(pcgth carry, sumHigh, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh rounded, sumHigh, carry)
        LINE(psrlh sumHigh, rounded, 1)
        LINE(sq sumLow, 0(out))
        LINE(sq sumHigh, 16(out))
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(bgtz rows, $Lrix_110_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_110_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + 1) / 2 of each pixel and the one to its right, then (p + that + 1) / 2 with the prediction p. */
static void _ri0_110(_sceMpegMcFetch *fetch)
{
#define rounding   $25  /* half of the divisor, in each halfword */
#define one        $24
#define firstPlane $12  /* -1 for Cb, then 0 for Cr */
#define pitch      $3
#define outPitch   $2
#define firstBlock $11  /* -1, then 0 for the block below */
#define leftPart   $8
#define rightPart  $9
#define both       $8
#define pixels     $8
#define row        $9
#define next       $10
#define nextRow    $8
#define sum        $10
#define old        $8
#define carry      $9
#define more       $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(addiu firstPlane, $0, -1)
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(sll outPitch, pitch, 1)
        LINE($Lri0_110_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(addiu firstBlock, $0, -1)
        LINE($Lri0_110_row:)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, $0, pixels)                                    /* the same, one pixel to the right */
        LINE(pextlb nextRow, $0, next)                                  /* to halfwords */
        LINE(paddh sum, row, nextRow)                                   /* each pixel and the next */
        LINE(paddh sum, sum, rounding)
        LINE(psrlh sum, sum, 1)
        LINE(lq old, 0(out))                                            /* the prediction that is there */
        LINE(paddh sum, sum, old)
        LINE(pcgth carry, sum, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh sum, sum, carry)
        LINE(psrlh sum, sum, 1)
        LINE(sq sum, 0(out))
        LINE(bgtz rows, $Lri0_110_row)
        LINE(  addu out, out, outPitch)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lri0_110_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(bne firstPlane, $0, $Lri0_110_plane)                       /* the same for Cr */
        LINE(  daddu firstPlane, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Luma: (a + b + c + d + 2) / 4 of each square of four pixels, then (p + that + 1) / 2 with the prediction p.
 *
 * A bug of the original: the second sum sets `rounding` to 1 and the loop does not set it back to 2, so from the
 * second row on the first one is (a + b + c + d + 1) / 4. The colours' kernel does it right. */
static void _rix_111(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $24
#define one            $12
#define leftPartAbove  $8
#define rightPartAbove $9
#define pixelsAbove    $10
#define wrappedAbove   $15
#define aboveLow       $8
#define aboveHigh      $9
#define firstBlock     $11  /* -1, then 0 for the block below */
#define nextAbove      $15
#define nextAboveLow   $10
#define nextAboveHigh  $15
#define leftPart       $10
#define rightPart      $15
#define pixels         $2
#define wrapped        $3
#define low            $10
#define high           $15
#define next           $3
#define nextLow        $2
#define nextHigh       $3
#define sumLow         $2
#define sumHigh        $3
#define oldLow         $10
#define oldHigh        $15
#define rounded        $10
#define outPitch       $10
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(psllh rounding, rounding, 1)                               /* a 2 in each */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(lq leftPartAbove, 0(left))
        LINE(lq rightPartAbove, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, rightPartAbove, leftPartAbove)          /* the row from the column on */
        LINE(qfsrv wrappedAbove, leftPartAbove, rightPartAbove)         /* and what follows it */
        LINE(pextlb aboveLow, $0, pixelsAbove)                          /* to halfwords */
        LINE(pextub aboveHigh, $0, pixelsAbove)
        LINE(addiu firstBlock, $0, -1)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv nextAbove, wrappedAbove, pixelsAbove)                /* the same, one pixel to the right */
        LINE(pextlb nextAboveLow, $0, nextAbove)                        /* to halfwords */
        LINE(pextub nextAboveHigh, $0, nextAbove)
        LINE(paddh aboveLow, aboveLow, nextAboveLow)                    /* each pixel and the next */
        LINE(beq rows, $0, $Lrix_111_below)                             /* no rows in this block */
        LINE(  paddh aboveHigh, aboveHigh, nextAboveHigh)
        LINE($Lrix_111_row:)
        LINE(addu left, left, pitch)
        LINE(addu right, right, pitch)
        LINE(lq leftPart, 0(left))
        LINE(lq rightPart, 0(right))
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, rightPart, leftPart)                         /* the row from the column on */
        LINE(qfsrv wrapped, leftPart, rightPart)                        /* and what follows it */
        LINE(pextlb low, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(pextub high, $0, pixels)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, wrapped, pixels)                               /* the same, one pixel to the right */
        LINE(pextlb nextLow, $0, next)                                  /* to halfwords */
        LINE(pextub nextHigh, $0, next)
        LINE(paddh low, low, nextLow)                                   /* each pixel and the next */
        LINE(paddh high, high, nextHigh)
        LINE(paddh sumLow, aboveLow, low)                               /* and the same of the row above */
        LINE(paddh sumHigh, aboveHigh, high)
        LINE(por aboveLow, low, $0)                                     /* for the row below */
        LINE(por aboveHigh, high, $0)
        LINE(paddh sumLow, sumLow, rounding)
        LINE(paddh sumHigh, sumHigh, rounding)
        LINE(psrlh sumLow, sumLow, 2)
        LINE(psrlh sumHigh, sumHigh, 2)
        LINE(lq oldLow, 0(out))                                         /* the prediction that is there */
        LINE(lq oldHigh, 16(out))
        LINE(paddh sumLow, sumLow, oldLow)
        LINE(paddh sumHigh, sumHigh, oldHigh)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(paddh rounded, sumLow, rounding)
        LINE(psrlh sumLow, rounded, 1)
        LINE(paddh rounded, sumHigh, rounding)
        LINE(psrlh sumHigh, rounded, 1)
        LINE(sq sumLow, 0(out))
        LINE(sll outPitch, pitch, 1)
        LINE(sq sumHigh, 16(out))
        LINE(bgtz rows, $Lrix_111_row)
        LINE(  addu out, out, outPitch)
        LINE($Lrix_111_below:)
        LINE(addiu left, left, LUMA_TO_BELOW)
        LINE(addiu right, right, LUMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(and more, firstBlock, rows)
        LINE(bne more, $0, $Lrix_111_row)                               /* the rows that lie in the block below */
        LINE(  daddu firstBlock, $0, $0)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

/* Chroma: (a + b + c + d + 2) / 4 of each square of four pixels, then (p + that + 1) / 2 with the prediction p. */
static void _ri0_111(_sceMpegMcFetch *fetch)
{
#define rounding       $25  /* half of the divisor, in each halfword */
#define pitch          $12
#define one            $24
#define todo           $11  /* bit 0: Cr is to come; bit 15: the block below is */
#define leftPartAbove  $8
#define rightPartAbove $9
#define bothAbove      $8
#define pixelsAbove    $8
#define rowAbove       $9
#define nextAbove      $10
#define nextAboveRow   $8
#define above          $15
#define leftPart       $8
#define rightPart      $9
#define both           $8
#define pixels         $8
#define row            $9
#define next           $10
#define nextRow        $8
#define pair           $10
#define sum            $9
#define rounded        $10
#define old            $8
#define carry          $9
#define outPitch       $8
#define more           $10
    __asm__(
        LINE(.set noreorder)
        LINE(pnor rounding, $0, $0)
        LINE(psrlh rounding, rounding, 15)                              /* a 1 in each halfword */
        LINE(psllh rounding, rounding, 1)                               /* a 2 in each */
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(lw column, FETCH_COLUMN(fetchArgs))
        LINE(lw pitch, FETCH_PITCH(fetchArgs))
        LINE(addiu one, $0, 1)
        LINE(addiu todo, $0, 1)                                         /* bit 0: Cr is to come */
        LINE($Lri0_111_plane:)
        LINE(lw rows, FETCH_ROWS(fetchArgs))
        LINE(ld leftPartAbove, 0(left))
        LINE(ld rightPartAbove, 0(right))
        LINE(pcpyld bothAbove, rightPartAbove, leftPartAbove)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixelsAbove, bothAbove, bothAbove)                   /* the row from the column on */
        LINE(pextlb rowAbove, $0, pixelsAbove)                          /* to halfwords */
        LINE(addu left, left, pitch)
        LINE(ori todo, todo, 0x8000)                                    /* bit 15: the block below is to come */
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv nextAbove, $0, pixelsAbove)                          /* the same, one pixel to the right */
        LINE(pextlb nextAboveRow, $0, nextAbove)                        /* to halfwords */
        LINE(beq rows, $0, $Lri0_111_below)                             /* no rows in this block */
        LINE(  paddh above, rowAbove, nextAboveRow)                     /* each pixel and the next */
        LINE($Lri0_111_row:)
        LINE(addu right, right, pitch)
        LINE(ld leftPart, 0(left))
        LINE(ld rightPart, 0(right))
        LINE(pcpyld both, rightPart, leftPart)
        LINE(mtsab column, 0)                                           /* qfsrv shifts by the column */
        LINE(qfsrv pixels, both, both)                                  /* the row from the column on */
        LINE(pextlb row, $0, pixels)                                    /* to halfwords */
        LINE(addi rows, rows, -1)
        LINE(addu left, left, pitch)
        LINE(mtsab one, 0)                                              /* and now by one pixel */
        LINE(qfsrv next, $0, pixels)                                    /* the same, one pixel to the right */
        LINE(pextlb nextRow, $0, next)                                  /* to halfwords */
        LINE(paddh pair, row, nextRow)                                  /* each pixel and the next */
        LINE(paddh sum, pair, above)                                    /* and the same of the row above */
        LINE(por above, pair, $0)                                       /* for the row below */
        LINE(paddh rounded, sum, rounding)
        LINE(psrlh rounded, rounded, 2)
        LINE(lq old, 0(out))                                            /* the prediction that is there */
        LINE(paddh rounded, rounded, old)
        LINE(pcgth carry, rounded, $0)
        LINE(psrlh carry, carry, 15)                                    /* 1 where the sum is more than 0 */
        LINE(paddh rounded, rounded, carry)
        LINE(sll outPitch, pitch, 1)
        LINE(psrlh rounded, rounded, 1)
        LINE(sq rounded, 0(out))
        LINE(bgtz rows, $Lri0_111_row)
        LINE(  addu out, out, outPitch)
        LINE($Lri0_111_below:)
        LINE(psrah more, todo, 15)
        LINE(addiu left, left, CHROMA_TO_BELOW)
        LINE(lw rows, FETCH_ROWS_BELOW(fetchArgs))
        LINE(addiu right, right, CHROMA_TO_BELOW)
        LINE(and more, more, rows)
        LINE(bne more, $0, $Lri0_111_row)                               /* the rows that lie in the block below */
        LINE(  andi todo, todo, 0x7fff)
        LINE(lw left, FETCH_LEFT(fetchArgs))
        LINE(lw right, FETCH_RIGHT(fetchArgs))
        LINE(lw out, FETCH_DST(fetchArgs))
        LINE(addiu left, left, CB_TO_CR)
        LINE(addiu right, right, CB_TO_CR)
        LINE(addiu out, out, CB_TO_CR_OUT)
        LINE(andi more, todo, 1)
        LINE(bne more, $0, $Lri0_111_plane)                             /* the same for Cr */
        LINE(  andi todo, todo, 0xfffe)
        LINE(.set reorder)
    );
#include "mpc_names_end.inc"
}

#undef fetchArgs
#undef left
#undef right
#undef rows
#undef column
#undef out

/* A macroblock's 384 pixels: dst = min(max(pred + coeffs, 0), 255), sixteen at a time. */
static void _copyAddRefImage(unsigned char *dst, short *pred, short *coeffs)
{
#define dstArgs   $4
#define predArgs  $5
#define coeffArgs $6
#define left      $12 /* turns still to do */
#define address   $10
#define limit     $11 /* 255 in each halfword */
#define pixels0   $8
#define pixels1   $9
#define coeffs0   $13
#define coeffs1   $2
#define bytes     $10
    __asm__(
        LINE(.set noreorder)
        LINE(addiu left, $0, 24)
        LINE(lui address, %hi(_maxval))
        LINE(addiu address, address, %lo(_maxval))
        LINE(lq limit, 0(address))
        LINE($LcopyAdd_next:)
        LINE(lq pixels0, 0(predArgs))
        LINE(addi left, left, -1)
        LINE(lq coeffs0, 0(coeffArgs))
        LINE(addiu dstArgs, dstArgs, 16)
        LINE(lq pixels1, 16(predArgs))
        LINE(paddh pixels0, pixels0, coeffs0)
        LINE(lq coeffs1, 16(coeffArgs))
        LINE(pminh pixels0, pixels0, limit)
        LINE(paddh pixels1, pixels1, coeffs1)
        LINE(pmaxh pixels0, pixels0, $0)
        LINE(pminh pixels1, pixels1, limit)
        LINE(addiu predArgs, predArgs, 32)
        LINE(pmaxh pixels1, pixels1, $0)
        LINE(addiu coeffArgs, coeffArgs, 32)
        LINE(ppacb bytes, pixels1, pixels0)
        LINE(bne left, $0, $LcopyAdd_next)
        LINE(  sq bytes, -16(dstArgs))
        LINE(.set reorder)
    );
#undef predArgs
#undef coeffArgs
#undef coeffs0
#undef coeffs1
}

/* The same without a prediction: dst = min(max(src, 0), 255). The limit of both stands behind it. */
static void _copyRefImage(unsigned char *dst, short *src)
{
#define srcArgs   $5
    __asm__(
        LINE(.set noreorder)
        LINE(addiu left, $0, 24)
        LINE(lui address, %hi(_maxval))
        LINE(addiu address, address, %lo(_maxval))
        LINE(lq limit, 0(address))
        LINE($Lcopy_next:)
        LINE(lq pixels0, 0(srcArgs))
        LINE(addi left, left, -1)
        LINE(pminh pixels0, pixels0, limit)
        LINE(lq pixels1, 16(srcArgs))
        LINE(pmaxh pixels0, pixels0, $0)
        LINE(pminh pixels1, pixels1, limit)
        LINE(addiu srcArgs, srcArgs, 32)
        LINE(pmaxh pixels1, pixels1, $0)
        LINE(addiu dstArgs, dstArgs, 16)
        LINE(ppacb bytes, pixels1, pixels0)
        LINE(bne left, $0, $Lcopy_next)
        LINE(  sq bytes, -16(dstArgs))
        LINE(nop)
        LINE(nop)
        LINE(_maxval:)
        LINE(.word 0x00ff00ff)
        LINE(.word 0x00ff00ff)
        LINE(.word 0x00ff00ff)
        LINE(.word 0x00ff00ff)
        LINE(.set reorder)
    );
#undef dstArgs
#undef srcArgs
#undef left
#undef address
#undef limit
#undef pixels0
#undef pixels1
#undef bytes
}

void _ipuSetMpeg1(int mpeg1)
{
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_MP1_SHIFT)) | (mpeg1 << IPU_CTRL_MP1_SHIFT);
}

/* Waits for the IPU to finish BDEC on the macroblock, feeding it when its input runs dry, and resets it when
   it reports an error. Returns 0 when the stream is aborted or the macroblock is in error. */
int _waitBdec(_sceMpegDecoder *dec)
{
    int ok = 1;
    sceMpegCbData cbdata;
    sceMpegCbData cbdma;
    long long top;
    unsigned int bp;

    _sceMpegWaitIpuIdle(dec);
    while (D3_QWC != 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (D4_QWC == 0 && !(D4_CHCR & D_CHCR_STR)) {
            cbdata.type = sceMpegCbNodata;
            _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
        }
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
    }
    /* the next bits, 32 or, if IPU_TOP's top bit is set, only those to the end of the present word */
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    dec->bit_count = top < 0 ? ((bp & IPU_BP_BIT_IN_WORD) ? 32 - (bp & IPU_BP_BIT_IN_WORD) : 0) : 32;
    if (IPU_CTRL & IPU_CTRL_ECD) {
        _sceMpegError(dec, "Error code detected(BDEC)");
        cbdma.type = sceMpegCbStopDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        IPU_CTRL = IPU_CTRL_RST;
        cbdma.type = sceMpegCbRestartDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        {
            int intr = DIntr();
            D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
            D3_CHCR = 0;
            D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
            if (intr) {
                EIntr();
            }
        }
        ok = 0;
        D3_QWC = 0;
    }
    return ok;
}

static int _getDmvector(_sceMpegDecoder *dec)
{
    int dmvector = _ipuVdec(dec, VDEC_DMVECTOR);

    return dmvector;
}

/* Dual prime (7.6.3.6): the vectors to the fields of the other parity, from the one in the stream and the difference.
 * The last term corrects for half a line between the fields. In a frame picture DMV[0] predicts the top field and
 * DMV[1] the bottom field. */
void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy)
{
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        if (dec->top_field_first) {
            DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == MPEG_TOP_FIELD)
            DMV[0][1]--;
        else
            DMV[0][1]++;
    }
}

/* How far the next macroblock lies behind the last one, in macroblocks: a code of 1 to 33, with 33 more for each escape
 * code before it; stuffing codes count nothing. An invalid code sets dec->error and gives 1. */
int _getMacroblockAddressIncrement(_sceMpegDecoder *dec)
{
    int increment = 0;
    unsigned int code;
    int more;
    unsigned int bits;

    do {
        code = _ipuVdec(dec, VDEC_MBAI);
        switch (code) {
        case MBAI_STUFFING:
            more = 1;
            break;
        case MBAI_ESCAPE:
            more = 1;
            increment += MBAI_ESCAPE_STEP;
            break;
        case 0:
            bits = _ipuShowBits(dec, MPEG1_STUFFING_BITS);
            if (dec->mpeg2 && bits == MPEG1_STUFFING_CODE) {
                _ipuFlushBits(dec, MPEG1_STUFFING_BITS);
                more = 1;
                break;
            }
            _sceMpegError1(dec, "Invalid macroblock_address_increment code(0x%08x)", code);
            dec->error = 1;
            return 1;
        default:
            increment += code;
            more = 0;
            break;
        }
    } while (more);
    return increment;
}

int _slice0(_sceMpegDecoder *dec, int MBAmax);

/* Decodes the picture's slices. 1: decoded; 0 with the reason in the log otherwise; 4: aborted. */
int _pictureData(_sceMpegDecoder *dec)
{
    int MBAmax;
    int ret;

    dec->mb_buffer = 0;
    MBAmax = dec->mb_width * dec->mb_height;
    dec->mb_count = 0;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        MBAmax >>= 1;
    }
    do {
        ret = _slice0(dec, MBAmax);
    } while (ret == SLICE_RESYNC || ret == SLICE_ENDED);
    _sceMpegWaitIpuIdle(dec);
    if (!_waitBdec(dec)) {
        if (dec->abort) {
            return SLICE_ABORTED;
        }
        ret = SLICE_GIVE_UP;
    }
    while (D_CHCR_RUNNING(D9_CHCR))
        ;
    if (ret == SLICE_PICTURE_DONE) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    if (ret == SLICE_RESYNC || ret == SLICE_GIVE_UP) {
        _sceMpegError(dec, "= Skip to the next picture =");
    }
    return ret == SLICE_PICTURE_DONE;
}

/* The slice header up to the first macroblock: its address and a cleared set of motion predictors. Returns 0 or the
 * SLICE_* answer that ends the slice. */
int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2])
{
    int slice_vertical_position_extension;
    unsigned int code;

    dec->error = 0;
    _nextStartCode(dec);
    code = _ipuShowBits(dec, 32);
    if (code < SLICE_START_CODE_MIN || code > SLICE_START_CODE_MAX) {
        _sceMpegError1(dec, "slice_start_code(0x%08x) out of range", code);
        return SLICE_GIVE_UP;
    }
    _ipuFlushBits(dec, 32);
    slice_vertical_position_extension = _sliceHeader(dec);
    *MBAinc = _getMacroblockAddressIncrement(dec);
    if (dec->error) {
        _sceMpegError(dec, "_sliceA0(): error happens");
        return SLICE_RESYNC;
    }
    *MBA = (((slice_vertical_position_extension << 7) + (code & 0xff) - 1) * dec->mb_width + *MBAinc) - 1;
    *MBAinc = 1; /* the first macroblock of a slice is never skipped */
    dec->dc_reset = 1;
    PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    return 0;
}

int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int motion_vertical_field_select[2][2],
             int *macroblock_type);
int _decMB0(_sceMpegDecoder *dec, int *macroblock_type, int *motion_type, int *dct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int dmvector[2]);

/* Decodes one slice; returns a SLICE_* answer. */
int _slice0(_sceMpegDecoder *dec, int MBAmax)
{
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0)
        return ret;
    dec->error = 0;

    for (;;) {
        if (MBA >= MBAmax)
            return SLICE_PICTURE_DONE;

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdec(dec))
            return dec->abort == 0 ? SLICE_GIVE_UP : SLICE_ABORTED;

        if (MBAinc == 0) {
            if (!_ipuShowBits(dec, START_CODE_ZEROS) || dec->error) {
                dec->error = 0;
                return SLICE_ENDED;
            } else {
                MBAinc = _getMacroblockAddressIncrement(dec);
                if (dec->error) {
                    dec->error = 0;
                    return SLICE_RESYNC;
                }
            }
        }

        if (MBA >= MBAmax) {
            _sceMpegError(dec, "Too many macroblocks in picture");
            return SLICE_GIVE_UP;
        }

        if (MBAinc == 1) {
            if (!_decMB0(dec, &macroblock_type, &motion_type, &dct_type, PMV, motion_vertical_field_select,
                         dmvector)) {
                dec->error = 0;
                return SLICE_RESYNC;
            }
        } else {
            if (!_skipMB0(dec, PMV, &motion_type, motion_vertical_field_select, &macroblock_type)) {
                dec->error = 0;
                return SLICE_GIVE_UP;
            }
        }

        if (!_motionCompensation(dec, MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select,
                                 dmvector)) {
            dec->error = 0;
            return SLICE_GIVE_UP;
        }

        if (MBA)
            _doMC(dec, dec->mb_buffer ^ 1);
        MBA++;
        dec->mb_buffer ^= 1;
        MBAinc--;
    }
}

/* A skipped macroblock (7.6.6): no coefficients, and the prediction carries over (reset in P pictures). */
int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int motion_vertical_field_select[2][2],
             int *macroblock_type)
{
    int ok = 1;

    dec->spr[dec->mb_buffer].empty = 1;
    dec->dc_reset = 1;
    if (dec->picture_coding_type == P_TYPE) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    }
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        *motion_type = MC_FRAME;
    } else {
        *motion_type = MC_FIELD;
        motion_vertical_field_select[0][0] = motion_vertical_field_select[0][1] =
            dec->picture_structure == MPEG_BOTTOM_FIELD;
    }
    if (dec->picture_coding_type == I_TYPE) {
        _sceMpegError(dec, "skiped macroblock in I picure is not allowed");
        ok = 0;
    }
    *macroblock_type &= ~MACROBLOCK_INTRA;
    return ok;
}

void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int motion_vertical_field_select[2][2],
                    int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);

/* The macroblock modes (6.3.17.1) and motion vectors, then the IPU's BDEC of its coefficients. */
int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector)
{
    int macroblock_type;
    int motion_vector_count, mv_format, dmv, mvscale, dct_type;

    IPU_CTRL = (IPU_CTRL & ~(7 << IPU_CTRL_PCT_SHIFT)) | (dec->picture_coding_type << IPU_CTRL_PCT_SHIFT);
    macroblock_type = *pmacroblock_type = _ipuVdec(dec, VDEC_MB_TYPE);
    if (macroblock_type == 0) {
        _sceMpegError(dec, "Invalid macroblock_type code: 0");
        dec->error = 1;
        return 0;
    }

    if (macroblock_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD)) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE && dec->frame_pred_frame_dct)
            *pmotion_type = MC_FRAME;
        else
            *pmotion_type = _ipuGetBits(dec, MOTION_TYPE_BITS);
    } else if ((macroblock_type & MACROBLOCK_INTRA) && dec->concealment_motion_vectors) {
        *pmotion_type = (dec->picture_structure == MPEG_FRAME_PICTURE) ? MC_FRAME : MC_FIELD;
    }

    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        motion_vector_count = (*pmotion_type == MC_FIELD) ? 2 : 1;
        mv_format = (*pmotion_type == MC_FRAME) ? MV_FRAME : MV_FIELD;
    } else {
        mv_format = MV_FIELD;
        motion_vector_count = (*pmotion_type == MC_16X8) ? 2 : 1;
    }
    dmv = (*pmotion_type == MC_DMV);
    mvscale = (mv_format == MV_FIELD && dec->picture_structure == MPEG_FRAME_PICTURE);
    dct_type = (dec->picture_structure == MPEG_FRAME_PICTURE) && (!dec->frame_pred_frame_dct)
                       && (*pmacroblock_type & (MACROBLOCK_INTRA | MACROBLOCK_PATTERN))
                   ? _ipuGetBits(dec, 1)
                   : 0;
    *pdct_type = dct_type;

    if (*pmacroblock_type & MACROBLOCK_QUANT)
        dec->quantiser_scale_code = _ipuGetBits(dec, QUANTISER_SCALE_BITS);

    if ((*pmacroblock_type & MACROBLOCK_MOTION_FORWARD)
        || ((*pmacroblock_type & MACROBLOCK_INTRA) && dec->concealment_motion_vectors)) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 0, motion_vector_count, mv_format,
                           dec->f_code[0][0] - 1, dec->f_code[0][1] - 1, dmv, mvscale);
        else
            _motionVector(dec, PMV[0][0], dmvector, dec->forward_f_code - 1, dec->forward_f_code - 1, 0, 0,
                          dec->full_pel_forward_vector);
    }
    if (dec->error)
        return 0;

    if (*pmacroblock_type & MACROBLOCK_MOTION_BACKWARD) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 1, motion_vector_count, mv_format,
                           dec->f_code[1][0] - 1, dec->f_code[1][1] - 1, 0, mvscale);
        else
            _motionVector(dec, PMV[0][1], dmvector, dec->backward_f_code - 1, dec->backward_f_code - 1, 0, 0,
                          dec->full_pel_backward_vector);
    }
    if (dec->error)
        return 0;

    if ((*pmacroblock_type & MACROBLOCK_INTRA) && dec->concealment_motion_vectors)
        _ipuFlushBits(dec, 1); /* marker bit */

    if (*pmacroblock_type & (MACROBLOCK_INTRA | MACROBLOCK_PATTERN)) {
        _sprClear(dec->spr[dec->mb_buffer].dst, MB_COEFFICIENT_BYTES);
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_BDEC | ((*pmacroblock_type & MACROBLOCK_INTRA) << IPU_BDEC_INTRA_SHIFT)
                             | (dec->dc_reset << IPU_BDEC_DC_RESET_SHIFT) | (*pdct_type << IPU_BDEC_DCT_TYPE_SHIFT)
                             | (dec->quantiser_scale_code << IPU_BDEC_QUANTISER_SHIFT));
    } else {
        dec->spr[dec->mb_buffer].empty = 1;
    }
    dec->dc_reset = 0;
    if (dec->error)
        return 0;

    if (!(*pmacroblock_type & MACROBLOCK_INTRA))
        dec->dc_reset = 1;

    if ((*pmacroblock_type & MACROBLOCK_INTRA) && !dec->concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }

    /* a macroblock of a P picture without a vector is predicted with a zero one (7.6.3.5) */
    if (dec->picture_coding_type == P_TYPE && !(*pmacroblock_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_INTRA))) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (dec->picture_structure == MPEG_FRAME_PICTURE)
            *pmotion_type = MC_FRAME;
        else {
            *pmotion_type = MC_FIELD;
            motion_vertical_field_select[0][0] = (dec->picture_structure == MPEG_BOTTOM_FIELD);
        }
    }
    return 1;
}

/* Adds a decoded vector component to its predictor and wraps it into the range of its f_code (7.6.3.1). */
static void _decodeMotionVector(int *pred, int r_size, int motion_code, int motion_residual, int full_pel_vector)
{
    int lim, vec;

    lim = 16 << r_size;
    vec = full_pel_vector ? (*pred >> 1) : (*pred);

    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vec >= lim)
            vec -= lim + lim;
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vec < -lim)
            vec += lim + lim;
    }
    *pred = full_pel_vector ? (vec << 1) : vec;
}

/* One macroblock's vectors in one direction, `s`: 0 forward, 1 backward (6.2.5.2). PMV is indexed by first and second
 * vector, direction, and horizontal and vertical. */
void _motionVectors(_sceMpegDecoder *dec, int PMV[2][2][2], int *dmvector, int motion_vertical_field_select[2][2],
                    int s,
                    int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale)
{
    if (motion_vector_count == 1) {
        if (mv_format == MV_FIELD && !dmv) {
            motion_vertical_field_select[1][s] = motion_vertical_field_select[0][s] = _ipuGetBits(dec, 1);
        }
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        motion_vertical_field_select[0][s] = _ipuGetBits(dec, 1);
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        motion_vertical_field_select[1][s] = _ipuGetBits(dec, 1);
        _motionVector(dec, PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector)
{
    int motion_code, motion_residual;

    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? _ipuGetBits(dec, h_r_size) : 0;
    _decodeMotionVector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);

    if (dmv)
        dmvector[0] = _getDmvector(dec);

    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? _ipuGetBits(dec, v_r_size) : 0;

    if (mvscale)
        PMV[1] >>= 1;

    _decodeMotionVector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);

    if (mvscale)
        PMV[1] <<= 1;

    if (dmv)
        dmvector[1] = _getDmvector(dec);
}

void _ipuCommand(_sceMpegDecoder *dec, unsigned int cmd)
{
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> IPU_CMD_NUMBER_SHIFT];
}

/* Waits out the IPU's current command; an abort stops it instead. */
void _sceMpegWaitIpuIdle(_sceMpegDecoder *dec)
{
    int polls = 0;

    while ((IPU_CTRL & (IPU_CTRL_BUSY | IPU_CTRL_ECD)) == IPU_CTRL_BUSY) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
}

/* Waits for IPU_CMD's result to be valid and returns it (bit 63 is the busy flag). */
static long long _ipuWaitResult(_sceMpegDecoder *dec)
{
    long long result;
    int polls = 0;

    while ((result = IPU_CMD64) < 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
    return result;
}

/* Decodes one variable-length code with the IPU's VDEC table `table`; the bits after it are cached. */
int _ipuVdec(_sceMpegDecoder *dec, int table)
{
    long long result;
    long long top;
    unsigned int bp;
    int cmd;
    int polls = 0;

    IPU_WAIT(dec);
    cmd = (table << IPU_VDEC_TABLE_SHIFT) | IPU_VDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> IPU_CMD_NUMBER_SHIFT];
    while ((result = IPU_CMD64) < 0) {
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
        if (polls++ > POLLS_PER_NODATA) {
            polls = 0;
            _sceMpegDispatchMpegCbNodata(dec->mp);
        }
    }
    /* the next bits, as in _waitBdec */
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    if (top < 0) {
        dec->bit_count = -(bp & IPU_BP_BIT_IN_WORD) & IPU_BP_BIT_IN_WORD;
    } else {
        dec->bit_count = 32;
    }
    dec->error = (int)result == 0;
    return (short)result;
}

/* The next `n` bits of the stream, which stay there. */
unsigned int _ipuShowBits(_sceMpegDecoder *dec, int n)
{
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_WAIT(dec);
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> IPU_CMD_NUMBER_SHIFT];
        dec->bits = _ipuWaitResult(dec);
        dec->bit_count = 32;
    }
    return dec->bits >> (32 - n);
}

/* Skips `n` bits and keeps the 32 that follow at hand. */
void _ipuFlushBits(_sceMpegDecoder *dec, int n)
{
    unsigned int cmd;

    IPU_WAIT(dec);
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> IPU_CMD_NUMBER_SHIFT];
    dec->bits = _ipuWaitResult(dec);
    dec->bit_count = 32;
}

/* Takes the next `n` bits off the stream. */
unsigned int _ipuGetBits(_sceMpegDecoder *dec, int n)
{
    unsigned int cmd;
    unsigned int val;

    IPU_WAIT(dec);
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> IPU_CMD_NUMBER_SHIFT];
        dec->bits = _ipuWaitResult(dec);
    }
    val = dec->bits >> (32 - n);
    dec->bit_count = 32;
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> IPU_CMD_NUMBER_SHIFT];
    dec->bits = _ipuWaitResult(dec);
    return val;
}
