/* CRI M2V: start-up, the handles and their conditions. mpvinst.c gives these functions to MPV. */
#include "dw4/cri/m2v.h"
#include <string.h>
#include "dw4/cri/mpv.h"

static const char m2vlib_version[] = "\nCRI M2V/PS2EE Ver.1.945 Build:Oct  6 2004 11:36:26\n\0Append: GCC2096 SCE2810\n";

/* nothing reads the default conditions and the build record */
const int m2vlib_default_cond[MPV_COND_MAX] = {
    [MPV_COND_RECOVER] = 1,
    [2] = 1,
    [MPV_COND_BUFFMT] = 2,
    [MPV_COND_MBCB_INTERVAL] = 0x7FFFFFFF,
    [MPV_COND_MBCB_FN] = (int)MPV_MbCbFn
};
const int m2vlib_build_inf[3] = {0x5A5A5A5A, sizeof(M2vLibWork), M2V_HN_SIZE};
static const int m2vlib_endian_mark = 0x01020304;
static const char *volatile m2vlib_version_ptr;
static M2vLibWork m2vlib_libwork;
static M2vObj *m2vlib_m2vobj;

/* A library built for the other byte order stops here. */
#define M2V_CHK_ENDIAN()                      \
    do {                                      \
        if (*(unsigned char *)&m2vlib_endian_mark != 4) {     \
            for (;;) {                        \
                ((void (*)(void))-1)();       \
            }                                 \
        }                                     \
    } while (0)

void m2vlib_SetCondAll(int no, M2vCondFn fn);
M2vObj *m2vlib_SearchFreeHn(void);
M2vObj *m2vlib_InitHn(M2vObj *hn);
void m2vlib_InitPicAtr(M2vPicAtr *picatr);
void m2vlib_InitObjTbl(void);
void m2vlib_InitWork(int nobj, char *work, unsigned int size);

const char *M2V_GetVersionStr(void)
{
    return m2vlib_version;
}

/* Whether the stream is MPEG-2: a sequence extension follows its first sequence header. */
int M2V_IsDecodable(char *buf, int size)
{
    char *p;

    p = MPV_SearchDelim(buf, size, MPV_DLM_SEQ);
    if (p == 0) {
        return 0;
    }
    p += 4;
    size -= p - buf;
    if (size <= 0) {
        return 0;
    }
    buf = p;
    p = MPV_SearchDelim(buf, size, MPV_DLM_ANY);
    if (p == 0) {
        return 0;
    }
    if ((MPV_CheckDelim(p) & MPV_DLM_EXT) == 0) {
        return 0;
    }
    p += 4;
    size -= p - buf;
    if (size <= 0) {
        return 0;
    }
    return (*(unsigned char *)p >> 4) == M2V_EXTID_SEQUENCE;
}

void M2V_Init(int nobj, char *work, unsigned int size)
{
    M2V_CHK_ENDIAN();
    m2vlib_version_ptr = m2vlib_version;
    M2VERR_Init();
    M2VHDEC_Init();
    m2vlib_InitWork(nobj, work, size);
    m2vlib_InitObjTbl();
}

/* Marks all handles as free. */
void m2vlib_InitObjTbl(void)
{
    int i;
    int nobj = m2vlib_libwork.nobj;
    M2vObj *hn = m2vlib_libwork.obj;

    for (i = 0; i < nobj; i++) {
        hn->stat = M2V_HN_FREE;
        hn++;
    }
}

/* The work area for the handles, from an aligned address on; for fewer than nobj when it is too small. */
void m2vlib_InitWork(int nobj, char *work, unsigned int size)
{
    while (size < nobj * M2V_OBJ_WORK_SIZE + M2V_WORK_ALIGN) {
        nobj--;
    }
    work = (char *)(((int)work + M2V_WORK_ALIGN - 1) & ~(M2V_WORK_ALIGN - 1));
    memset(work, 0, nobj * M2V_OBJ_WORK_SIZE);
    m2vlib_libwork.nobj = nobj;
    m2vlib_libwork.obj = (M2vObj *)work;
}

