/* CRI M2V: skipping a picture. */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"

/* Goes to the next picture, group, sequence header or sequence end. */
void M2V_SkipFrm(M2vObj *hn, SjObj *sj)
{
    int err;
    int kind;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_SKIP_FRM));
        return;
    }
    err = MPV_ERR_NO_DELIM;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & MPV_DLM_M_PIC) {
            err = 0;
            break;
        }
        if (MPV_MoveChunk(sj, SJ_LIN_DATA, 4) != 4) {
            break;
        }
    }
    M2VERR_SetCode(hn, err);
}

/* No macroblock decoder is in this library. */
void M2V_DecodeFrm(void)
{
}
