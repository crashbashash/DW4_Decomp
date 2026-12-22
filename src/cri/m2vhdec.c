/* CRI M2V: the headers of an MPEG-2 video stream (ISO/IEC 13818-2, 6.2.2 and 6.2.3): one parse function for each start code, and
 * parseEsc for the extensions. They fill Mpeg2Ext, whose fields have the standard's names, and count what the standard
 * forbids; a header with such an error is not used. */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"
#include <string.h>
#include "dw4/cri/cri_adxt.h"

/* Blocks per macroblock, by chroma_format (0 is reserved). */
static const int tbl_blocks_per_macroblock[4] = {0, 6, 8, 12};
/* M2vPicAtr.field_count, by (progressive_sequence * 2 + repeat_first_field) * 2 + top_field_first: the fields shown beyond two. */
static const unsigned char tbl_field_count[8] = {0, 0, 1, 1, 0, 0, 2, 4};
/* A user_data_start_code and a tag, put in front of the user data of a frame's second field. */
static const unsigned char m2vhdec_usrdat_2nd_mark[8] = {0x00, 0x00, 0x01, 0xB2, '2', 'n', 'd', 0x00};
/* By intra_dc_precision (7.2.1 and 7.4.1). */
static const int tbl_dc_dct_pred_reset[4] = {128, 256, 512, 1024};
static const int tbl_intra_dc_mult[4] = {8, 4, 2, 1};

void m2vhdec_SetPicAtr(M2vObj *hn);
int m2vhdec_ParseSj(M2vObj *hn, SjObj *sj);
void m2vhdec_PutUsrDat(M2vObj *hn, char *src, int n);
void m2vhdec_AppendPicUsr(M2vObj *hn, const void *src, int len);
char *parseShc(M2vObj *hn, char *buf);
char *parseSec(M2vObj *hn, char *buf);
char *parseUdsc(M2vObj *hn, char *buf);
char *parseEsc(M2vObj *hn, char *buf);
char *parseGsc(M2vObj *hn, char *buf);
char *parsePsc(M2vObj *hn, char *buf);

/* The bit reader of the parse functions, in their locals: cur holds the next 32 bits, first bit on top, of which `bit` are already
 * used up and replaced by zeros; nxt the 32 bits after them; rp the byte after those. */
#define READ_WORD(w) \
    { \
        (w) = *rp++; \
        (w) <<= 8; (w) |= *rp++ & 255; \
        (w) <<= 8; (w) |= *rp++ & 255; \
        (w) <<= 8; (w) |= *rp++ & 255; \
    }

/* Read n (1..31) bits into dst. */
#define GET_BITS(dst, n) \
    { \
        if (bit >= 32 - (n)) { \
            bit -= 32 - (n); \
            if (bit != 0) { \
                cur |= nxt >> ((n) - bit); \
                (dst) = cur >> (32 - (n)); \
                cur = nxt << bit; \
            } else { \
                (dst) = cur >> (32 - (n)); \
                cur = nxt; \
            } \
            READ_WORD(nxt); \
        } else { \
            (dst) = cur >> (32 - (n)); \
            cur <<= (n); \
            bit += (n); \
        } \
    }

/* Opens the reader at rp, `bit` bits in, and reads the 32 bits of the start code there. */
#define OPEN_BITS(start_code) \
    { \
        READ_WORD(cur); \
        READ_WORD(nxt); \
        cur <<= bit; \
        if (bit != 0) { \
            (start_code) = cur | (nxt >> (32 - bit)); \
            cur = nxt << bit; \
        } else { \
            (start_code) = cur; \
            cur = nxt; \
        } \
        READ_WORD(nxt); \
    }

/* The first whole byte after the bits read; rp is 8 bytes ahead of cur. */
#define NEXT_BYTE(buf) ((buf) + ((bit + (rp - (buf)) * 8 - 64 + 7) / 8))

#define MAX_USRDAT 0xFFFFF    /* bytes of user data in one piece */

