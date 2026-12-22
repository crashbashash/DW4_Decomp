/* CRI M2V: what the headers read last have said. */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"

void M2V_GetPicAtr(M2vObj *hn, M2vPicAtr *picatr)
{
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_PIC_ATR));
        return;
    }
    *picatr = hn->picatr;
}

/* The bit rate in units of MPV_BITRATE_UNIT. */
void M2V_GetBitRate(M2vObj *hn, int *bit_rate)
{
    Mpeg2Ext *ext = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_BIT_RATE));
        return;
    }
    *bit_rate = ext->bit_rate;
}

/* The VBV buffer size in bytes and the VBV delay. The third value, which MPV works out from the delay, is always -1 here. */
void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved)
{
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_VBV_BUF_SIZ));
        return;
    }
    *vbv_size = h->vbv_buffer_size * MPV_VBV_UNIT;
    *vbv_delay = h->vbv_delay;
    *reserved = -1;
}

/* The two flags of the last group of pictures: closed_gop, its first B pictures need no picture of the group before;
 * broken_link, they do and that one is gone, so they would come out wrong. */
void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link)
{
    Mpeg2Ext *ext = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(MPV_FN_GET_LINK_FLG));
        return;
    }
    *closed_gop = ext->closed_gop;
    *broken_link = ext->broken_link;
}
