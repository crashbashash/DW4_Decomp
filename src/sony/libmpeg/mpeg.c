/* libmpeg's public calls: setting up a stream over its work area, feeding it data, decoding pictures
   into the caller's buffer, and the callbacks; with the work-area allocator and the decode loop. */
#include "dw4/sony/eeregs.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"
#include <string.h>

/* the scratchpad: two halves for macroblocks, then the motion compensation's work area */
#define SPR 0x70000000
#define SPR_HALF_BYTES (4 * MC_FETCH_BYTES + MB_COEFFICIENT_BYTES)

int sceMpegReset(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
void _sceMpegAlalcInit(_sceMpegAlalc *alalc, char *start, int size);
void _sceMpegAlalcSetDynamic(_sceMpegAlalc *alalc);
int _getpic(sceMpeg *mp);
int _decodeOrSkip(sceMpeg *mp, int count, int limit);
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
int _decodeOrSkipField(sceMpeg *mp, int count, int limit);
int _sceMpegFlush(sceMpeg *mp);
void _setMpeg1(_sceMpegDecoder *dec);
void _initSpr(_sceMpegDecoder *dec);
void _clearEach(_sceMpegDecoder *dec);

/* Stops the IPU's two DMA channels with the DMA controller suspended, then sets up libipu. */
int sceMpegInit(void)
{
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D3_CHCR &= ~D_CHCR_STR;
    D4_CHCR &= ~D_CHCR_STR;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) {
        EIntr();
    }
    D3_QWC = 0;
    D4_QWC = 0;
    sceIpuInit();
    return 1;
}

/* Lays the decoder out at the start of the work area, gives the rest to its allocator and sets every field to its first
 * state. Returns 1, or 0 if the area is too small. */
int sceMpegCreate(sceMpeg *mp, unsigned char *work_area, int work_area_size)
{
    _sceMpegDecoder *dec;
    int size;

    /* the decoder on the next multiple of 4 */
    memset(work_area, 0, work_area_size);
    dec = (_sceMpegDecoder *)(((unsigned int)work_area + 3) / 4 * 4);
    size = work_area_size - ((unsigned char *)dec - work_area);
    if ((unsigned int)size < sizeof(_sceMpegDecoder)) {
        _sceMpegError(dec, "The size of work area is too small");
        return 0;
    }
    mp->sys = dec;
    _sceMpegAlalcInit(&dec->alalc, (char *)dec + sizeof(_sceMpegDecoder), size - sizeof(_sceMpegDecoder));

    /* what the caller sees: no picture yet, no time stamps */
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;

    /* the picture's size and place on the screen, and the buffer it is put out to */
    dec->center_offsets[0] = 0;
    dec->center_offsets[1] = 0;
    dec->center_offsets[2] = 0;
    dec->center_offsets[3] = 0;
    dec->center_offsets[4] = 0;
    dec->center_offsets[5] = 0;
    dec->disp_width = 0;
    dec->disp_height = 0;
    dec->first_picture_structure = 0;
    dec->image_buff = 0;
    dec->image_width = 0;
    dec->image_height = 0;
    dec->image_size = 0;
    dec->set_broken_link = 0;
    dec->ptm_state = PTM_NONE;
    dec->ptm = -1;

    dec->callbacks[sceMpegCbError].func = 0;
    dec->callbacks[sceMpegCbNodata].func = 0;
    dec->callbacks[sceMpegCbStopDMA].func = _sceMpegDefaultStopDMA;
    dec->callbacks[sceMpegCbRestartDMA].func = _sceMpegDefaultRestartDMA;
    dec->callbacks[sceMpegCbBackground].func = 0;
    dec->callbacks[sceMpegCbTimeStamp].func = 0;
    dec->callbacks[sceMpegCbStr].func = 0;

    /* nothing in the library uses these two */
    dec->spare_buffer = _sceMpegAlalcAlloc(dec, &dec->alalc, 2048, 8);
    dec->spare = 0;
    /* the frame buffers come with the first sequence header (_initSeq) */
    dec->frame_buffers[0] = 0;
    dec->frame_buffers[1] = 0;
    dec->frame_buffers[2] = 0;
    dec->has_pts_gap = 0;
    dec->pts_gap = 0;
    dec->last_pts = -1;
    dec->field_count = 0;
    dec->half_field = 0;
    dec->first_frame_no = 0;
    /* no limit on the pictures decoded */
    dec->ni = -1;
    dec->np = -1;
    dec->nb = -1;
    dec->mp = mp;
    dec->rgb32 = 1;
    _initSpr(dec);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);

    /* three pictures each for frames, top fields and bottom fields: the older and the newer reference, and the B
     * picture */
    dec->slots[SLOT_FRAME].ref_image = &dec->pictures[0];
    dec->slots[SLOT_FRAME].prev_image = &dec->pictures[1];
    dec->slots[SLOT_FRAME].image = &dec->pictures[2];
    dec->slots[SLOT_TOP].ref_image = &dec->pictures[3];
    dec->slots[SLOT_TOP].prev_image = &dec->pictures[4];
    dec->slots[SLOT_TOP].image = &dec->pictures[5];
    dec->slots[SLOT_BOTTOM].ref_image = &dec->pictures[6];
    dec->slots[SLOT_BOTTOM].prev_image = &dec->pictures[7];
    dec->slots[SLOT_BOTTOM].image = &dec->pictures[8];
    _sceMpegAlalcSetDynamic(&dec->alalc);

    dec->true_framenum_max = -1;
    dec->temporal_reference_gop_reset = 0;
    dec->temporal_reference_base = 0;
    dec->mc_work = SPR + 2 * SPR_HALF_BYTES;
    return 1;
}