/* Skip one 64 x 8 bit quantiser matrix. */
#define SKIP_MATRIX() \
    { \
        int i; \
        for (i = 0; i < 64; i++) { \
            bit += 8; \
            if (bit >= 32) { \
                bit -= 32; \
                cur = nxt << bit; \
                READ_WORD(nxt); \
            } else { \
                cur <<= 8; \
            } \
        } \
    }

void M2VHDEC_Init(void)
{
    int i;

    for (i = 0; i < 64; i++) { /* the default quantiser matrices would be set here */
    }
}

/* Clears the header state and sets its defaults. */
void M2VHDEC_InitHn(M2vObj *hn)
{
    Mpeg2Ext *ext = &hn->ext;

    memset(ext, 0, sizeof(Mpeg2Ext));
    ext->chroma_format = M2V_CHROMA_420; /* what a stream without a sequence extension, MPEG-1, has */
    ext->colour_description = 0;
    ext->colour_primaries = M2V_ATR_NONE;
    ext->transfer_characteristics = M2V_ATR_NONE;
    ext->matrix_coefficients = M2V_ATR_NONE;
    ext->broken_link = 1;
    ext->rsv1[0] = 0;
    ext->rsv1[1] = 0;
    ext->rsv1[2] = 0;
    ext->rsv1[3] = 0;
    ext->rsv1[4] = 0;
    ext->header_level = 0;
    ext->rsv2 = 0;
    ext->field_parity = 0;
    ext->closed_gop = 0;
    ext->rsv3 = 0;
}

void M2V_SetUsrSj(M2vObj *hn, int no, SjObj *sj, M2vUsrDatFn fn, void *obj)
{
    M2vUsrSj *usr = &hn->usrsj[no];

    usr->sj = sj;
    usr->fn = fn;
    usr->obj = obj;
}

void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size)
{
    M2vPicUsr *usr = &hn->picusr;

    usr->buf = buf;
    usr->size = size;
}

void M2V_GetPicUsr(M2vObj *hn, char **buf, int *size)
{
    M2vPicUsr *usr = &hn->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (size != 0) {
        *size = usr->len;
    }
}

/* Reads the headers in front of a picture, up to its first slice. MPV_ERR_DATA when one is damaged. */
int M2V_DecodePicAtr(M2vObj *hn, SjObj *sj)
{
    int err;

    if (M2VLIB_CheckHn(hn) != 0) {
        return M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_PIC_ATR));
    }
    err = m2vhdec_ParseSj(hn, sj);
    if (err == 0) {
        m2vhdec_SetPicAtr(hn);
    }
    return err;
}

/* Copies the parsed header state into the picture attributes handed to callers. */
void m2vhdec_SetPicAtr(M2vObj *hn)
{
    Mpeg2Ext *ext = &hn->ext;
    M2vPicAtr *atr = &hn->picatr;

    atr->horizontal_size = ext->horizontal_size;
    atr->vertical_size = ext->vertical_size;
    atr->mb_width = ext->mb_width;
    atr->mb_height = ext->mb_height;
    atr->frame_rate_code = ext->frame_rate_code;
    atr->temporal_reference = ext->temporal_reference;
    atr->picture_coding_type = ext->picture_coding_type;
    atr->drop_frame_flag = ext->drop_frame_flag;
    atr->time_code_hours = ext->time_code_hours;
    atr->time_code_minutes = ext->time_code_minutes;
    atr->time_code_seconds = ext->time_code_seconds;
    atr->time_code_pictures = ext->time_code_pictures;
    atr->gsc_count = ext->gsc_count;
    atr->shc_count = ext->shc_count;
    atr->picture_structure = ext->picture_structure;
    atr->chroma_format = ext->chroma_format;
    atr->chroma_pos_h = M2V_CHROMAPOS_COSITED;
    atr->chroma_pos_v = M2V_CHROMAPOS_CENTRE;
    atr->bit_rate = ext->bit_rate;
    atr->vbv_buffer_size = ext->vbv_buffer_size;
    atr->display_horizontal_size = ext->display_horizontal_size;
    atr->display_vertical_size = ext->display_vertical_size;
    atr->field_count = tbl_field_count[(ext->progressive_sequence * 2 + ext->repeat_first_field) * 2 + ext->top_field_first];
    atr->progressive_frame = ext->progressive_frame;
    atr->top_field_first = ext->top_field_first;
    atr->repeat_first_field = ext->repeat_first_field;
    atr->second_field = ext->second_field;
    atr->aspect_ratio_information = ext->aspect_ratio_information;
    atr->constrained_parameters_flag = ext->constrained_parameters_flag;
    atr->frame_rate_extension_n = ext->frame_rate_extension_n;
    atr->frame_rate_extension_d = ext->frame_rate_extension_d;
    atr->profile_and_level_indication = ext->profile_and_level_indication;
    atr->progressive_sequence = ext->progressive_sequence;
    atr->low_delay = ext->low_delay;
    atr->video_format = ext->video_format;
    atr->colour_description = ext->colour_description;
    atr->colour_primaries = ext->colour_primaries;
    atr->transfer_characteristics = ext->transfer_characteristics;
    atr->matrix_coefficients = ext->matrix_coefficients;
}

