/* CRI PL2ENC: the Dolby Pro Logic II encoder. One mono sample becomes a left/right pair whose front
 * part follows the position's pan and whose surround part goes out of phase through a short delay. */
#include "dw4/cri/pl2enc.h"
#include <string.h>
#include "dw4/cri/svm.h"

/* the build string, read so that it is linked */
static volatile char pl2enc_ver_str[45] = "\nPL2ENC Ver.1.01 Build:Oct  6 2004 11:47:17\n";
static int pl2enc_init_cnt = 0;
static Pl2EncErrFunc pl2enc_err_func = 0;
static void *pl2enc_err_obj = 0;
/* The gains of a pan in 1/4096: 4096 * cos(pi / 2 * i / 254) for 0 to 254; -1 ends it. */
static const int pl2enc_gain_tbl[256] = {
    4096, 4096, 4096, 4095, 4095, 4094, 4093, 4092, 4091, 4090, 4088, 4087, 4085, 4083, 4081, 4078, 4076, 4073, 4071,
    4068, 4065, 4062, 4058, 4055, 4051, 4047, 4043, 4039, 4035, 4030, 4026, 4021, 4016, 4011, 4006, 4000, 3995, 3989,
    3983, 3977, 3971, 3965, 3959, 3952, 3945, 3938, 3931, 3924, 3917, 3909, 3902, 3894, 3886, 3878, 3870, 3861, 3853,
    3844, 3835, 3826, 3817, 3808, 3799, 3789, 3779, 3770, 3760, 3749, 3739, 3729, 3718, 3707, 3697, 3686, 3675, 3663,
    3652, 3640, 3629, 3617, 3605, 3593, 3581, 3568, 3556, 3543, 3530, 3517, 3504, 3491, 3478, 3464, 3451, 3437, 3423,
    3409, 3395, 3381, 3367, 3352, 3337, 3323, 3308, 3293, 3278, 3262, 3247, 3232, 3216, 3200, 3184, 3168, 3152, 3136,
    3120, 3103, 3086, 3070, 3053, 3036, 3019, 3002, 2984, 2967, 2950, 2932, 2914, 2896, 2878, 2860, 2842, 2824, 2805,
    2787, 2768, 2750, 2731, 2712, 2693, 2674, 2654, 2635, 2616, 2596, 2576, 2557, 2537, 2517, 2497, 2477, 2456, 2436,
    2416, 2395, 2375, 2354, 2333, 2312, 2291, 2270, 2249, 2228, 2207, 2185, 2164, 2142, 2121, 2099, 2077, 2055, 2033,
    2011, 1989, 1967, 1945, 1922, 1900, 1878, 1855, 1832, 1810, 1787, 1764, 1741, 1718, 1695, 1672, 1649, 1626, 1603,
    1579, 1556, 1532, 1509, 1485, 1462, 1438, 1414, 1390, 1366, 1343, 1319, 1295, 1271, 1246, 1222, 1198, 1174, 1150,
    1125, 1101, 1076, 1052, 1027, 1003, 978, 954, 929, 904, 880, 855, 830, 805, 780, 756, 731, 706, 681, 656, 631,
    606, 581, 556, 530, 505, 480, 455, 430, 405, 379, 354, 329, 304, 278, 253, 228, 203, 177, 152, 127, 101, 76, 51,
    25, 0, -1
};

#define PL2ENC_POS_MAX 127
#define PL2ENC_DEF_DELAY 64     /* samples, at 48000 Hz */
#define PL2ENC_DELAY_RATE 750   /* the delay is one 750th of a second */

/* the surround matrix, in 1/4096 */
#define PL2ENC_SURR_MAIN 3567
#define PL2ENC_SURR_CROSS 2006

void pl2enc_CallErr(const char *message);
void pl2enc_EntryErrFunc(Pl2EncErrFunc func, void *obj);
void pl2enc_Init(int reserved);
void pl2enc_Finish(int reserved);
Pl2Enc *pl2enc_Create(void *work, int wksize);
void pl2enc_Destroy(Pl2Enc *pl2);
void pl2enc_ExecOneSmpl(Pl2Enc *pl2, short in, short *out_l, short *out_r);
void pl2enc_ExecOneBlk(Pl2Enc *pl2, short *in, short *out_l, short *out_r);
void pl2enc_SetPos(Pl2Enc *pl2, int x, int y);
void pl2enc_SetSfreq(Pl2Enc *pl2, int sfreq);
void pl2enc_Reset(Pl2Enc *pl2);

void pl2enc_Lock(void)
{
    SVM_Lock();
}

void pl2enc_Unlock(void)
{
    SVM_Unlock();
}