int sceMpegDelete(sceMpeg *mp)
{
    return 1;
}

/* The IPU reads whole quadwords: the size and four bytes more are rounded up to them. */
int sceMpegAddBs(sceMpeg *mp, unsigned char *bs, int size)
{
    _sendDataToIPU(mp->sys, bs, (size + 19) / 16 * 16);
    return 1;
}

/* Decodes the next picture into the buffer as RGB32. */
int sceMpegGetPicture(sceMpeg *mp, unsigned int image, int image_size)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (unsigned int)UNCACHED(DMA_ADDR(image));
    dec->rgb32 = 1;
    dec->image_buff = image;
    dec->image_size = image_size;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

/* Decodes the next picture into the buffer as raw 8-bit macroblocks. */
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int image, int image_size)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (unsigned int)UNCACHED(DMA_ADDR(image));
    dec->image_size = image_size;
    dec->image_buff = image;
    dec->rgb32 = 0;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

/* As sceMpegGetPictureRAW8, into a buffer of the given size in macroblocks. */
int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int image, int mb_width, int mb_height)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (unsigned int)UNCACHED(DMA_ADDR(image));
    dec->image_buff = image;
    dec->image_height = mb_height << 4;
    dec->image_size = mb_width * mb_height;
    dec->image_width = mb_width << 4;
    dec->rgb32 = 0;
    return _getpic(mp);
}

/* _getpic and the IPU waits stop at the flag; the stream must be set up again after it. */
void sceMpegGetPictureAbort(sceMpeg *mp)
{
    mp->sys->abort = 1;
}

/* Limits what is decoded: after each I picture only the first np P pictures and the first nb B pictures, and I pictures
 * themselves only if ni is not 0. -1 decodes them all. */
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->ni = ni;
    dec->np = np;
    dec->nb = nb;
}

/* Reads back the limits sceMpegSetDecodeMode has set, for I, P and B pictures; -1 is none. */
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    _sceMpegDecoder *dec = mp->sys;

    *ni = dec->ni;
    *np = dec->np;
    *nb = dec->nb;
}