/* Reads headers from the stream joint and takes them out of it, until one comes that is not of these kinds: a slice.
 * MPV_ERR_DATA after a header with an error. error_count counts on over all calls. */
int m2vhdec_ParseSj(M2vObj *hn, SjObj *sj)
{
    Mpeg2Ext *ext = &hn->ext;
    SjChunk ck;
    SjChunk rest;
    int kind;
    int errors;
    int ret = 0;
    char *end;

    ext->next_code = 0;
    errors = ext->error_count;
    ext->next_ext_id = 0;
    ext->error_count = 0;
    while ((kind = MPV_GoNextDelimSj(sj)) != 0) {
        SJ_GetChunk(sj, SJ_LIN_DATA, SJCK_LEN_MAX, &ck);
        end = 0;
        switch (kind) {
        case MPV_DLM_SEQ:
            end = parseShc(hn, ck.data);
            break;
        case MPV_DLM_END:
            end = parseSec(hn, ck.data);
            break;
        case MPV_DLM_USR:
            end = parseUdsc(hn, ck.data);
            break;
        case MPV_DLM_EXT:
            end = parseEsc(hn, ck.data);
            break;
        case MPV_DLM_GOP:
            end = parseGsc(hn, ck.data);
            break;
        case MPV_DLM_PIC:
            end = parsePsc(hn, ck.data);
            break;
        }
        if (end == 0) {
            SJ_UngetChunk(sj, SJ_LIN_DATA, &ck);
            break;
        }
        SJ_SplitChunk(&ck, end - ck.data, &ck, &rest);
        SJ_PutChunk(sj, SJ_LIN_FREE, &ck);
        SJ_UngetChunk(sj, SJ_LIN_DATA, &rest);
        if (ext->error_count != 0) {
            ret = MPV_ERR_DATA;
            break;
        }
    }
    ext->error_count += errors;
    return ret;
}

/* Each sequence header sets the quantiser matrices back to the standard's. Empty, for only headers are read here and no picture is decoded. */
void resetQuantiserMatrix(Mpeg2Ext *ext)
{
}

/* The picture size (6.3.3): macroblock rows come in pairs unless the whole sequence is progressive. */
void calcHvSize(Mpeg2Ext *ext)
{
    int width = (ext->horizontal_size_extension << 12) | ext->horizontal_size_value;
    int height = (ext->vertical_size_extension << 12) | ext->vertical_size_value;

    ext->mb_width = (unsigned int)(width + 15) >> 4;
    ext->horizontal_size = width;
    ext->vertical_size = height;
    if (ext->progressive_sequence == 1) {
        ext->mb_height = (unsigned int)(height + 15) >> 4;
    } else if (ext->picture_structure == M2V_PICSTRUCT_FRAME) {
        ext->mb_height = ((unsigned int)(height + 31) >> 5) * 2;
    } else {
        ext->mb_height = (unsigned int)(height + 31) >> 5;
    }
    ext->padded_width = ext->mb_width * 16;
    ext->padded_height = ext->mb_height * 16;
    ext->half_width = ext->padded_width >> 1;
    ext->half_height = ext->padded_height >> 1;
}

