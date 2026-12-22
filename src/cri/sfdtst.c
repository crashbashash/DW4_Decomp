/* SFTST: the time stabiliser. The time of the audio comes in steps, too coarse to show frames by, so the time given out runs with a
 * finer clock and is corrected when the two drift apart on average. sfadxt_GetTimeTst calls SFTST_Calc each time the time is
 * asked for. SFDEB_InitTst sets a buffer for a log of it. */
#include <stdio.h>
#include <string.h>
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfadxt.h"

static int sftst_debout_siz = 0;
static char *sftst_debout_buf = 0;
static SfdTst *sftst_last = 0;
static char *sftst_debout_write = 0;
static char *sftst_debout_round = 0;

void sftst_ResetHist(SfdTst *tst);
int sftst_UpdateMovAve(SfdTst *tst, int value);
void sftst_ModifyHist(SfdTst *tst, int delta);
void sftst_DebWrite(SfdTst *tst);
int sftst_CalcMovAve(SfdTst *tst);
void sftst_DebInit(void);

/* The stabiliser's defaults. The average is over 10 differences. An average below one field (16683 us) is left alone; a
 * difference above 0.2 s makes the output jump to the master. Nothing is added at a start or after a pause. */
void SFTST_Create(SfdTst *tst)
{
    memset(tst, 0, sizeof(SfdTst));
    tst->tstflg = 1;
    tst->pastat = 0;
    tst->adjmode = 0;
    tst->adjflg = 1;
    tst->count = 10;
    sftst_ResetHist(tst);
    tst->master.num = 0;
    tst->master.den = 1;
    tst->help.num = 0;
    tst->help.den = 1;
    tst->out.num = 0;
    tst->out.den = 1;
    tst->tolerance.num = 16683;
    tst->tolerance.den = 1000000;
    tst->excess.num = 200000;
    tst->excess.den = 1000000;
    tst->adj_start.num = 0;
    tst->adj_start.den = 1000000;
    tst->adj_poff.num = 0;
    tst->adj_poff.den = 1000000;
    tst->base_hlp = -1;
    tst->base_out = 0;
    tst->mt_max = 0;
    tst->adj_limit = 0;
    tst->adj_front = 0;
    tst->adj_rear = 0;
    tst->resethist = 0;
    tst->excesserr = 0;
    tst->movave_1st = 0;
    tst->movave_2nd = 0;
    tst->diff_l_max = 0;
    tst->diff_l_min = 0;
    tst->diff_a_max = 0;
    tst->diff_a_min = 0;
    sftst_DebInit();
}

void sftst_ResetHist(SfdTst *tst)
{
    memset(tst->values, 0, sizeof(tst->values));
    tst->pos = 0;
    tst->resethist++;
}

/* The settings of the stabiliser, which the audio module takes from the handle's conditions SFD_COND_TST*. With the flag 0
 * the master's time is given out as it is. The others are the average difference that is left alone, the difference after
 * which the output jumps, what is added to the master's time at the first start (adj_start) and when a pause ends
 * (adj_poff), and how many values the moving average has. */
void SFTST_SetTstFlg(SfdTst *tst, int value)
{
    tst->tstflg = value;
}

void SFTST_SetTolerance(SfdTst *tst, SfdRatio *time)
{
    tst->tolerance = *time;
}

void SFTST_SetExcessErr(SfdTst *tst, SfdRatio *time)
{
    tst->excess = *time;
}

void SFTST_SetAdjStart(SfdTst *tst, SfdRatio *time)
{
    tst->adj_start = *time;
}

void SFTST_SetAdjPoff(SfdTst *tst, SfdRatio *time)
{
    tst->adj_poff = *time;
}

void SFTST_SetMovaveRange(SfdTst *tst, int count)
{
    if (count > 0) {
        tst->count = count;
    }
}

void SFTST_Pause(SfdTst *tst, unsigned int pastat)
{
    tst->pastat = pastat;
}

void SFTST_SetAdjFlg(SfdTst *tst, int adjflg)
{
    tst->adjflg = adjflg;
}