int sceMpegIsEnd(sceMpeg *mp)
{
    return mp->sys->is_end;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    return mp->sys->ref_count == 0;
}

int sceMpegReset(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->abort = 0;
    dec->is_end = 0;
    dec->ref_count = 0;
    dec->seq_state = 0;
    mp->frameCount = 0;
    dec->first_frame_no = 0;
    dec->last_pts = -1;
    _clearEach(dec);
    dec->frame_no = 0;
    _setMpeg1(dec);
    return 1;
}

/* Marks the reference pictures of every picture structure as not decoded. */
int sceMpegClearRefBuff(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;

    if (dec->slots[SLOT_FRAME].ref_image) {
        dec->slots[SLOT_FRAME].ref_image->decoded = 0;
    }
    if (dec->slots[SLOT_TOP].ref_image) {
        dec->slots[SLOT_TOP].ref_image->decoded = 0;
    }
    if (dec->slots[SLOT_BOTTOM].ref_image) {
        dec->slots[SLOT_BOTTOM].ref_image->decoded = 0;
    }
    if (dec->slots[SLOT_FRAME].prev_image) {
        dec->slots[SLOT_FRAME].prev_image->decoded = 0;
    }
    if (dec->slots[SLOT_TOP].prev_image) {
        dec->slots[SLOT_TOP].prev_image->decoded = 0;
    }
    if (dec->slots[SLOT_BOTTOM].prev_image) {
        dec->slots[SLOT_BOTTOM].prev_image->decoded = 0;
    }
    return 1;
}

/* Registers the callback with the caller's $gp, which the dispatch restores around the call. */
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback callback, void *anyData)
{
    _sceMpegDecoder *dec = mp->sys;
    sceMpegCallback old = dec->callbacks[type].func;

    dec->callbacks[type].func = callback;
    dec->callbacks[type].data = anyData;
    dec->callbacks[type].gp = GetGp();
    return old;
}

/* Calls the stream's callback for the record's type under the $gp it was registered with. */
int _sceMpegDispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata)
{
    _sceMpegDecoder *dec;
    sceMpegCallback callback;
    void *gp;
    int result = 0;

    if (mp != 0 && (dec = mp->sys) != 0) {
        callback = dec->callbacks[cbdata->type].func;
        if (callback != 0) {
            gp = SetGp(dec->callbacks[cbdata->type].gp);
            result = callback(mp, cbdata, dec->callbacks[cbdata->type].data);
            __asm__("move $28, %0" : : "r"(gp));
        }
    }
    return result;
}

int _sceMpegDispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cbdata;

    cbdata.type = sceMpegCbNodata;
    _sceMpegDispatchMpegCallback(mp, &cbdata);
    return 1;
}

/* The pts gap added for each displayed field when the stream gives no pts. */
int sceMpegSetDefaultPtsGap(sceMpeg *mp, long pts_gap)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->has_pts_gap = 1;
    dec->pts_gap = pts_gap;
    return 1;
}

int sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->has_pts_gap = 0;
    dec->pts_gap = 0;
    return 1;
}

int sceMpegSetImageBuff(sceMpeg *mp, void *image_buff)
{
    mp->sys->image_buff = (unsigned int)image_buff;
    return 1;
}

int sceMpegDispWidth(sceMpeg *mp)
{
    return mp->sys->disp_width;
}

int sceMpegDispHeight(sceMpeg *mp)
{
    return mp->sys->disp_height;
}

int *sceMpegDispCenterOffX(sceMpeg *mp)
{
    return mp->sys->center_offsets;
}

int *sceMpegDispCenterOffY(sceMpeg *mp)
{
    return mp->sys->center_offsets;
}

int _sceMpegSetBrokenLink(sceMpeg *mp, int set_broken_link)
{
    _sceMpegDecoder *dec = mp->sys;
    int old = dec->set_broken_link;

    dec->set_broken_link = set_broken_link;
    return old;
}