/* number_of_frame_centre_offsets (6.3.12). */
void calcNumberOfFrameCentreOffsets(Mpeg2Ext *ext)
{
    if (ext->progressive_sequence == 1 || ext->picture_structure == M2V_PICSTRUCT_TOP_FIELD
        || ext->picture_structure == M2V_PICSTRUCT_BOTTOM_FIELD) {
        ext->number_of_frame_centre_offsets = 1;
    } else if (ext->repeat_first_field == 1) {
        ext->number_of_frame_centre_offsets = 3;
    } else {
        ext->number_of_frame_centre_offsets = 2;
    }
}

/* Whether the picture is the second field of a frame: field_parity counts the fields. And what follows from
 * intra_dc_precision. */
void calcPictureCodingExt(Mpeg2Ext *ext)
{
    if (ext->picture_structure == M2V_PICSTRUCT_FRAME) {
        ext->field_parity = 0;
        ext->second_field = 0;
    } else {
        ext->second_field = ext->field_parity % 2;
        ext->field_parity++;
    }
    ext->dc_dct_pred_reset = tbl_dc_dct_pred_reset[ext->intra_dc_precision];
    ext->intra_dc_mult = tbl_intra_dc_mult[ext->intra_dc_precision];
}

/* Would work out the shape of the picture and of its pixels from aspect_ratio_information (DAR, SAR). Empty: nothing here uses them. */
void calcDarSar(Mpeg2Ext *ext)
{
}

/* sequence_header(), the fields in the standard's order; the quantiser matrices are skipped. What the standard forbids is
 * counted as an error. In MPEG-2 a sequence extension must follow. cur, nxt, bit and rp are the bit reader (READ_WORD). */
char *parseShc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp;
    int bit;
    unsigned int cur, nxt;

    ext->header_level = MPV_UDLVL_SEQ;
    ext->shc_count++;
    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_SEQ) || ext->next_ext_id != 0) {
        ext->error_count++;
    }
    resetQuantiserMatrix(ext);
    rp = (char *)((unsigned int)buf & ~3);
    bit = (buf - rp) << 3;
    OPEN_BITS(ext->sequence_header_code);
    GET_BITS(ext->horizontal_size_value, 12);
    GET_BITS(ext->vertical_size_value, 12);
    GET_BITS(ext->aspect_ratio_information, 4);
    GET_BITS(ext->frame_rate_code, 4);
    GET_BITS(ext->bit_rate_value, 18);
    GET_BITS(ext->marker_bit, 1);
    GET_BITS(ext->vbv_buffer_size_value, 10);
    GET_BITS(ext->constrained_parameters_flag, 1);
    GET_BITS(ext->load_intra_quantiser_matrix, 1);
    if (ext->load_intra_quantiser_matrix)
        SKIP_MATRIX();
    GET_BITS(ext->load_non_intra_quantiser_matrix, 1);
    if (ext->load_non_intra_quantiser_matrix)
        SKIP_MATRIX();
    calcHvSize(ext);
    calcDarSar(ext);
    if (ext->horizontal_size == 0) {
        ext->error_count++;
    }
    if (ext->horizontal_size & 15) {
        ext->warning_count++;
    }
    if (ext->vertical_size == 0) {
        ext->error_count++;
    }
    if (ext->vertical_size & 15) {
        ext->warning_count++;
    }
    if (ext->aspect_ratio_information < 1 || ext->aspect_ratio_information > 4) {
        ext->error_count++;
    }
    if (ext->frame_rate_code < 1 || ext->frame_rate_code > 8) {
        ext->error_count++;
    }
    if (ext->marker_bit == 0) {
        ext->error_count++;
    }
    if (ext->constrained_parameters_flag != 0) {
        ext->error_count++;
    }
    ext->next_code = MPV_DLM_EXT;
    ext->next_ext_id = M2V_EXTID_SEQUENCE;
    return NEXT_BYTE(buf);
}

