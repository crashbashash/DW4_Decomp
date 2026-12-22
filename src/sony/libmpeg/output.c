/* output.c - handing a finished picture to the program: its time stamps, and its pixels copied or converted into
 * the image buffer (libmpeg.a output.o). */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"
#include <stdio.h>
#include "dw4/support/softfloat.h"

/* The fields a frame is shown for, by bits 5 to 8 of its flags: repeat_first_field, top_field_first,
 * progressive_frame and progressive_sequence. */
static unsigned int _fieldCounts[16] = {2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6};

int _checkImageBuffer(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    char message[256];
    int fits;

    if (dec->image_height) {
        fits = dec->image_width >= picture->width && dec->image_height >= picture->height;
    } else {
        fits = dec->image_size >= picture->mb_width * picture->mb_height;
    }
    if (!fits) {
        sprintf(message, "Too small buffer size for %dx%d picture\n", picture->width, picture->height);
        _sceMpegError(dec, message);
    }
    return fits;
}

/* Copies a raw 8-bit picture to the image buffer through the scratchpad, one macroblock column at a time. */
void _cpr8(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    int fields;
    unsigned int src = DMA_ADDR(picture->base);
    unsigned int dst = DMA_ADDR(dec->image_buff);
    unsigned int out;
    int srcstep, dststep, qwc;
    int field, column, intr;

    if (dec->picture_structure == MPEG_FRAME_PICTURE || dec->image_height == 0) {
        srcstep = picture->mb_height * MB_BYTES;
        qwc = srcstep >> 4;
        if (dec->image_height) {
            dststep = (dec->image_height >> 4) * MB_BYTES;
        } else {
            dststep = srcstep;
        }
        fields = 1;
    } else {
        dststep = (dec->image_height >> 4) * (MB_BYTES / 2);
        srcstep = (picture->mb_height >> 1) * MB_BYTES;
        fields = 2;
        qwc = srcstep >> 4;
    }
    for (field = 0; field < fields; field++) {
        out = dst;
        for (column = 0; column < picture->mb_width; column++) {
            intr = DIntr();
            D9_SADR = 0;
            D9_MADR = src;
            D9_QWC = qwc;
            D9_CHCR = D_CHCR_STR | D_CHCR_DIR;
            if (intr) {
                EIntr();
            }
            while (D9_CHCR & D_CHCR_STR);
            intr = DIntr();
            D8_SADR = 0;
            D8_MADR = out;
            D8_QWC = qwc;
            D8_CHCR = D_CHCR_STR;
            if (intr) {
                EIntr();
            }
            while (D8_CHCR & D_CHCR_STR);
            while (D8_QWC);
            out += dststep;
            src += srcstep;
        }
        dst += dec->image_size * (MB_BYTES / 2);
    }
}

/* A picture has been put out: sceMpegGetPicture returns to its caller (stopped). seq_state is 0 until a picture is
 * decoded and 2 from the first one put out, at which mp->frameCount begins to count. */
void _endPicture(_sceMpegDecoder *dec) {
    if (dec->seq_state != 2) {
        dec->seq_state = 2;
        dec->first_frame_no = dec->frame_no;
    }
    dec->stopped = 1;
}

/* where sceMpeg's flags hold what the picture's headers say; the lowest three bits are its coding type */
#define FLAG_PICTURE_STRUCTURE_SHIFT 3
#define FLAG_REPEAT_FIRST_FIELD_SHIFT 5
#define FLAG_TOP_FIELD_FIRST_SHIFT 6
#define FLAG_PROGRESSIVE_FRAME_SHIFT 7
#define FLAG_PROGRESSIVE_SEQUENCE_SHIFT 8

/* The time stamps and flags of a picture: a picture without its own pts gets one from the last pts
 * and the default gap, and a pts set through _sceMpegSetPtm replaces it once. */