void SFTST_GoNextFrame(SfdTst *tst, SfdRatio *ratio)
{
    if (tst->adjflg == 0) {
        tst->out.num += tst->out.den * ratio->num / ratio->den;
    }
}

/* Makes the output time out from the master's time mt (the audio's, which moves in steps) and the help clock hlp (fine, but not
 * the audio's). The output runs on with the help clock from a base, a pair of times (base_hlp, base_out); correcting it means to
 * set a new base. While the master runs (adjmode 1) that happens when the difference is too large, once or on average. While it
 * stands (adjmode 0) the output waits for it. The output never goes back. */
void SFTST_Calc(SfdTst *tst, SfdRatio *mt, SfdRatio *hlp, SfdRatio *out)
{
    long offset;
    long est;
    long excess;
    long ave;
    long tol;
    long halves;
    long step;
    long now;
    int diff;

    if (hlp->den == 1 || tst->tstflg == 0) {
        *out = *mt;
        return;
    }
    /* the master may not go back either */
    mt->num = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
    /* the master has begun to move, at the start or after a pause: the first base is its time */
    if (tst->pastat == 1) {
        tst->adjmode = 0;
    } else if (tst->adjmode == 0) {
        if (mt->num > tst->mt_max) {
            tst->adjmode = 1;
            if (tst->base_hlp == -1) {
                offset = mt->den * tst->adj_start.num / tst->adj_start.den;
            } else {
                offset = mt->den * tst->adj_poff.num / tst->adj_poff.den;
            }
            tst->base_hlp = hlp->num;
            tst->base_out = mt->num + offset;
            sftst_ResetHist(tst);
        } else if (tst->adjflg == 0) {
            tst->adjmode = 1;
        }
    }
    tst->mt_max = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
    /* est: where the output would be without a correction */
    if (tst->base_hlp != -1) {
        est = tst->base_out + mt->den * (hlp->num - tst->base_hlp) / hlp->den;
    } else {
        est = 0;
    }
    if (tst->adjmode == 0) {
        if (tst->mt_max < est) { /* waits: at the master, or where it was once the audio has ended */
            if (tst->adjflg != 0) {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->mt_max;
            } else {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->out.num;
            }
            tst->adj_limit++;
        }
    } else if (tst->adjflg == 1) {
        /* far away: jumps to the master */
        excess = mt->den * tst->excess.num / tst->excess.den;
        if (excess < ((mt->num - est < 0) ? -(mt->num - est) : mt->num - est)) {
            tst->base_hlp = hlp->num;
            tst->base_out = mt->num;
            sftst_ResetHist(tst);
            tst->excesserr++;
        } else {
            /* too far away on average: moves by whole halves of the tolerance towards the master */
            ave = sftst_UpdateMovAve(tst, (int)(mt->num - est));
            tol = mt->den * tst->tolerance.num / tst->tolerance.den;
            if (tol < ((ave < 0) ? -ave : ave)) {
                if (tol < ave) {
                    halves = ave * 2 / tol - 1;
                    tst->adj_front += (int)halves;
                } else {
                    halves = ave * 2 / tol + 1;
                    tst->adj_rear -= (int)halves;
                }
                step = halves * tol / 2;
                tst->base_hlp = hlp->num;
                tst->base_out = est + step;
                sftst_ModifyHist(tst, (int)step);
            }
        }
    }
    if (tst->base_hlp != -1) {
        now = tst->base_out + mt->den * (hlp->num - tst->base_hlp) / hlp->den;
    } else {
        now = 0;
    }
    out->num = now;
    out->den = mt->den;
    if (out->num < tst->out.num) {
        out->num = tst->out.num;
        out->den = tst->out.den;
    }
    tst->master.num = mt->num;
    tst->master.den = mt->den;
    tst->help.num = hlp->num;
    tst->help.den = hlp->den;
    tst->out.num = out->num;
    tst->out.den = out->den;
    /* for the debug print */
    diff = (int)(mt->num - out->num);
    if (tst->adjmode == 0) {
        tst->diff_l_max = (tst->diff_l_max > diff) ? tst->diff_l_max : diff;
        tst->diff_l_min = (tst->diff_l_min < diff) ? tst->diff_l_min : diff;
    } else {
        tst->diff_a_max = (tst->diff_a_max > diff) ? tst->diff_a_max : diff;
        tst->diff_a_min = (tst->diff_a_min < diff) ? tst->diff_a_min : diff;
    }
    sftst_last = tst;
    sftst_DebWrite(tst);
}