/* Reads the code that ends a video sequence, sequence_end_code; it is a start code with nothing behind it. Counts an error when the
 * standard wants another header at this place (next_code, next_ext_id), and allows any header after it. Returns the byte behind the
 * code. cur, nxt, bit and rp are the bit reader (READ_WORD). */
char *parseSec(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp;
    int bit;
    unsigned int cur, nxt;

    ext->header_level = MPV_UDLVL_SEQ;
    ext->sec_count++;
    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_END) || ext->next_ext_id != 0) {
        ext->error_count++;
    }
    rp = (char *)((unsigned int)buf & ~3);
    bit = (buf - rp) << 3;
    OPEN_BITS(ext->sec_start_code);
    ext->next_code = 0;
    ext->next_ext_id = 0;
    return NEXT_BYTE(buf);
}

/* user_data(): hands the user data to M2V, start code included. It has no length; it ends at the next 00 00 01. That is looked
 * for byte by byte with the bit reader, for 1 MB at the most. User data where the standard wants an extension counts as an
 * error. */
char *parseUdsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp;
    int bit;
    unsigned int cur, nxt, next24;
    int len;

    ext->udsc_count++;
    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_USR) || ext->next_ext_id != 0) {
        ext->error_count++;
    }
    rp = (char *)((unsigned int)buf & ~3);
    bit = (buf - rp) << 3;
    OPEN_BITS(ext->udsc_start_code);
    for (len = 0; len <= MAX_USRDAT; len++) {
        next24 = cur >> 8;
        cur <<= 8;
        if (bit > 8) { /* the rest of the 24 bits */
            next24 |= nxt >> (40 - bit);
        }
        if (next24 == 1) break; /* 00 00 01 */
        bit += 8;
        if (bit >= 32) {
            bit -= 32;
            cur = nxt << bit;
            READ_WORD(nxt);
        }
    }
    m2vhdec_PutUsrDat(hn, buf, MPV_DLM_LEN + len);
    return NEXT_BYTE(buf);
}

/* Puts user data into the stream joint registered for the header it follows and tells that one's callback; a picture's is kept for
 * M2V_GetPicUsr too. */
void m2vhdec_PutUsrDat(M2vObj *hn, char *src, int n)
{
    int level = hn->ext.header_level;
    SjObj *sj = hn->usrsj[level].sj;
    SjChunk ck;
    SjChunk ck2;

    if (sj != 0) {
        SJ_GetChunk(sj, SJ_LIN_FREE, n, &ck);
        memcpy(ck.data, src, ck.len);
        SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
        if (ck.len < n) {
            SJ_GetChunk(sj, SJ_LIN_FREE, n - ck.len, &ck2);
            memcpy(ck2.data, src + ck.len, ck2.len);
            SJ_PutChunk(sj, SJ_LIN_DATA, &ck2);
        }
        if (hn->usrsj[level].fn != 0) {
            hn->usrsj[level].fn(hn->usrsj[level].obj, level);
        }
    }
    if (level == MPV_UDLVL_PIC && hn->picusr.buf != 0) {
        if (hn->ext.second_field != 0) {
            m2vhdec_AppendPicUsr(hn, m2vhdec_usrdat_2nd_mark, sizeof(m2vhdec_usrdat_2nd_mark));
        }
        m2vhdec_AppendPicUsr(hn, src, n);
    }
}

/* Appends len bytes to the picture user buffer, as many as still fit. */
void m2vhdec_AppendPicUsr(M2vObj *hn, const void *src, int len)
{
    M2vPicUsr *usr = &hn->picusr;
    int n = usr->size - usr->len;
    char *dst = usr->buf + usr->len;

    if (len < n) {
        n = len;
    }
    usr->len += n;
    memcpy(dst, src, n);
}

