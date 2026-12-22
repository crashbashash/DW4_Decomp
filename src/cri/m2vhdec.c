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

/* The bit reader of the parse functions, in their locals: acc holds the next 32 bits, first bit on top, of which cnt are already
 * used up and replaced by zeros; nxt the 32 bits after them; p the byte after those. */
#define READ_WORD(w) \
    { \
        (w) = *p++; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
    }

/* Read n (1..31) bits into dst. */
#define GET_BITS(dst, n) \
    { \
        if (cnt >= 32 - (n)) { \
            cnt -= 32 - (n); \
            if (cnt != 0) { \
                acc |= nxt >> ((n) - cnt); \
                (dst) = acc >> (32 - (n)); \
                acc = nxt << cnt; \
            } else { \
                (dst) = acc >> (32 - (n)); \
                acc = nxt; \
            } \
            READ_WORD(nxt); \
        } else { \
            (dst) = acc >> (32 - (n)); \
            acc <<= (n); \
            cnt += (n); \
        } \
    }

/* Opens the reader at p, cnt bits in, and reads the 32 bits of the start code there. */
#define OPEN_BITS(start_code) \
    { \
        READ_WORD(acc); \
        READ_WORD(nxt); \
        acc <<= cnt; \
        if (cnt != 0) { \
            (start_code) = acc | (nxt >> (32 - cnt)); \
            acc = nxt << cnt; \
        } else { \
            (start_code) = acc; \
            acc = nxt; \
        } \
        READ_WORD(nxt); \
    }

/* The first whole byte after the bits read; p is 8 bytes ahead of acc. */
#define NEXT_BYTE(buf) ((buf) + ((cnt + (p - (buf)) * 8 - 64 + 7) / 8))