void PL2ENC_EntryErrFunc(Pl2EncErrFunc func, void *obj)
{
    pl2enc_Lock();
    pl2enc_EntryErrFunc(func, obj);
    pl2enc_Unlock();
}

void pl2enc_EntryErrFunc(Pl2EncErrFunc func, void *obj)
{
    pl2enc_err_func = func;
    pl2enc_err_obj = obj;
}

void pl2enc_CallErr(const char *message)
{
    if (pl2enc_err_func != 0) {
        pl2enc_err_func(pl2enc_err_obj, message);
    }
}

void PL2ENC_Init(int reserved)
{
    pl2enc_Lock();
    pl2enc_Init(reserved);
    pl2enc_Unlock();
}

void pl2enc_Init(int reserved)
{
    pl2enc_ver_str;
    pl2enc_init_cnt++;
}

void PL2ENC_Finish(int reserved)
{
    pl2enc_Lock();
    pl2enc_Finish(reserved);
    pl2enc_Unlock();
}

void pl2enc_Finish(int reserved)
{
    pl2enc_init_cnt--;
}

Pl2Enc *PL2ENC_Create(void *work, int wksize)
{
    Pl2Enc *pl2;

    pl2enc_Lock();
    pl2 = pl2enc_Create(work, wksize);
    pl2enc_Unlock();
    return pl2;
}

Pl2Enc *pl2enc_Create(void *work, int wksize)
{
    Pl2Enc *pl2;
    unsigned int addr;

    pl2enc_ver_str;
    if (work == 0) {
        pl2enc_CallErr("E03090101 : NULL pointer is specified.");
        return 0;
    }
    if (wksize < PL2ENC_WORK_SIZE) {
        pl2enc_CallErr("E03090102 : Work size is too short.");
        return 0;
    }
    addr = (unsigned int)work;
    if (addr & 3) {
        addr = addr - (addr & 3) + 4;
    }
    pl2 = (Pl2Enc *)addr;
    memset(pl2, 0, sizeof(*pl2));
    pl2->work = work;
    pl2->wksize = wksize;
    addr = (unsigned int)(pl2 + 1);
    if (addr & 3) {
        addr = addr - (addr & 3) + 4;
    }
    pl2->dly_l = (int *)addr;
    pl2->dly_r = (int *)(addr + PL2ENC_MAX_DELAY * sizeof(int));
    pl2enc_Reset(pl2);
    if (addr + 2 * PL2ENC_MAX_DELAY * sizeof(int) > (unsigned int)work + wksize) {
        pl2enc_CallErr("E03091001 : Work size is too short.");
        return 0;
    }
    return pl2;
}

void PL2ENC_Destroy(Pl2Enc *pl2)
{
    pl2enc_Lock();
    pl2enc_Destroy(pl2);
    pl2enc_Unlock();
}

void pl2enc_Destroy(Pl2Enc *pl2)
{
    memset(pl2, 0, sizeof(*pl2));
}

void PL2ENC_Reset(Pl2Enc *pl2)
{
    pl2enc_Lock();
    pl2enc_Reset(pl2);
    pl2enc_Unlock();
}

void pl2enc_Reset(Pl2Enc *pl2)
{
    int i;

    for (i = 0; i < PL2ENC_MAX_DELAY; i++) {
        pl2->dly_l[i] = 0;
        pl2->dly_r[i] = 0;
    }
    pl2->dly_pos = 0;
    pl2->dly_len = PL2ENC_DEF_DELAY;
}

void PL2ENC_ExecOneSmpl(Pl2Enc *pl2, short in, short *out_l, short *out_r)
{
    pl2enc_Lock();
    pl2enc_ExecOneSmpl(pl2, in, out_l, out_r);
    pl2enc_Unlock();
}

void pl2enc_ExecOneSmpl(Pl2Enc *pl2, short in, short *out_l, short *out_r)
{
    int gain_s, gain_c;     /* surround and front */
    int left, right;
    int surr_l, surr_r;
    int mix_l, mix_r;

    gain_s = pl2enc_gain_tbl[pl2->gain_s];
    left = (in * pl2enc_gain_tbl[pl2->gain_l]) >> 12;
    right = (in * pl2enc_gain_tbl[pl2->gain_r]) >> 12;
    surr_l = (left * gain_s) >> 12;
    surr_r = (right * gain_s) >> 12;
    gain_c = pl2enc_gain_tbl[pl2->gain_c];
    mix_l = ((left * gain_c) >> 12) + pl2->dly_l[pl2->dly_pos];
    mix_r = ((right * gain_c) >> 12) + pl2->dly_r[pl2->dly_pos];
    if (mix_l > 32767) {
        mix_l = 32767;
    } else if (mix_l < -32768) {
        mix_l = -32768;
    }
    if (mix_r > 32767) {
        mix_r = 32767;
    } else if (mix_r < -32768) {
        mix_r = -32768;
    }
    pl2->dly_l[pl2->dly_pos] = (surr_l * -PL2ENC_SURR_MAIN + surr_r * -PL2ENC_SURR_CROSS) >> 12;
    *out_l = mix_l;
    pl2->dly_r[pl2->dly_pos] = (surr_r * PL2ENC_SURR_MAIN + surr_l * PL2ENC_SURR_CROSS) >> 12;
    *out_r = mix_r;
    pl2->dly_pos++;
    if (pl2->dly_pos >= pl2->dly_len) {
        pl2->dly_pos = 0;
    }
}