void m2vlib_InitPicAtr(M2vPicAtr *picatr)
{
    picatr->horizontal_size = 0;
    picatr->vertical_size = 0;
    picatr->mb_width = 0;
    picatr->mb_height = 0;
    picatr->frame_rate_code = 0;
    picatr->temporal_reference = 0;
    picatr->picture_coding_type = 0;
    picatr->drop_frame_flag = 0;
    picatr->time_code_hours = 0;
    picatr->time_code_minutes = 0;
    picatr->time_code_seconds = 0;
    picatr->time_code_pictures = 0;
    picatr->gsc_count = 0;
    picatr->shc_count = 0;
    picatr->picture_structure = M2V_PICSTRUCT_FRAME;
    picatr->chroma_format = M2V_CHROMA_420;
    picatr->chroma_pos_h = M2V_CHROMAPOS_COSITED;
    picatr->chroma_pos_v = M2V_CHROMAPOS_CENTRE;
    picatr->bit_rate = 0;
    picatr->vbv_buffer_size = 0;
    picatr->display_horizontal_size = -1;
    picatr->display_vertical_size = -1;
    picatr->field_count = 0;
    picatr->progressive_frame = 1;
    picatr->top_field_first = 0;
    picatr->repeat_first_field = 0;
    picatr->second_field = 0;
    picatr->aspect_ratio_information = 1; /* square pixels */
    picatr->constrained_parameters_flag = 0;
    picatr->frame_rate_extension_n = 0;
    picatr->frame_rate_extension_d = 0;
    picatr->profile_and_level_indication = M2V_ATR_NONE;
    picatr->progressive_sequence = 0;
    picatr->low_delay = M2V_ATR_NONE;
    picatr->video_format = M2V_ATR_NONE;
    picatr->colour_description = 0;
    picatr->colour_primaries = M2V_ATR_NONE;
    picatr->transfer_characteristics = M2V_ATR_NONE;
    picatr->matrix_coefficients = M2V_ATR_NONE;
}

void M2V_Finish(void)
{
}

M2vObj *M2V_Create(void)
{
    M2vObj *hn = m2vlib_SearchFreeHn();

    if (hn != 0) {
        return m2vlib_InitHn(hn);
    }
    return 0;
}

M2vObj *m2vlib_SearchFreeHn(void)
{
    M2vObj *hn = m2vlib_libwork.obj;
    int i;

    for (i = 0; i < m2vlib_libwork.nobj; i++, hn++) {
        if (hn->stat == M2V_HN_FREE) {
            return hn;
        }
    }
    return 0;
}

M2vObj *m2vlib_InitHn(M2vObj *hn)
{
    memcpy(hn->cond, m2vlib_libwork.cond, sizeof(hn->cond));
    M2VHDEC_InitHn(hn);
    m2vlib_InitPicAtr(&hn->picatr);
    hn->stat = M2V_HN_USED;
    return hn;
}

void M2V_Destroy(M2vObj *hn)
{
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_DESTROY));
        return;
    }
    hn->stat = M2V_HN_FREE;
}

/* M2V's side of MPV_MbCbFn, the function called between macroblocks when the application has set none: it does nothing. */
void M2V_MbCbFn(void)
{
}

/* Sets condition `no` (MPV_COND_*) of a handle, or without one of all handles and the default for new ones. */
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn)
{
    M2vCondFn *cond;

    if (no == MPV_COND_MBCB_FN && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_SET_COND));
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}

/* Sets a condition of all handles in use. */
void m2vlib_SetCondAll(int no, M2vCondFn fn)
{
    M2vObj *hn;
    int nobj;
    int i;

    nobj = m2vlib_libwork.nobj;
    hn = m2vlib_libwork.obj;
    for (i = 0; i < nobj; i++, hn++) {
        if (hn->stat == M2V_HN_USED) {
            hn->cond[no] = fn;
        }
    }
}

int M2VLIB_CheckHn(M2vObj *hn)
{
    m2vlib_m2vobj = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat == M2V_HN_USED ? 0 : -1;
}