/* Skip one 64 x 8 bit quantiser matrix. */
#define SKIP_MATRIX() \
    { \
        int i; \
        for (i = 0; i < 64; i++) { \
            cnt += 8; \
            if (cnt >= 32) { \
                cnt -= 32; \
                acc = nxt << cnt; \
                READ_WORD(nxt); \
            } else { \
                acc <<= 8; \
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
    Mpeg2Ext *h = &hn->ext;

    memset(h, 0, sizeof(Mpeg2Ext));
    h->chroma_format = 1;
    h->colour_description = 0;
    h->colour_primaries = 0xFF;
    h->transfer_characteristics = 0xFF;
    h->matrix_coefficients = 0xFF;
    h->broken_link = 1;
    h->rsv1[0] = 0;
    h->rsv1[1] = 0;
    h->rsv1[2] = 0;
    h->rsv1[3] = 0;
    h->rsv1[4] = 0;
    h->header_level = 0;
    h->rsv2 = 0;
    h->field_parity = 0;
    h->closed_gop = 0;
    h->rsv3 = 0;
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
        return M2VERR_SetCode(0, MPV_ERR_HN(0x0C));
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
    Mpeg2Ext *h = &hn->ext;
    M2vPicAtr *a = &hn->picatr;

    a->horizontal_size = h->horizontal_size;
    a->vertical_size = h->vertical_size;
    a->mb_width = h->mb_width;
    a->mb_height = h->mb_height;
    a->frame_rate_code = h->frame_rate_code;
    a->temporal_reference = h->temporal_reference;
    a->picture_coding_type = h->picture_coding_type;
    a->drop_frame_flag = h->drop_frame_flag;
    a->time_code_hours = h->time_code_hours;
    a->time_code_minutes = h->time_code_minutes;
    a->time_code_seconds = h->time_code_seconds;
    a->time_code_pictures = h->time_code_pictures;
    a->gsc_count = h->gsc_count;
    a->shc_count = h->shc_count;
    a->picture_structure = h->picture_structure;
    a->chroma_format = h->chroma_format;
    a->chroma_pos_h = M2V_CHROMAPOS_COSITED;
    a->chroma_pos_v = M2V_CHROMAPOS_CENTRE;
    a->bit_rate = h->bit_rate;
    a->vbv_buffer_size = h->vbv_buffer_size;
    a->display_horizontal_size = h->display_horizontal_size;
    a->display_vertical_size = h->display_vertical_size;
    a->field_count = tbl_field_count[(h->progressive_sequence * 2 + h->repeat_first_field) * 2 + h->top_field_first];
    a->progressive_frame = h->progressive_frame;
    a->top_field_first = h->top_field_first;
    a->repeat_first_field = h->repeat_first_field;
    a->second_field = h->second_field;
    a->aspect_ratio_information = h->aspect_ratio_information;
    a->constrained_parameters_flag = h->constrained_parameters_flag;
    a->frame_rate_extension_n = h->frame_rate_extension_n;
    a->frame_rate_extension_d = h->frame_rate_extension_d;
    a->profile_and_level_indication = h->profile_and_level_indication;
    a->progressive_sequence = h->progressive_sequence;
    a->low_delay = h->low_delay;
    a->video_format = h->video_format;
    a->colour_description = h->colour_description;
    a->colour_primaries = h->colour_primaries;
    a->transfer_characteristics = h->transfer_characteristics;
    a->matrix_coefficients = h->matrix_coefficients;
}

int m2vhdec_ParseSj(M2vObj *hn, SjObj *sj)
{
    Mpeg2Ext *h = &hn->ext;
    SjChunk ck;
    SjChunk rest;
    int kind;
    int errors;
    int ret = 0;
    char *end;

    h->next_code = 0;
    errors = h->error_count;
    h->next_ext_id = 0;
    h->error_count = 0;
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
        if (h->error_count != 0) {
            ret = MPV_ERR_DATA;
            break;
        }
    }
    h->error_count += errors;
    return ret;
}

void resetQuantiserMatrix(Mpeg2Ext *h)
{
}

/* The picture size (6.3.3): macroblock rows come in pairs unless the whole sequence is progressive. */
void calcHvSize(Mpeg2Ext *h)
{
    int width = (h->horizontal_size_extension << 12) | h->horizontal_size_value;
    int height = (h->vertical_size_extension << 12) | h->vertical_size_value;

    h->mb_width = (unsigned int)(width + 15) >> 4;
    h->horizontal_size = width;
    h->vertical_size = height;
    if (h->progressive_sequence == 1) {
        h->mb_height = (unsigned int)(height + 15) >> 4;
    } else if (h->picture_structure == M2V_PICSTRUCT_FRAME) {
        h->mb_height = ((unsigned int)(height + 31) >> 5) * 2;
    } else {
        h->mb_height = (unsigned int)(height + 31) >> 5;
    }
    h->padded_width = h->mb_width * 16;
    h->padded_height = h->mb_height * 16;
    h->half_width = h->padded_width >> 1;
    h->half_height = h->padded_height >> 1;
}

/* number_of_frame_centre_offsets (6.3.12). */
void calcNumberOfFrameCentreOffsets(Mpeg2Ext *h)
{
    if (h->progressive_sequence == 1 || h->picture_structure == M2V_PICSTRUCT_TOP_FIELD
        || h->picture_structure == M2V_PICSTRUCT_BOTTOM_FIELD) {
        h->number_of_frame_centre_offsets = 1;
    } else if (h->repeat_first_field == 1) {
        h->number_of_frame_centre_offsets = 3;
    } else {
        h->number_of_frame_centre_offsets = 2;
    }
}

void calcPictureCodingExt(Mpeg2Ext *h)
{
    if (h->picture_structure == M2V_PICSTRUCT_FRAME) {
        h->field_parity = 0;
        h->second_field = 0;
    } else {
        h->second_field = h->field_parity % 2;
        h->field_parity++;
    }
    h->dc_dct_pred_reset = tbl_dc_dct_pred_reset[h->intra_dc_precision];
    h->intra_dc_mult = tbl_intra_dc_mult[h->intra_dc_precision];
}

void calcDarSar(Mpeg2Ext *h)
{
}

/* sequence_header(), the fields in the standard's order; the quantiser matrices are skipped. What the standard forbids is
 * counted as an error. In MPEG-2 a sequence extension must follow. acc, nxt, cnt and p are the bit reader (READ_WORD). */
char *parseShc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *h = &hn->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = MPV_UDLVL_SEQ;
    h->shc_count++;
    if ((h->next_code != 0 && h->next_code != MPV_DLM_SEQ) || h->next_ext_id != 0) {
        h->error_count++;
    }
    resetQuantiserMatrix(h);
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    OPEN_BITS(h->sequence_header_code);
    GET_BITS(h->horizontal_size_value, 12);
    GET_BITS(h->vertical_size_value, 12);
    GET_BITS(h->aspect_ratio_information, 4);
    GET_BITS(h->frame_rate_code, 4);
    GET_BITS(h->bit_rate_value, 18);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->vbv_buffer_size_value, 10);
    GET_BITS(h->constrained_parameters_flag, 1);
    GET_BITS(h->load_intra_quantiser_matrix, 1);
    if (h->load_intra_quantiser_matrix)
        SKIP_MATRIX();
    GET_BITS(h->load_non_intra_quantiser_matrix, 1);
    if (h->load_non_intra_quantiser_matrix)
        SKIP_MATRIX();
    calcHvSize(h);
    calcDarSar(h);
    if (h->horizontal_size == 0) {
        h->error_count++;
    }
    if (h->horizontal_size & 15) {
        h->warning_count++;
    }
    if (h->vertical_size == 0) {
        h->error_count++;
    }
    if (h->vertical_size & 15) {
        h->warning_count++;
    }
    if (h->aspect_ratio_information < 1 || h->aspect_ratio_information > 4) {
        h->error_count++;
    }
    if (h->frame_rate_code < 1 || h->frame_rate_code > 8) {
        h->error_count++;
    }
    if (h->marker_bit == 0) {
        h->error_count++;
    }
    if (h->constrained_parameters_flag != 0) {
        h->error_count++;
    }
    h->next_code = MPV_DLM_EXT;
    h->next_ext_id = M2V_EXTID_SEQUENCE;
    return NEXT_BYTE(buf);
}