void PL2ENC_ExecOneBlk(Pl2Enc *pl2, short *in, short *out_l, short *out_r)
{
    pl2enc_Lock();
    pl2enc_ExecOneBlk(pl2, in, out_l, out_r);
    pl2enc_Unlock();
}

/* A block of samples; unlike the single ones it always takes the delay lines from their start. Nothing calls
 * PL2ENC_ExecOneBlk, which leads here. */
void pl2enc_ExecOneBlk(Pl2Enc *pl2, short *in, short *out_l, short *out_r)
{
    int i;
    int gain_s, gain_c;     /* surround and front */
    int left, right;
    int surr_l, surr_r;
    int mix_l, mix_r;
    int *dly_l;
    int *dly_r;

    dly_r = pl2->dly_r;
    dly_l = pl2->dly_l;
    for (i = 0; i < PL2ENC_BLK_SMPL; i++) {
        gain_s = pl2enc_gain_tbl[pl2->gain_s];
        left = (in[i] * pl2enc_gain_tbl[pl2->gain_l]) >> 12;
        right = (in[i] * pl2enc_gain_tbl[pl2->gain_r]) >> 12;
        surr_l = (left * gain_s) >> 12;
        surr_r = (right * gain_s) >> 12;
        gain_c = pl2enc_gain_tbl[pl2->gain_c];
        mix_l = ((left * gain_c) >> 12) + *dly_l;
        mix_r = ((right * gain_c) >> 12) + *dly_r;
        if (mix_l > 32767) {
            mix_l = 32767;
        } else if (mix_l < -32768) {
            mix_l = -32768;
        }
        if (mix_r > 32767) {
            mix_r = 32767;
        } else if (mix_r < -32768) {
            mix_r = -32768;
        }
        *dly_l = (surr_l * -PL2ENC_SURR_MAIN + surr_r * -PL2ENC_SURR_CROSS) >> 12;
        out_l[i] = mix_l;
        dly_l++;
        *dly_r = (surr_r * PL2ENC_SURR_MAIN + surr_l * PL2ENC_SURR_CROSS) >> 12;
        dly_r++;
        out_r[i] = mix_r;
    }
}

void PL2ENC_SetPos(Pl2Enc *pl2, int x, int y)
{
    pl2enc_Lock();
    pl2enc_SetPos(pl2, x, y);
    pl2enc_Unlock();
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

void pl2enc_SetPos(Pl2Enc *pl2, int x, int y)
{
    if (pl2 == 0) {
        pl2enc_CallErr("E03090306 : NULL pointer is specified.");
        return;
    }
    if (x < -PL2ENC_POS_MAX || x > PL2ENC_POS_MAX || y < -PL2ENC_POS_MAX || y > PL2ENC_POS_MAX) {
        pl2enc_CallErr("E03090307 : Illegal parameter is specified.");
        return;
    }
    pl2->gain_l = ABS(x + PL2ENC_POS_MAX);
    pl2->gain_r = ABS(x - PL2ENC_POS_MAX);
    pl2->gain_c = ABS(y + PL2ENC_POS_MAX);
    pl2->gain_s = ABS(y - PL2ENC_POS_MAX);
}

void PL2ENC_SetSfreq(Pl2Enc *pl2, int sfreq)
{
    pl2enc_Lock();
    pl2enc_SetSfreq(pl2, sfreq);
    pl2enc_Unlock();
}

void pl2enc_SetSfreq(Pl2Enc *pl2, int sfreq)
{
    int len;

    if (pl2 == 0) {
        pl2enc_CallErr("E03091601 : NULL pointer is specified.");
        return;
    }
    if (sfreq <= 0) {
        pl2enc_CallErr("E03091602 : Illegal parameter is specified.");
        return;
    }
    len = sfreq / PL2ENC_DELAY_RATE;
    pl2->sfreq = sfreq;
    if (len > PL2ENC_MAX_DELAY) {
        len = PL2ENC_MAX_DELAY;
    } else if (len < 1) {
        len = 1;
    }
    pl2->dly_len = len;
}
