/* SFCON: the playback of several files behind one another as one stream. The time of each file begins at 0, so the lengths of
 * those before are kept: SfdTim.queue brings them from the audio module to the video module, SfdTim.tally adds them up. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

int SFD_SetConcatPlay(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_CONCAT_PLAY));
    }
    SFSET_SetCond(hn, SFD_COND_LNKSTM, 1);
    return 0;
}

int SFCON_IsEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    return SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0;
}

int SFCON_IsSystemEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_SYSTEM_ENDCODE_SKIP) != 0) {
        return 1;
    }
    return 0;
}

int SFCON_IsVideoEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_VIDEO_ENDCODE_SKIP) != 0) {
        return 1;
    }
    return 0;
}

void SFCON_UpdateConcatTime(void *sfd, int time) {
    SfdPly *hn = sfd;
    int cs;
    SfdTim *tim = &hn->tim;
    int total;
    int count;

    SFLIB_LockCs(&cs);
    total = tim->tally.total + time;
    count = tim->tally.count;
    count++;
    tim->tally.total = total;
    tim->tally.history[count % SFCON_NHIST] = total;
    tim->tally.count = count;
    SFLIB_UnlockCs(&cs);
}

/* Queues the length of a file's audio, in samples, for the video module to take when it gets to that file's end. 0 when the
 * queue is full. */
int SFCON_WriteTotSmplQue(void *sfd, int nsmpl, int sfreq) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    int cs;
    int ok = 0;

    SFLIB_LockCs(&cs);
    if (tim->queue.wr - tim->queue.rd < SFCON_NHIST) {
        tim->queue.sfreq = sfreq;
        tim->queue.items[tim->queue.wr % SFCON_NHIST] = nsmpl;
        ok = 1;
        tim->queue.wr++;
    }
    SFLIB_UnlockCs(&cs);
    return ok;
}

int SFCON_ReadTotSmplQue(SfdPly *hn, int *nsmpl, int *sfreq) {
    SfdTim *tim = &hn->tim;
    int cs;
    int ok;

    SFLIB_LockCs(&cs);
    if (tim->queue.wr - tim->queue.rd <= 0) {
        *nsmpl = -1;
        ok = 0;
    } else {
        ok = 1;
        *sfreq = tim->queue.sfreq;
        *nsmpl = tim->queue.items[tim->queue.rd % SFCON_NHIST];
        tim->queue.rd++;
    }
    SFLIB_UnlockCs(&cs);
    return ok;
}

/* The time within the file being played, and its number in *no, for files joined to one playback. tally.history has the times at
 * which the last SFCON_NHIST files ended: the newest that is not later than now is where the current one starts. (The clock can
 * still be in the file before the one being decoded.) */
int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *no) {
    int cs;
    int rate;
    int ret;
    int start;
    int i;
    int n;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_TIME_PER_FILE));
    }
    rate = hn->tim.vofst.unit;
    tim = &hn->tim;
    *no = 0;
    ret = SFTIM_GetTimeSub(hn, time, unit);
    start = 0;
    if (tim->tally.total == 0) {
        return ret;
    }
    if (*unit == 1) {
        return ret;
    }
    SFLIB_LockCs(&cs);
    n = tim->tally.count;
    for (i = 0; i < SFCON_NHIST; i++) {
        start = UTY_MulDiv(tim->tally.history[n % SFCON_NHIST], *unit, rate);
        if (*time >= start) {
            break;
        }
        n--;
    }
    *no = n;
    *time = *time - start;
    if (*time < 0) {
        *time = 0;
    }
    SFLIB_UnlockCs(&cs);
    return ret;
}