/* sequence_end_code: a start code with nothing behind it. It is an error where the standard wants a certain header next
 * (next_code, next_ext_id); afterwards any may follow. Returns the byte behind it. */
char *parseSec(M2vObj *hn, char *buf)
{
    Mpeg2Ext *h = &hn->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = MPV_UDLVL_SEQ;
    h->sec_count++;
    if ((h->next_code != 0 && h->next_code != MPV_DLM_END) || h->next_ext_id != 0) {
        h->error_count++;
    }
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    OPEN_BITS(h->sec_start_code);
    h->next_code = 0;
    h->next_ext_id = 0;
    return NEXT_BYTE(buf);
}

/* user_data(): hands the user data to M2V, start code included. It has no length; it ends at the next 00 00 01. That is looked
 * for byte by byte with the bit reader (v is the next 24 bits), for 1 MB at the most. User data where the standard wants an
 * extension counts as an error. */
char *parseUdsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *h = &hn->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt, v;
    int n;

    h->udsc_count++;
    if ((h->next_code != 0 && h->next_code != MPV_DLM_USR) || h->next_ext_id != 0) {
        h->error_count++;
    }
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    OPEN_BITS(h->udsc_start_code);
    for (n = 0; n <= 0xFFFFF; n++) {
        v = acc >> 8;
        acc <<= 8;
        if (cnt > 8) { /* the rest of the 24 bits */
            v |= nxt >> (40 - cnt);
        }
        if (v == 1) break;
        cnt += 8;
        if (cnt >= 32) {
            cnt -= 32;
            acc = nxt << cnt;
            READ_WORD(nxt);
        }
    }
    m2vhdec_PutUsrDat(hn, buf, n + 4); /* the start code and n bytes */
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
    Mpeg2Ext *h = &hn->ext;
    char *p = (char *)((unsigned int)buf & ~3);
    int cnt = (buf - p) << 3;
    unsigned int acc, nxt;
    int i;

    h->call_count++;
    OPEN_BITS(h->start_code);
    GET_BITS(h->extension_id, 4);

    if ((h->next_code != 0 && h->next_code != MPV_DLM_EXT) ||
        (h->next_ext_id != 0 && h->next_ext_id != h->extension_id)) {
        h->error_count++;
    }
    if (h->header_level != MPV_UDLVL_SEQ && (h->extension_id == M2V_EXTID_SEQUENCE || h->extension_id == M2V_EXTID_SEQUENCE_DISPLAY
                                              || h->extension_id == M2V_EXTID_SEQUENCE_SCALABLE)) {
        h->error_count++;
    } else if (h->header_level != MPV_UDLVL_PIC) {
        if (h->extension_id == M2V_EXTID_QUANT_MATRIX)
            h->error_count++;
        else if (h->extension_id == M2V_EXTID_COPYRIGHT)
            h->error_count++;
        else if (h->extension_id == M2V_EXTID_PICTURE_DISPLAY)
            h->error_count++;
        else if (h->extension_id == M2V_EXTID_PICTURE_CODING)
            h->error_count++;
        else if (h->extension_id == M2V_EXTID_PICTURE_SPATIAL_SCALABLE)
            h->error_count++;
        else if (h->extension_id == M2V_EXTID_PICTURE_TEMPORAL_SCALABLE)
            h->error_count++;
    }

    switch (h->extension_id) {
    case M2V_EXTID_SEQUENCE:
        GET_BITS(h->profile_and_level_indication, 8);
        GET_BITS(h->progressive_sequence, 1);
        GET_BITS(h->chroma_format, 2);
        GET_BITS(h->horizontal_size_extension, 2);
        GET_BITS(h->vertical_size_extension, 2);
        GET_BITS(h->bit_rate_extension, 12);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->vbv_buffer_size_extension, 8);
        GET_BITS(h->low_delay, 1);
        GET_BITS(h->frame_rate_extension_n, 2);
        GET_BITS(h->frame_rate_extension_d, 5);
        if (h->chroma_format != M2V_CHROMA_420) {
            h->error_count++;
            h->chroma_format = M2V_CHROMA_420;
        }
        h->blocks_per_macroblock = tbl_blocks_per_macroblock[h->chroma_format];
        calcHvSize(h);
        h->bit_rate = (h->bit_rate_extension << 18) | h->bit_rate_value;
        h->vbv_buffer_size = (h->vbv_buffer_size_extension << 10) | h->vbv_buffer_size_value;
        break;
    case M2V_EXTID_SEQUENCE_DISPLAY:
        GET_BITS(h->video_format, 3);
        GET_BITS(h->colour_description, 1);
        if (h->colour_description) {
            GET_BITS(h->colour_primaries, 8);
            GET_BITS(h->transfer_characteristics, 8);
            GET_BITS(h->matrix_coefficients, 8);
        }
        GET_BITS(h->display_horizontal_size, 14);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->display_vertical_size, 14);
        break;
    case M2V_EXTID_QUANT_MATRIX:
        GET_BITS(h->load_intra_quantiser_matrix, 1);
        if (h->load_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(h->load_non_intra_quantiser_matrix, 1);
        if (h->load_non_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(h->load_chroma_intra_quantiser_matrix, 1);
        if (h->load_chroma_intra_quantiser_matrix)
            SKIP_MATRIX();
        GET_BITS(h->load_chroma_non_intra_quantiser_matrix, 1);
        if (h->load_chroma_non_intra_quantiser_matrix)
            SKIP_MATRIX();
        calcDarSar(h);
        break;
    case M2V_EXTID_COPYRIGHT:
        GET_BITS(h->copyright_flag, 1);
        GET_BITS(h->copyright_identifier, 8);
        GET_BITS(h->original_or_copy, 1);
        GET_BITS(h->copyright_reserved, 7);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_1, 20);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_2, 22);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_3, 22);
        break;
    case M2V_EXTID_SEQUENCE_SCALABLE:
        h->scalable_seen = 1;
        GET_BITS(h->scalable_mode, 2);
        GET_BITS(h->layer_id, 4);
        if (h->scalable_mode == M2V_SCALABLE_SPATIAL) {
            GET_BITS(h->lower_layer_prediction_horizontal_size, 14);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->lower_layer_prediction_vertical_size, 14);
            GET_BITS(h->horizontal_subsampling_factor_m, 5);
            GET_BITS(h->horizontal_subsampling_factor_n, 5);
            GET_BITS(h->vertical_subsampling_factor_m, 5);
            GET_BITS(h->vertical_subsampling_factor_n, 5);
        } else if (h->scalable_mode == M2V_SCALABLE_TEMPORAL) {
            GET_BITS(h->picture_mux_enable, 1);
            if (h->picture_mux_enable)
                GET_BITS(h->mux_to_progressive_sequence, 1);
            GET_BITS(h->picture_mux_order, 3);
            GET_BITS(h->picture_mux_factor, 3);
        }
        break;
    case M2V_EXTID_PICTURE_DISPLAY:
        calcNumberOfFrameCentreOffsets(h);
        for (i = 0; i < h->number_of_frame_centre_offsets; i++) {
            GET_BITS(h->frame_centre_horizontal_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->frame_centre_vertical_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
        }
        break;
    case M2V_EXTID_PICTURE_CODING:
        GET_BITS(h->f_code00, 4);
        GET_BITS(h->f_code01, 4);
        GET_BITS(h->f_code10, 4);
        GET_BITS(h->f_code11, 4);
        GET_BITS(h->intra_dc_precision, 2);
        GET_BITS(h->picture_structure, 2);
        GET_BITS(h->top_field_first, 1);
        GET_BITS(h->frame_pred_frame_dct, 1);
        GET_BITS(h->concealment_motion_vectors, 1);
        GET_BITS(h->q_scale_type, 1);
        GET_BITS(h->intra_vlc_format, 1);
        GET_BITS(h->alternate_scan, 1);
        GET_BITS(h->repeat_first_field, 1);
        GET_BITS(h->chroma_420_type, 1);
        GET_BITS(h->progressive_frame, 1);
        GET_BITS(h->composite_display_flag, 1);
        if (h->composite_display_flag) {
            GET_BITS(h->v_axis, 1);
            GET_BITS(h->field_sequence, 3);
            GET_BITS(h->sub_carrier, 1);
            GET_BITS(h->burst_amplitude, 7);
            GET_BITS(h->sub_carrier_phase, 8);
        }
        calcHvSize(h);
        calcPictureCodingExt(h);
        if (h->second_field == 0)
            hn->picusr.len = 0;
        break;
    case M2V_EXTID_PICTURE_SPATIAL_SCALABLE:
        h->spatial_scalable_seen = 1;
        GET_BITS(h->lower_layer_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_horizontal_offset, 15);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_vertical_offset, 15);
        GET_BITS(h->spatial_temporal_weight_code_table_index, 2);
        GET_BITS(h->lower_layer_progressive_frame, 1);
        GET_BITS(h->lower_layer_deinterlaced_field_select, 1);
        break;
    case M2V_EXTID_PICTURE_TEMPORAL_SCALABLE:
        GET_BITS(h->reference_select_code, 2);
        GET_BITS(h->forward_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->backward_temporal_reference, 10);
        break;
    default:
        h->error_count++;
        break;
    }
    h->next_code = 0;
    h->next_ext_id = 0;
    return NEXT_BYTE(buf);
}