/* Gives a picture still to come this time stamp instead of its own. ptm_state goes from PTM_SET to PTM_DUE when the
 * picture at hand has been put out, and the next one takes the stamp (_pictureTimeStamp). */
int _sceMpegSetPtm(sceMpeg *mp, long ptm)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->ptm = ptm;
    dec->ptm_state = PTM_SET;
    return 1;
}

void _sceMpegAlalcInit(_sceMpegAlalc *alalc, char *start, int size)
{
    alalc->size = size;
    alalc->start = start;
    alalc->cur = start;
    alalc->dynamic = start;
}

/* Allocations made after this are the stream's own, released by _sceMpegAlalcFree. */
void _sceMpegAlalcSetDynamic(_sceMpegAlalc *alalc)
{
    alalc->dynamic = alalc->cur;
}

void _sceMpegAlalcFree(_sceMpegAlalc *alalc)
{
    alalc->cur = alalc->dynamic;
}

char *_sceMpegAlalcAlloc(_sceMpegDecoder *dec, _sceMpegAlalc *alalc, int size, unsigned int align)
{
    char *p = (char *)(((unsigned int)alalc->cur + align - 1) / align * align);
    char *end = p + size;

    if (alalc->start + alalc->size >= end) {
        alalc->cur = end;
        return p;
    }
    _sceMpegError(dec, "work area size is too small");
    return 0;
}

/* The bytes left to allocate. The name is Sony's; nothing is reset. */
int _sceMpegAlalcReset(_sceMpegAlalc *alalc)
{
    return alalc->start + alalc->size - alalc->cur;
}