/* Takes up a new difference in place of the oldest, and returns the average of the last tst->count. */
int sftst_UpdateMovAve(SfdTst *tst, int value)
{
    int *pos = &tst->pos;
    int no = *pos;
    int average;
    tst->values[no % tst->count] = value;
    *pos = no + 1;
    average = sftst_CalcMovAve(tst);
    tst->movave_1st = average;
    tst->movave_2nd = average;
    return average;
}

void sftst_ModifyHist(SfdTst *tst, int delta)
{
    int i;
    for (i = 0; i < tst->count; i++) {
        tst->values[i] -= delta;
    }
    tst->movave_2nd = sftst_CalcMovAve(tst);
}

int sftst_CalcMovAve(SfdTst *tst)
{
    int count = tst->count;
    int sum = 0;
    int i;
    for (i = 0; i < count; i++) {
        sum += tst->values[i];
    }
    return sum / count;
}

void SFDEB_InitTst(char *buf, int size)
{
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}

/* Writes the names of the columns at the start of the log, if a buffer was given; the log comes round to the place behind
 * them. */
void sftst_DebInit(void)
{
    char heading[] = "tst, help_time_sec, help_time_msec, help_time_64, help_time, mt_max, master_time, out_time,  mt_ot, mtmax_ot,  diff_l_max, diff_l_min, diff_a_max, tst->diff_a_min, pastat, adjmode, resethist, excesserr, adj_limit, adj_front, adj_rear,  movave_1st, movave_2nd,  adxt_stat \n\n";
    if (sftst_debout_buf != 0) {
        memset(sftst_debout_buf, 0, sftst_debout_siz);
        sftst_debout_write = sftst_debout_buf;
        strcpy(sftst_debout_write, heading);
        sftst_debout_write += strlen(heading);
        sftst_debout_round = sftst_debout_write;
    }
}

/* Appends one line of the timing state under the header text; the log wraps back to its first
 * line when less than 1 KB is left. */
void sftst_DebWrite(SfdTst *tst)
{
    char buf[256];
    int len;

    if (sftst_debout_buf == 0)
        return;
    len = sprintf(buf, "%p, %ld, %ld, %08lX%08lX, %ld, %ld, %ld, %ld,   %ld, %ld,   %ld, %ld, %ld, %ld,   %ld, %ld,   %ld, %ld, %ld, %ld, %ld,   %ld, %ld,   %ld \n", tst,
                  tst->help.num / tst->help.den,
                  (long)UTY_MulDiv(1000, tst->help.num, tst->help.den),
                  tst->help.num >> 32, tst->help.num, tst->help.num & 0x7FFFFFFF,
                  tst->mt_max, tst->master.num, tst->out.num,
                  tst->master.num - tst->out.num, tst->mt_max - tst->out.num,
                  (long)tst->diff_l_max, (long)tst->diff_l_min, (long)tst->diff_a_max, (long)tst->diff_a_min,
                  (long)tst->pastat, (long)tst->adjmode, (long)tst->resethist, (long)tst->excesserr,
                  (long)tst->adj_limit, (long)tst->adj_front, (long)tst->adj_rear,
                  (long)tst->movave_1st, (long)tst->movave_2nd, (long)sfadxt_stat);
    strcpy(sftst_debout_write, buf);
    sftst_debout_write += len;
    if (sftst_debout_write >= sftst_debout_buf + sftst_debout_siz - 1024)
        sftst_debout_write = sftst_debout_round;
}
