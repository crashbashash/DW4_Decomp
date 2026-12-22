/* sequence.c - the sequence header and its extensions, and what follows from them: the picture buffers and the
 * quantiser matrices (libmpeg.a sequence.o). The headers and _initSeq's sizes come from mpeg2decode 1.2, as in
 * ext.c. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libkernl.h"

void _initSeq(sceMpeg *mp);
void _setFieldPointers(_sceMpegPicture *frame0, _sceMpegPicture *frame1, _sceMpegPicture *frame2,
                       _sceMpegPicture *top0, _sceMpegPicture *top1, _sceMpegPicture *top2, _sceMpegPicture *bottom0,
                       _sceMpegPicture *bottom1, _sceMpegPicture *bottom2, char *buffer0, char *buffer1, char *buffer2,
                       int width, int height);
void _loadQuantMatrix(_sceMpegDecoder *dec, unsigned int command, unsigned char *matrix);

/* profile_and_level_indication */
#define MAIN_PROFILE_HIGH_LEVEL 0x44
#define MAIN_PROFILE_MAIN_LEVEL 0x48
#define SIMPLE_PROFILE_MAIN_LEVEL 0x58
/* chroma_format 1: 4:2:0 */
#define CHROMA_420 1

/* The MPEG-2 default quantiser matrices, in zigzag order. */
static unsigned char _defIQM[64] = {
    8, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83,
};
static unsigned char _defNIQM[64] = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
};

int _setPictureSize(_sceMpegPicture *picture, int width, int height) {
    picture->width = width;
    picture->mb_width = width >> 4;
    picture->height = height;
    picture->mb_height = height >> 4;
    return 1;
}

/* sequence_header(): the sizes and rates, and the quantiser matrices loaded into the IPU from the
 * stream or from the defaults. */
void _sequenceHeader(_sceMpegDecoder *dec) {
    unsigned int bits;

    dec->first_picture_structure = 0;
    /* 12 bits width, 12 height, 4 aspect ratio, 4 frame rate */
    bits = _ipuGetBits(dec, 32);
    dec->h_size = bits >> 20;
    dec->v_size = (bits >> 8) & 0xfff;
    if (dec->v_size > 2800) _sceMpegError(dec, "vertical size > 2800");
    /* 18 bits bit rate, a marker, 10 buffer size, the constrained-parameters flag */
    bits = _ipuGetBits(dec, 30);
    dec->bit_rate = bits >> 12;
    dec->vbv_buffer_size = (bits >> 1) & 0x3ff;
    if ((dec->load_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_INTRA);
        _sceMpegWaitIpuIdle(dec);
    } else {
        _loadQuantMatrix(dec, IPU_SETIQ_INTRA, _defIQM);
    }
    if ((dec->load_non_intra_quantiser_matrix = _ipuGetBits(dec, 1)) != 0) {
        _sceMpegWaitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_NON_INTRA);
        _sceMpegWaitIpuIdle(dec);
    } else {
        _loadQuantMatrix(dec, IPU_SETIQ_NON_INTRA, _defNIQM);
    }
    _extensionAndUserData(dec);
    _initSeq(dec->mp);
}

/* matrix_coefficients: the colour conversion of ITU-R BT.470, system B and G (ISO 13818-2, table 6-9) */
#define MATRIX_BT470_BG 5
/* a frame buffer begins on a cache line */
#define FRAME_ALIGN 64

/* Sizes the pictures for the sequence just parsed and lays the three frame buffers out when they change. */
void _initSeq(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;
    int width, height;
    unsigned int bytes;

    if (!dec->mpeg2) {
        dec->progressive_sequence = 1;
        dec->chroma_format = CHROMA_420;
        dec->progressive_frame = 1;
        dec->picture_structure = MPEG_FRAME_PICTURE;
        dec->frame_pred_frame_dct = 1;
        dec->matrix_coefficients = MATRIX_BT470_BG;
    }
    /* whole macroblocks of 16 x 16 pixels; interlaced, each field has to come out whole, so the frame has an even
     * number of rows of them */
    dec->mb_width = (dec->h_size + 15) >> 4;
    dec->mb_height = dec->mpeg2 && !dec->progressive_sequence ? (dec->v_size + 31) >> 5 << 1 : (dec->v_size + 15) >> 4;
    height = dec->mb_height << 4;
    width = dec->mb_width << 4;
    if (width == mp->width && height == mp->height) {
        return;
    }
    mp->width = width;
    mp->height = height;
    bytes = (unsigned int)(width * MB_BYTES * height) / (16 * 16);
    _sceMpegAlalcFree(&dec->alalc);
    dec->frame_buffers[0] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, FRAME_ALIGN);
    dec->frame_buffers[1] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, FRAME_ALIGN);
    dec->frame_buffers[2] = _sceMpegAlalcAlloc(dec, &dec->alalc, bytes, FRAME_ALIGN);
    _setFieldPointers(&dec->pictures[0], &dec->pictures[1], &dec->pictures[2], &dec->pictures[3], &dec->pictures[4],
                      &dec->pictures[5], &dec->pictures[6], &dec->pictures[7], &dec->pictures[8],
                      dec->frame_buffers[0], dec->frame_buffers[1], dec->frame_buffers[2], width, height);
    _setPictureSize(&dec->pictures[0], width, height);
    _setPictureSize(&dec->pictures[1], width, height);
    _setPictureSize(&dec->pictures[2], width, height);
    _setPictureSize(&dec->pictures[3], width, height / 2);
    _setPictureSize(&dec->pictures[4], width, height / 2);
    _setPictureSize(&dec->pictures[5], width, height / 2);
    _setPictureSize(&dec->pictures[6], width, height / 2);
    _setPictureSize(&dec->pictures[7], width, height / 2);
    _setPictureSize(&dec->pictures[8], width, height / 2);
}