/* extension_data(): sequence extensions follow a sequence header, the others a picture header. */
char *parseEsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp = (char *)((unsigned int)buf & ~3);
    int bit = (buf - rp) << 3;
    unsigned int cur, nxt;
    int i;

    ext->call_count++;
    OPEN_BITS(ext->start_code);
    GET_BITS(ext->extension_id, 4);

    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_EXT) ||
        (ext->next_ext_id != 0 && ext->next_ext_id != ext->extension_id)) {
        ext->error_count++;
    }
    if (ext->header_level != MPV_UDLVL_SEQ
        && (ext->extension_id == M2V_EXTID_SEQUENCE || ext->extension_id == M2V_EXTID_SEQUENCE_DISPLAY
            || ext->extension_id == M2V_EXTID_SEQUENCE_SCALABLE)) {
        ext->error_count++;
    } else if (ext->header_level != MPV_UDLVL_PIC) {
        if (ext->extension_id == M2V_EXTID_QUANT_MATRIX)
            ext->error_count++;
        else if (ext->extension_id == M2V_EXTID_COPYRIGHT)
            ext->error_count++;
        else if (ext->extension_id == M2V_EXTID_PICTURE_DISPLAY)
            ext->error_count++;
        else if (ext->extension_id == M2V_EXTID_PICTURE_CODING)
            ext->error_count++;
        else if (ext->extension_id == M2V_EXTID_PICTURE_SPATIAL_SCALABLE)
            ext->error_count++;
        else if (ext->extension_id == M2V_EXTID_PICTURE_TEMPORAL_SCALABLE)
            ext->error_count++;
    }

    switch (ext->extension_id) {
    case M2V_EXTID_SEQUENCE:
        GET_BITS(ext->profile_and_level_indication, 8);
        GET_BITS(ext->progressive_sequence, 1);
        GET_BITS(ext->chroma_format, 2);
        GET_BITS(ext->horizontal_size_extension, 2);
        GET_BITS(ext->vertical_size_extension, 2);
        GET_BITS(ext->bit_rate_extension, 12);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->vbv_buffer_size_extension, 8);
        GET_BITS(ext->low_delay, 1);
        GET_BITS(ext->frame_rate_extension_n, 2);
        GET_BITS(ext->frame_rate_extension_d, 5);
        if (ext->chroma_format != M2V_CHROMA_420) {
            ext->error_count++;
            ext->chroma_format = M2V_CHROMA_420;
        }
        ext->blocks_per_macroblock = tbl_blocks_per_macroblock[ext->chroma_format];
        calcHvSize(ext);
        ext->bit_rate = (ext->bit_rate_extension << 18) | ext->bit_rate_value;
        ext->vbv_buffer_size = (ext->vbv_buffer_size_extension << 10) | ext->vbv_buffer_size_value;
        break;
    case M2V_EXTID_SEQUENCE_DISPLAY:
        GET_BITS(ext->video_format, 3);
        GET_BITS(ext->colour_description, 1);
        if (ext->colour_description) {
            GET_BITS(ext->colour_primaries, 8);
            GET_BITS(ext->transfer_characteristics, 8);
            GET_BITS(ext->matrix_coefficients, 8);
        }
        GET_BITS(ext->display_horizontal_size, 14);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->display_vertical_size, 14);
        break;
    case M2V_EXTID_QUANT_MATRIX:
        GET_BITS(ext->load_intra_quantiser_matrix, 1);
        if (ext->load_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(ext->load_non_intra_quantiser_matrix, 1);
        if (ext->load_non_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(ext->load_chroma_intra_quantiser_matrix, 1);
        if (ext->load_chroma_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(ext->load_chroma_non_intra_quantiser_matrix, 1);
        if (ext->load_chroma_non_intra_quantiser_matrix)
            SKIP_MATRIX();
        calcDarSar(ext);
        break;
    case M2V_EXTID_COPYRIGHT:
        GET_BITS(ext->copyright_flag, 1);
        GET_BITS(ext->copyright_identifier, 8);
        GET_BITS(ext->original_or_copy, 1);
        GET_BITS(ext->copyright_reserved, 7);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->copyright_number_1, 20);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->copyright_number_2, 22);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->copyright_number_3, 22);
        break;
    case M2V_EXTID_SEQUENCE_SCALABLE:
        ext->scalable_seen = 1;
        GET_BITS(ext->scalable_mode, 2);
        GET_BITS(ext->layer_id, 4);
        if (ext->scalable_mode == M2V_SCALABLE_SPATIAL) {
            GET_BITS(ext->lower_layer_prediction_horizontal_size, 14);
            GET_BITS(ext->marker_bit, 1);
            GET_BITS(ext->lower_layer_prediction_vertical_size, 14);
            GET_BITS(ext->horizontal_subsampling_factor_m, 5);
            GET_BITS(ext->horizontal_subsampling_factor_n, 5);
            GET_BITS(ext->vertical_subsampling_factor_m, 5);
            GET_BITS(ext->vertical_subsampling_factor_n, 5);
        } else if (ext->scalable_mode == M2V_SCALABLE_TEMPORAL) {
            GET_BITS(ext->picture_mux_enable, 1);
            if (ext->picture_mux_enable)
                GET_BITS(ext->mux_to_progressive_sequence, 1);
            GET_BITS(ext->picture_mux_order, 3);
            GET_BITS(ext->picture_mux_factor, 3);
        }
        break;
    case M2V_EXTID_PICTURE_DISPLAY:
        calcNumberOfFrameCentreOffsets(ext);
        for (i = 0; i < ext->number_of_frame_centre_offsets; i++) {
            GET_BITS(ext->frame_centre_horizontal_offset[i], 16);
            GET_BITS(ext->marker_bit, 1);
            GET_BITS(ext->frame_centre_vertical_offset[i], 16);
            GET_BITS(ext->marker_bit, 1);
        }
        break;
    case M2V_EXTID_PICTURE_CODING:
        GET_BITS(ext->f_code00, 4);
        GET_BITS(ext->f_code01, 4);
        GET_BITS(ext->f_code10, 4);
        GET_BITS(ext->f_code11, 4);
        GET_BITS(ext->intra_dc_precision, 2);
        GET_BITS(ext->picture_structure, 2);
        GET_BITS(ext->top_field_first, 1);
        GET_BITS(ext->frame_pred_frame_dct, 1);
        GET_BITS(ext->concealment_motion_vectors, 1);
        GET_BITS(ext->q_scale_type, 1);
        GET_BITS(ext->intra_vlc_format, 1);
        GET_BITS(ext->alternate_scan, 1);
        GET_BITS(ext->repeat_first_field, 1);
        GET_BITS(ext->chroma_420_type, 1);
        GET_BITS(ext->progressive_frame, 1);
        GET_BITS(ext->composite_display_flag, 1);
        if (ext->composite_display_flag) {
            GET_BITS(ext->v_axis, 1);
            GET_BITS(ext->field_sequence, 3);
            GET_BITS(ext->sub_carrier, 1);
            GET_BITS(ext->burst_amplitude, 7);
            GET_BITS(ext->sub_carrier_phase, 8);
        }
        calcHvSize(ext);
        calcPictureCodingExt(ext);
        if (ext->second_field == 0)
            hn->picusr.len = 0;
        break;
    case M2V_EXTID_PICTURE_SPATIAL_SCALABLE:
        ext->spatial_scalable_seen = 1;
        GET_BITS(ext->lower_layer_temporal_reference, 10);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->lower_layer_horizontal_offset, 15);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->lower_layer_vertical_offset, 15);
        GET_BITS(ext->spatial_temporal_weight_code_table_index, 2);
        GET_BITS(ext->lower_layer_progressive_frame, 1);
        GET_BITS(ext->lower_layer_deinterlaced_field_select, 1);
        break;
    case M2V_EXTID_PICTURE_TEMPORAL_SCALABLE:
        GET_BITS(ext->reference_select_code, 2);
        GET_BITS(ext->forward_temporal_reference, 10);
        GET_BITS(ext->marker_bit, 1);
        GET_BITS(ext->backward_temporal_reference, 10);
        break;
    default:
        ext->error_count++;
        break;
    }
    ext->next_code = 0;
    ext->next_ext_id = 0;
    return NEXT_BYTE(buf);
}