/* group_of_pictures_header(), the fields in the standard's order. acc, nxt, cnt and p are the bit reader (READ_WORD). */
char *parseGsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *h = &hn->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = MPV_UDLVL_GOP;
    h->gsc_count++;
    if ((h->next_code != 0 && h->next_code != MPV_DLM_GOP) || h->next_ext_id != 0) {
        h->error_count++;
    }
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    OPEN_BITS(h->group_start_code);
    GET_BITS(h->drop_frame_flag, 1);
    GET_BITS(h->time_code_hours, 5);
    GET_BITS(h->time_code_minutes, 6);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->time_code_seconds, 6);
    GET_BITS(h->time_code_pictures, 6);
    GET_BITS(h->closed_gop, 1);
    GET_BITS(h->broken_link, 1);
    return NEXT_BYTE(buf);
}

/* picture_header(), the fields in the standard's order. In MPEG-2 the vector ranges in it have fixed values and a picture coding
 * extension must follow. acc, nxt, cnt and p are the bit reader (READ_WORD). */
char *parsePsc(M2vObj *hn, char *buf)
{
    Mpeg2Ext *h = &hn->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = MPV_UDLVL_PIC;
    h->psc_count++;
    if ((h->next_code != 0 && h->next_code != MPV_DLM_PIC) || h->next_ext_id != 0) {
        h->error_count++;
    }
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    OPEN_BITS(h->picture_start_code);
    GET_BITS(h->temporal_reference, 10);
    GET_BITS(h->picture_coding_type, 3);
    GET_BITS(h->vbv_delay, 16);
    if (h->picture_coding_type < M2V_PICTYPE_I || h->picture_coding_type > M2V_PICTYPE_B) {
        h->error_count++;
    }
    if (h->picture_coding_type == M2V_PICTYPE_P || h->picture_coding_type == M2V_PICTYPE_B) {
        GET_BITS(h->full_pel_forward_vector, 1);
        GET_BITS(h->forward_f_code, 3);
        if (h->full_pel_forward_vector != 0) {
            h->error_count++;
        }
        if (h->forward_f_code != 7) { /* MPEG-2 has it in the extension */
            h->error_count++;
        }
    }
    if (h->picture_coding_type == M2V_PICTYPE_B) {
        GET_BITS(h->full_pel_backward_vector, 1);
        GET_BITS(h->backward_f_code, 3);
        if (h->full_pel_backward_vector != 0) {
            h->error_count++;
        }
        if (h->backward_f_code != 7) {
            h->error_count++;
        }
    }
    for (;;) {
        GET_BITS(h->extra_bit_picture, 1);
        if (h->extra_bit_picture == 0) {
            break;
        }
        GET_BITS(h->extra_information_picture, 8);
    }
    h->picture_count[h->picture_coding_type]++;
    h->next_code = MPV_DLM_EXT;
    h->next_ext_id = M2V_EXTID_PICTURE_CODING;
    return NEXT_BYTE(buf);
}