static __inline__ char *_uncached(char *p)
{
    return UNCACHED(DMA_ADDR(p));
}

/* the pixels of one field: half the frame's macroblocks of 16 x 16 */
#define FIELD_BYTES(width, height) ((width) * (height) / (2 * 16 * 16) * MB_BYTES)

/* Points the nine pictures at their pixels: three frames, their top fields in the first half of each buffer, and
 * their bottom fields in the second. */
void _setFieldPointers(_sceMpegPicture *frame0, _sceMpegPicture *frame1, _sceMpegPicture *frame2,
                       _sceMpegPicture *top0, _sceMpegPicture *top1, _sceMpegPicture *top2, _sceMpegPicture *bottom0,
                       _sceMpegPicture *bottom1, _sceMpegPicture *bottom2, char *buffer0, char *buffer1, char *buffer2,
                       int width, int height)
{
    frame0->base = _uncached(buffer0);
    frame1->base = _uncached(buffer1);
    frame2->base = _uncached(buffer2);
    top0->base = _uncached(buffer0);
    top1->base = _uncached(buffer1);
    top2->base = _uncached(buffer2);
    bottom0->base = _uncached(buffer0 + FIELD_BYTES(width, height));
    bottom1->base = _uncached(buffer1 + FIELD_BYTES(width, height));
    bottom2->base = _uncached(buffer2 + FIELD_BYTES(width, height));
}

/* Sends a 64-byte matrix to the IPU and loads it with `command`, with the stream's DMA stopped
 * around it. */
void _loadQuantMatrix(_sceMpegDecoder *dec, unsigned int command, unsigned char *matrix) {
    sceMpegCbData cbdata;
    int intr;

    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    _sceMpegWaitIpuIdle(dec);
    IPU_CMD = IPU_BCLR;
    _sceMpegWaitIpuIdle(dec);
    intr = DIntr();
    D4_MADR = DMA_ADDR(matrix);
    D4_QWC = 64 / 16;
    D4_CHCR = D_CHCR_STR | D_CHCR_DIR;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, command);
    _sceMpegWaitIpuIdle(dec);
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}

/* sequence_extension(): the stream is MPEG-2, so the IPU leaves MPEG-1 mode and the sizes and
 * rates gain their high bits. */
void _sequenceExtension(_sceMpegDecoder *dec) {
    unsigned int bits;
    unsigned int profileLevel, bitRateExt, hSizeExt, vSizeExt, vbvExt;

    dec->mpeg2 = 1;
    _ipuSetMpeg1(0);
    bits = _ipuGetBits(dec, 28);
    bitRateExt = (bits >> 1) & 0xfff;
    dec->chroma_format = (bits >> 17) & 3;
    vSizeExt = (bits >> 13) & 3;
    hSizeExt = (bits >> 15) & 3;
    if (dec->chroma_format != CHROMA_420) _sceMpegError(dec, "_chroma_format needs to be 1: 420");
    dec->progressive_sequence = (bits >> 19) & 1;
    profileLevel = bits >> 20;
    vbvExt = _ipuGetBits(dec, 16) >> 8;
    if (profileLevel != MAIN_PROFILE_MAIN_LEVEL && profileLevel != SIMPLE_PROFILE_MAIN_LEVEL
        && profileLevel != MAIN_PROFILE_HIGH_LEVEL) {
        _sceMpegError(dec, "Unsupported profile/level");
    }
    dec->h_size = (hSizeExt << 12) | (dec->h_size & 0xfff);
    dec->v_size = (vSizeExt << 12) | (dec->v_size & 0xfff);
    dec->bit_rate += bitRateExt << 18;
    dec->vbv_buffer_size += vbvExt << 10;
}

void _sequenceDisplayExtension(_sceMpegDecoder *dec) {
    _ipuGetBits(dec, 3); /* video_format */
    if (_ipuGetBits(dec, 1)) {
        _ipuGetBits(dec, 8); /* colour_primaries */
        _ipuGetBits(dec, 8); /* transfer_characteristics */
        dec->matrix_coefficients = _ipuGetBits(dec, 8);
    }
    dec->display_h_size = _ipuGetBits(dec, 14);
    _ipuGetBits(dec, 1); /* marker_bit */
    dec->display_v_size = _ipuGetBits(dec, 14);
}

void _sequenceScalableExtension(_sceMpegDecoder *dec) {
    _sceMpegError(dec, "_sequenceScalableExtension() is not implemented");
}

void _unknownExtension(_sceMpegDecoder *dec) {
    _sceMpegError(dec, "Unknown Extension");
}

void _pictureSpatialScalableExtension(_sceMpegDecoder *dec) {
    _sceMpegError(dec, "_pictureSpatialScalableExtension is not supported");
}

void _pictureTemporalScalableExtension(_sceMpegDecoder *dec) {
    _sceMpegError(dec, "_pictureTemporalScalableExtension is not supported");
}
