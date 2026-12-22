/* CRI M2V: what the headers read last have said. */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"

void M2V_GetPicAtr(M2vObj *hn, M2vPicAtr *picatr)
{
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(0x0C));
        return;
    }
    *picatr = hn->picatr;
}

void M2V_GetBitRate(M2vObj *hn, int *bit_rate)
{
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(0x0D));
        return;
    }
    *bit_rate = h->bit_rate;
}

void M2V_GetVbvBufSiz(M2vObj *hn, int *vbv_size, int *vbv_delay, int *reserved)
{
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(0x0F));
        return;
    }
    *vbv_size = h->vbv_buffer_size * 2048;
    *vbv_delay = h->vbv_delay;
    *reserved = -1;
}

void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link)
{
    Mpeg2Ext *h = &hn->ext;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, MPV_ERR_HN(0x0E));
        return;
    }
    *closed_gop = h->closed_gop;
    *broken_link = h->broken_link;
}