void _pictureTimeStamp(_sceMpegDecoder *dec, _sceMpegPicture *picture, long *pts, long *dts, long *flags) {
    if (dec->has_pts_gap && picture->pts < 0 && dec->last_pts >= 0) {
        int half = dec->half_field;
        int count = dec->field_count;
        int odd = count & 1;
        int carry = odd & (dec->pts_gap & 1) & (half & 1);
        *pts = dec->last_pts + ((int)((dec->pts_gap * count) >> 1) + carry);
        if (odd & dec->pts_gap) {
            dec->half_field = half + 1;
        }
    } else {
        *pts = picture->pts;
    }
    if (dec->ptm_state == PTM_DUE && dec->ptm >= 0) {
        *pts = dec->ptm;
        dec->ptm_state = PTM_NONE;
        dec->ptm = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->progressive_sequence << FLAG_PROGRESSIVE_SEQUENCE_SHIFT
           | (long)picture->progressive_frame << FLAG_PROGRESSIVE_FRAME_SHIFT
           | (long)picture->top_field_first << FLAG_TOP_FIELD_FIRST_SHIFT
           | (long)picture->repeat_first_field << FLAG_REPEAT_FIRST_FIELD_SHIFT
           | (long)picture->picture_structure << FLAG_PICTURE_STRUCTURE_SHIFT | picture->picture_coding_type;
}

/* A frame goes out: its time stamps and flags to the caller's sceMpeg, its size and centre offsets to the decoder,
 * which the caller asks for them, then its pixels into the image buffer, converted to RGB or as they are. */
void _outputFrame(_sceMpegDecoder *dec, _sceMpegPicture *picture, int frameNo) {
    sceMpeg *mp;

    mp = dec->mp;
    _pictureTimeStamp(dec, picture, &mp->pts, &mp->dts, (long *)&mp->flags);
    mp = dec->mp;
    dec->last_pts = mp->pts;
    dec->field_count = _fieldCounts[(int)((long)mp->flags >> FLAG_REPEAT_FIRST_FIELD_SHIFT) & 0xF];
    dec->disp_width = picture->disp_width;
    dec->disp_height = picture->disp_height;
    dec->center_offsets[0] = picture->center_offsets[0];
    dec->center_offsets[1] = picture->center_offsets[1];
    dec->center_offsets[2] = picture->center_offsets[2];
    dec->center_offsets[3] = picture->center_offsets[3];
    dec->center_offsets[4] = picture->center_offsets[4];
    dec->center_offsets[5] = picture->center_offsets[5];
    if (_checkImageBuffer(dec, picture) && picture->decoded == 1) {
        if (dec->rgb32) {
            _cscStoreImage(dec, picture);
        } else {
            _cpr8(dec, picture);
        }
        _endPicture(dec);
    }
}

/* Two field pictures go out as one frame: the stamps of the one shown first in pts, dts and flags, those of the
 * other in pts2nd, dts2nd and flags2nd, each centre offset from the field that carries it. The field decoded last is
 * still the decoder's current one: when that is the bottom field, the top one came first. */
void _outputFieldPair(_sceMpegDecoder *dec, _sceMpegPicture *top, _sceMpegPicture *bottom, int frameNo) {
    _sceMpegPicture *first;
    _sceMpegPicture *second;
    int topFirst = 0; /* as a bit of the flags */

    if (dec->picture_structure == MPEG_BOTTOM_FIELD) {
        first = top;
        second = bottom;
        topFirst = 1 << FLAG_TOP_FIELD_FIRST_SHIFT;
    } else {
        first = bottom;
        second = top;
    }
    _pictureTimeStamp(dec, first, &dec->mp->pts, &dec->mp->dts, (long *)&dec->mp->flags);
    dec->last_pts = dec->mp->pts;
    dec->field_count = 1;
    _pictureTimeStamp(dec, second, &dec->mp->pts2nd, &dec->mp->dts2nd, (long *)&dec->mp->flags2nd);
    dec->last_pts = dec->mp->pts2nd;
    dec->field_count = 1;
    dec->disp_width = first->disp_width;
    dec->mp->flags |= topFirst;
    dec->mp->flags2nd |= topFirst;
    dec->disp_height = first->disp_height;
    dec->center_offsets[0] = first->center_offsets[0];
    dec->center_offsets[1] = second->center_offsets[1];
    dec->center_offsets[3] = first->center_offsets[3];
    dec->center_offsets[4] = second->center_offsets[4];
    if (_checkImageBuffer(dec, top) && top->decoded == 1 && bottom->decoded == 1) {
        /* for the output the pair is one picture, twice as many macroblocks high as a field */
        top->mb_height *= 2;
        if (dec->rgb32) {
            _cscStoreImage(dec, top);
        } else {
            _cpr8(dec, top);
        }
        top->mb_height >>= 1;
        _endPicture(dec);
    }
}