/* Decodes or skips pictures until one is output, the stream ends, or the stream asks to stop. */
int _getpic(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;
    int result = 0;
    int type = 1;

    dec->is_end = 0;
    if (dec->image_buff & 63) {
        _sceMpegError1(dec, "image buffer needs to be aligned to 64byte boundary(0x%08x)", dec->image_buff);
        return -1;
    }
    if (dec->abort) {
        scePrintf("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    dec->stopped = 0;
    do {
        if (result != -1) {
            do {
                type = _sceMpegNextHeader(dec);
                if (type < 0) {
                    return -1;
                }
                if (type == 0) {
                    break;
                }
                if (dec->picture_structure == dec->first_picture_structure) {
                    break;
                }
            } while (dec->mpeg2);
        }
        switch (type) {
        case 0:
            _sceMpegFlush(mp);
            dec->is_end = 1;
            break;
        case I_TYPE:
            dec->count_b = 0;
            dec->count_p = 0;
            dec->count_i = 0;
            result = _decodeOrSkip(mp, 0, dec->ni);
            dec->count_i++;
            break;
        case P_TYPE:
            result = _decodeOrSkip(mp, dec->count_p, dec->np);
            dec->count_p++;
            break;
        case B_TYPE:
        case D_TYPE:
            result = _decodeOrSkip(mp, dec->count_b, dec->nb);
            dec->count_b++;
            break;
        }
        if (dec->abort) {
            scePrintf("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (dec->stopped) {
            return 1;
        }
    } while (dec->is_end == 0);
    return 1;
}

/* A frame picture: decoded while fewer than limit of its type have been, else only its reference
   pictures move on. */
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    _sceMpegDecoder *dec = mp->sys;
    int skipped = 0;
    int result;

    if (limit == -1 || count < limit) {
        if (dec->seq_state == 0) {
            mp->frameCount = 0;
            dec->seq_state = 1;
        }
        result = _updateRefImage(dec, 0);
        result = result && _decPicture(dec);
    } else {
        result = _updateRefImage(dec, 0);
        skipped = 1;
        _sceMpegDispatchMpegCbNodata(mp);
    }
    if (dec->abort) {
        return 0;
    }
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    if (dec->picture_structure != MPEG_FRAME_PICTURE && !skipped) {
        dec->second_field = !dec->second_field;
    }
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    if (dec->second_field == 0) {
        dec->frame_no++;
        dec->ref_count++;
    }
    return result;
}

int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    if (mp->sys->picture_structure != MPEG_FRAME_PICTURE) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

/* A field picture: decodes it and the field that must follow it as one frame. */
int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    _sceMpegDecoder *dec = mp->sys;
    int decode = 0;
    int result;
    int updated;
    int second;

    dec->second_field = 0;
    if (limit == -1 || count < limit) {
        decode = 1;
    }
    if (dec->seq_state == 0) {
        mp->frameCount = 0;
        dec->seq_state = 1;
    }
    if (_updateRefImage(dec, 0) && decode) {
        _decPicture(dec);
    }
    if (dec->abort) {
        return 0;
    }
    dec->second_field = 1;
    if (!_sceMpegNextHeader(dec)) {
        _sceMpegFlush(mp);
        dec->is_end = 1;
        return 0;
    }
    second = MPEG_TOP_FIELD;
    if (dec->first_picture_structure == MPEG_TOP_FIELD) {
        second = MPEG_BOTTOM_FIELD;
    }
    if (dec->picture_structure != second) {
        return -1;
    }
    updated = 0;
    if (_updateRefImage(dec, 1)) {
        updated = 1;
    }
    result = 0;
    if (updated && decode && _decPicture(dec)) {
        result = 1;
    }
    if (dec->abort) {
        return 0;
    }
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    dec->second_field = 0;
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    dec->frame_no++;
    dec->ref_count++;
    if (!decode) {
        _sceMpegDispatchMpegCbNodata(mp);
    }
    return result;
}

/* At the end of the stream, outputs the picture still held. */
int _sceMpegFlush(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;
    int flushed = 0;

    if (dec->ref_count != 0 && dec->seq_state != 0) {
        _flushLastPicture(dec);
        flushed = 1;
        mp->frameCount = dec->frame_no - dec->first_frame_no;
        dec->ref_count = 0;
    }
    return flushed;
}

void _setMpeg1(_sceMpegDecoder *dec)
{
    dec->mpeg2 = 0;
    _ipuSetMpeg1(1);
}

void _flushLastPicture(_sceMpegDecoder *dec)
{
    int frame_no = dec->frame_no;

    if (dec->second_field) {
        _sceMpegError(dec, "the second field is missing");
    } else if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        _outputFrame(dec, dec->slots[SLOT_FRAME].prev_image, frame_no - 1);
    } else {
        _outputFieldPair(dec, dec->slots[SLOT_TOP].prev_image, dec->slots[SLOT_BOTTOM].prev_image, frame_no - 1);
    }
    dec->second_field = 0;
}

/* The two scratchpad halves macroblocks are decoded through. */
void _initSpr(_sceMpegDecoder *dec)
{
    unsigned int spr = SPR;

    _ipuSetMpeg1(1);
    dec->spr[0].src = spr;
    dec->spr[0].dst = spr + 4 * MC_FETCH_BYTES;
    dec->spr[1].src = spr + SPR_HALF_BYTES;
    dec->spr[1].dst = spr + SPR_HALF_BYTES + 4 * MC_FETCH_BYTES;
    dec->mb_buffer = 0;
}

/* Stops the IPU's DMA channels and the scratchpad channel, then resets the IPU. */
void _clearEach(_sceMpegDecoder *dec)
{
    int intr;

    dec->ipu_cmd_pending = 1;
    dec->dc_reset = 0;
    intr = DIntr();
    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D3_CHCR = 0;
    D4_CHCR = 0;
    D9_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) {
        EIntr();
    }
    D3_QWC = 0;
    D4_QWC = 0;
    D9_QWC = 0;
    IPU_CTRL = IPU_CTRL_RST;
    sceIpuSync(0, 0);
}