/* group_of_pictures_header(), the fields in the standard's order. cur, nxt, bit and rp are the bit reader (READ_WORD). */
char *parseGsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp;
    int bit;
    unsigned int cur, nxt;

    ext->header_level = MPV_UDLVL_GOP;
    ext->gsc_count++;
    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_GOP) || ext->next_ext_id != 0) {
        ext->error_count++;
    }
    rp = (char *)((unsigned int)buf & ~3);
    bit = (buf - rp) << 3;
    OPEN_BITS(ext->group_start_code);
    GET_BITS(ext->drop_frame_flag, 1);
    GET_BITS(ext->time_code_hours, 5);
    GET_BITS(ext->time_code_minutes, 6);
    GET_BITS(ext->marker_bit, 1);
    GET_BITS(ext->time_code_seconds, 6);
    GET_BITS(ext->time_code_pictures, 6);
    GET_BITS(ext->closed_gop, 1);
    GET_BITS(ext->broken_link, 1);
    return NEXT_BYTE(buf);
}

/* picture_header(), the fields in the standard's order. In MPEG-2 the vector ranges in it have fixed values and a picture coding
 * extension must follow. cur, nxt, bit and rp are the bit reader (READ_WORD). */
char *parsePsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *ext = &hn->ext;
    char *rp;
    int bit;
    unsigned int cur, nxt;

    ext->header_level = MPV_UDLVL_PIC;
    ext->psc_count++;
    if ((ext->next_code != 0 && ext->next_code != MPV_DLM_PIC) || ext->next_ext_id != 0) {
        ext->error_count++;
    }
    rp = (char *)((unsigned int)buf & ~3);
    bit = (buf - rp) << 3;
    OPEN_BITS(ext->picture_start_code);
    GET_BITS(ext->temporal_reference, 10);
    GET_BITS(ext->picture_coding_type, 3);
    GET_BITS(ext->vbv_delay, 16);
    if (ext->picture_coding_type < M2V_PICTYPE_I || ext->picture_coding_type > M2V_PICTYPE_B) {
        ext->error_count++;
    }
    if (ext->picture_coding_type == M2V_PICTYPE_P || ext->picture_coding_type == M2V_PICTYPE_B) {
        GET_BITS(ext->full_pel_forward_vector, 1);
        GET_BITS(ext->forward_f_code, 3);
        if (ext->full_pel_forward_vector != 0) {
            ext->error_count++;
        }
        if (ext->forward_f_code != 7) { /* MPEG-2 has it in the extension */
            ext->error_count++;
        }
    }
    if (ext->picture_coding_type == M2V_PICTYPE_B) {
        GET_BITS(ext->full_pel_backward_vector, 1);
        GET_BITS(ext->backward_f_code, 3);
        if (ext->full_pel_backward_vector != 0) {
            ext->error_count++;
        }
        if (ext->backward_f_code != 7) {
            ext->error_count++;
        }
    }
    for (;;) {
        GET_BITS(ext->extra_bit_picture, 1);
        if (ext->extra_bit_picture == 0) {
            break;
        }
        GET_BITS(ext->extra_information_picture, 8);
    }
    ext->picture_count[ext->picture_coding_type]++;
    ext->next_code = MPV_DLM_EXT;
    ext->next_ext_id = M2V_EXTID_PICTURE_CODING;
    return NEXT_BYTE(buf);
}
