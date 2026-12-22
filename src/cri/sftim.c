/* SFTIM: the time of an SFD handle, and whether a frame is due by it. The time comes from the clock source chosen with
 * SFD_COND_SYNCMODE: the V-sync (counted by SFD_VbIn), the audio played (sfadx.c sets that one) or the application. A time is
 * always a count and its unit, the counts per second (V-syncs and frames: per 1000 seconds, with counts times 1000).
 * SFTMR, at the end, keeps the sums, minima and maxima of measured run times. */
#include "dw4/support/softfloat.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

#define VSYNC_NTSC 59940     /* V-syncs per 1000 seconds */

typedef void (*SfdTcFn)(int rate, SfdTimeCode *tc, int *time, int *unit);

static long sftim_as_pts = 0;
static int sftim_a_sample = 0;
static int sftim_v_time = 0;
static int sftim_v_sample = 0;

void SFTIM_InitTcode(SfdTimeCode *tc);
void sftim_HnVbIn(SfdPly *hn);
void sftim_CntupHnVbIn(SfdPly *hn);
int sftim_IsTimeIncre(SfdPly *hn);
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);
void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *time, int *unit);
int sftim_IsAudioStagnant(SfdPly *hn);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
int sftim_GetTimeVsync(void *sfd, int *time, int *unit);
int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);
int sftim_UpdateTimeHn(SfdPly *hn);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_AddHnVbIn(SfdPly *hn, int time, int unit);
void sftim_AddExtClock(SfdPly *hn, int time, int unit);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *due, int lead);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *due);
void sftim_IsGrExecTime(SfdPly *hn, int *due, float frame, float now);
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_Tc2Time23D(int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_Tc2Time29D(int rate, SfdTimeCode *tc, int *time, int *unit);
void sftim_Tc2Time59D(int rate, SfdTimeCode *tc, int *time, int *unit);

/* The frame rates of the MPEG frame-rate codes, in frames per 1000 seconds. */
const int SFTIM_prate[9] = {1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000};

/* By frame-rate code: the time of a time code without and with dropped frames. */
static const SfdTcFn sftim_tc2time[9][2] = {
    {0, 0},
    {sftim_Tc2Time23N, sftim_Tc2Time23D},
    {(SfdTcFn)sftim_Tc2TimeN, (SfdTcFn)sftim_Tc2TimeN},
    {(SfdTcFn)sftim_Tc2TimeN, (SfdTcFn)sftim_Tc2TimeN},
    {sftim_Tc2Time29N, sftim_Tc2Time29D},
    {(SfdTcFn)sftim_Tc2TimeN, (SfdTcFn)sftim_Tc2TimeN},
    {(SfdTcFn)sftim_Tc2TimeN, (SfdTcFn)sftim_Tc2TimeN},
    {sftim_Tc2Time59N, sftim_Tc2Time59D},
    {(SfdTcFn)sftim_Tc2TimeN, (SfdTcFn)sftim_Tc2TimeN}
};

/* matching construct: the empty macro keeps the stores in this order (natural: 2 words differ) */
#define EMPTY_MACRO() do { } while (0)
void SFTIM_Init(SfdTimLib *lib, int vrate)
{
    EMPTY_MACRO();
    lib->vcount = 0;
    lib->rsv = 0;
    lib->vrate = vrate;
}

void SFTIM_Finish(SfdTimLib *lib)
{
}

/* The times of a new handle: nothing is known yet. Each clock source gets its function; the audio's and the application's come
 * later. */
void SFTIM_InitHn(void *sfd, SfdTim *tim)
{
    SfdPly *hn = sfd;
    int i;

    SFTIM_SetTimeFn(hn, sftim_GetTimeNone, SFD_SYNCMODE_NONE);
    SFTIM_SetTimeFn(hn, sftim_GetTimeVsync, SFD_SYNCMODE_VSYNC);
    SFTIM_SetTimeFn(hn, 0, SFD_SYNCMODE_AUDIO);
    SFTIM_SetTimeFn(hn, sftim_GetTimeUfrm, SFD_SYNCMODE_USR_FRM);
    SFTIM_SetTimeFn(hn, 0, SFD_SYNCMODE_USR_FN);
    SFTIM_SetTimeFn(hn, sftim_GetTimeExtClock, SFD_SYNCMODE_EXT_CLOCK);
    tim->isSkipFn = 0;
    SFTIM_InitTcode(&tim->tc);
    SFTIM_InitTtu(&tim->cur, 0);
    SFTIM_InitTtu(&tim->head, SFTIM_NEVER);
    SFTIM_InitTtu(&tim->furthest, -1);
    SFTIM_InitTtu(&tim->tot, -1);
    SFTIM_InitTtu(&tim->vstart, -1);
    SFTIM_InitTtu(&tim->vofst, SFTIM_NEVER);
    tim->astart_smpl = 0;
    tim->astart_sfreq = 0;
    tim->baseTime = -1;
    tim->ofsTime = -1;
    tim->concat_frmcnt = 0;
    tim->tally.total = 0;
    tim->tally.count = 0;
    for (i = 0; i < SFCON_NHIST; i++) {
        tim->tally.history[i] = 0;
    }
    tim->queue.sfreq = 1;
    tim->queue.samples = 0;
    tim->queue.wr = 0;
    tim->queue.rd = 0;
    for (i = 0; i < SFCON_NHIST; i++) {
        tim->queue.items[i] = 0;
    }
    tim->out_time = SFTIM_UNSET;
    tim->out_unit = 1;
    tim->dec_time = SFTIM_UNSET;
    tim->dec_unit = 1;
    tim->now = SFTIM_NOT_PLAYING;
    tim->now_unit = 1;
    tim->itime = SFTIM_UNSET;
    tim->itime_gap = SFTIM_NEVER;
    tim->itime_gap_max = 0;
    tim->itime_gap_min = SFTIM_NEVER;
    tim->usr_frm_sync = 0;
    tim->vsync_time = 0;
    tim->speed = SFTIM_SPEED_NORMAL;
    tim->disp_sync_cnt = 0;
    tim->disp_sync_time = 0;
    tim->disp_sync_unit = 1;
    tim->gr_passed = 100; /* many: there is no last decision to keep to */
    tim->gr_passed_time = -1.0f;
    tim->gr_verdict = 0;
    tim->gr_time = -1.0f;
    tim->wait_time = -1;
    tim->chg_base = tim->vsync_time;
    tim->ext_fn = 0;
    tim->ext_last = SFTIM_UNSET;
    tim->ext_time = 0;
    tim->ext_unit = 1;
    tim->ext_wrap = -1;
    tim->ext_obj = 0;
    tim->ptsm.mgr = 0;
    tim->ptsm.rsv[0] = 0;
    tim->ptsm.rsv[1] = 0;
}

void SFTIM_InitTtu(SfdTimeRec *rec, int time)
{
    rec->valid = 0;
    SFTIM_InitTcode(&rec->tc);
    rec->time = time;
    rec->unit = 1;
}

void SFTIM_InitTcode(SfdTimeCode *tc)
{
    tc->rate = 0;
    tc->drop = 0;
    tc->hour = 0;
    tc->minute = 0;
    tc->second = 0;
    tc->frame = 0;
    tc->add = 0;
    tc->repeat = 0;
    tc->field = 0;
}

/* Keeps the distances between the I pictures (now is the time of one), by which sfmpv_IsLate guesses when the next comes. The
 * usual distance follows a longer one at once and a shorter one in steps. */
void SFTIM_UpdateItime(SfdTim *tim, int now)
{
    int last = tim->itime;
    int gap;
    int max;
    int min;
    int usual;
    int step;
    if (last == SFTIM_UNSET) {
        tim->itime = now;
        return;
    }
    gap = now - last;
    if (gap == 0) {
        return;
    }
    max = tim->itime_gap_max;
    min = tim->itime_gap_min;
    usual = tim->itime_gap;
    tim->itime = now;
    tim->itime_gap_max = (gap < max) ? max : gap;
    tim->itime_gap_min = (min < gap) ? min : gap;
    if (usual == SFTIM_NEVER) {
        tim->itime_gap = gap;
    } else if (gap >= usual) {
        tim->itime_gap = gap;
    } else {
        step = (usual - gap) / 8; /* an eighth of the way */
        if (step != 0) {
            tim->itime_gap = usual - step;
        } else {
            tim->itime_gap = gap;
        }
    }
}

/* The time by which the next I picture is expected; SFTIM_NEVER when both guesses have passed. */
int SFTIM_GetNextItime(SfdTim *tim, int now)
{
    int last = tim->itime;
    int usual = last + tim->itime_gap;
    int latest = last + tim->itime_gap_max;
    int next;
    if (now < usual) {
        next = usual;
    } else if (now < latest) {
        next = latest;
    } else {
        next = SFTIM_NEVER;
    }
    return next;
}

void SFTIM_VbIn(void)
{
    SfdTimLib *lib = &SFLIB_libwork.tim;
    int i;
    lib->vcount++;
    for (i = 0; i < SFD_NHN; i++) {
        SfdPly *hn = SFLIB_libwork.hn[i];
        if (hn != 0 && hn->reqStat != SFD_STAT_FREE) {
            sftim_HnVbIn(hn);
        }
    }
}

void sftim_HnVbIn(SfdPly *hn)
{
    sftim_CntupHnVbIn(hn);
    if (SFSET_GetCond(hn, SFD_COND_TIME_BY_VBIN) == 1) {
        sftim_UpdateTime(hn);
    }
}

void sftim_CntupHnVbIn(SfdPly *hn)
{
    SfdTim *tim = &hn->tim;
    if (sftim_IsTimeIncre(hn)) {
        tim->vsync_time += tim->speed;
    }
    if (sftim_IsVbinStIncre(hn, tim)) {
        tim->wait_time += tim->speed;
    }
}

int sftim_IsTimeIncre(SfdPly *hn)
{
    SfdPlyInf *inf = &hn->plyInf;
    if (hn->stat != SFD_STAT_PLAY) {
        return 0;
    }
    if (hn->pause != 0) {
        return 0;
    }
    return inf->bpaActive == 0;
}

/* Whether wait_time counts this V-sync: from the first frame asked for on (-1 before that), while the handle is to play.
 * Unlike the playing time it does not stop in a pause. */
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim)
{
    if (tim->wait_time == -1) {
        return 0;
    }
    return hn->reqStat == SFD_STAT_PLAY;
}

/* The time by the clock (not the audio) since the handle's time last changed. */
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim)
{
    if (SFSET_GetCond(hn, SFD_COND_TIME_BY_VBIN) == 1) {
        tim->chg_base = tim->vsync_time;
    } else {
        tim->chg_base = tim->ext_time;
    }
}

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *time, int *unit)
{
    SfdTimLib *lib = &SFLIB_libwork.tim;
    if (SFSET_GetCond(hn, SFD_COND_TIME_BY_VBIN) == 1) {
        *time = tim->vsync_time - tim->chg_base;
        *unit = lib->vrate;
    } else {
        *time = tim->ext_time - tim->chg_base;
        *unit = tim->ext_unit;
    }
}

int SFTIM_IsStagnant(void *sfd)
{
    SfdPly *hn = sfd;
    if (sftim_IsAudioStagnant(hn) != 0) {
        SFLIB_SetErr(hn, SFD_ERR_AUDIO_STAGNANT);
        return 1;
    }
    return 0;
}

int sftim_IsAudioStagnant(SfdPly *hn)
{
    int time;
    int unit;
    int limit;
    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    limit = SFSET_GetCond(hn, SFD_COND_STAGNANT_SEC);
    if (limit == 0) {
        return limit;
    }
    sftim_GetVtimeTmr(hn, &hn->tim, &time, &unit);
    return limit < time / unit;
}

/* The time of the first audio packet, in samples; -1 while unknown. */
int SFTIM_GetAudioStartSample(SfdTim *tim, int sfreq)
{
    long pts = tim->ofsTime;
    int smpl;
    if (pts < 0) {
        return -1;
    }
    smpl = pts * sfreq / SFD_PTS_FREQ;
    sftim_as_pts = pts;
    sftim_a_sample = smpl;
    return smpl;
}

/* The time of the first picture decoded, in samples. Until there is one, that of the last picture skipped with *decoded 0; -1
 * without either. */
int SFTIM_GetVideoStartSample(SfdTim *tim, int sfreq, int *decoded)
{
    SfdTimeRec *first = &tim->vofst;
    SfdTimeRec *skipped = &tim->vstart;
    int time;
    int unit;
    int smpl;
    int valid = first->valid;
    *decoded = valid;
    if (valid != 0) {
        time = first->time;
        unit = first->unit;
    } else if (skipped->time >= 0) {
        time = skipped->time;
        unit = skipped->unit;
    } else {
        return -1;
    }
    smpl = UTY_MulDiv(time, sfreq, unit);
    sftim_v_time = time;
    sftim_v_sample = smpl;
    return smpl;
}

void SFTIM_SetStartTime(SfdTim *tim, int smpl, int sfreq)
{
    tim->astart_smpl = smpl;
    tim->astart_sfreq = sfreq;
}

int SFD_GetTime(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_TIME));
    }
    return SFTIM_GetTimeSub(hn, time, unit);
}

/* The time in the movie: the clock counts from the first picture or sample played, which after a seek is not the movie's first. */
int SFTIM_GetTimeSub(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    SfdTimeRec *firstPic = &hn->tim.vofst;
    SfdTim *tim = &hn->tim;
    int ret = sfdtim_GetTimeAfterSeek(hn, time, unit);
    int now_unit = *unit;
    if (now_unit == 1) return ret; /* no time, but SFTIM_NOT_PLAYING or the like */
    if (now_unit == tim->astart_sfreq) {
        *time += tim->astart_smpl;
    } else if (firstPic->valid != 0) {
        *time += UTY_MulDiv(firstPic->time, now_unit, firstPic->unit);
    }
    return ret;
}

int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit)
{
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_TIME_AFTER_SEEK));
    }
    return sfdtim_GetTimeAfterSeek(hn, time, unit);
}

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit)
{
    return SFTIM_GetTime(hn, time, unit);
}

/* The time the last server step or V-sync took from the clock source (sftim_UpdateTime). */
int SFTIM_GetTime(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    *time = tim->now;
    *unit = tim->now_unit;
    return 0;
}

int SFD_GetNowTime(SfdPly *hn, int *time, int *unit)
{
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_NOW_TIME));
    }
    return SFTIM_GetNowTime(hn, time, unit);
}

/* Asks the clock source. */
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit)
{
    int cs;
    SfdTimeFn *table;
    SfdTimeFn fn;
    int ret;
    SFLIB_LockCs(&cs);
    table = hn->tim.timefn;
    table += SFSET_GetCond(hn, SFD_COND_SYNCMODE);
    fn = *table;
    if (fn == 0) {
        fn = sftim_GetTimeNone;
    }
    ret = fn(hn, time, unit);
    SFLIB_UnlockCs(&cs);
    return ret;
}

/* The clock source of SFD_SYNCMODE_NONE: there is no time, and every frame is due. While the handle does not play,
 * SFTIM_ChkRegularTime has given the answer. */
int sftim_GetTimeNone(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;

    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    *time = SFTIM_NO_CLOCK;
    *unit = 1;
    return 0;
}

/* The clock source of SFD_SYNCMODE_VSYNC: the V-syncs counted since the start. Before that and after a stop the time is
 * SFTIM_NOT_PLAYING. */
int sftim_GetTimeVsync(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    int playing = SFTIM_ChkRegularTime(hn, time, unit);
    SfdTim *tim = &hn->tim;
    if (playing == 0) {
        return playing;
    }
    *time = tim->vsync_time;
    *unit = SFLIB_libwork.tim.vrate;
    return 0;
}

/* The clock source of SFD_SYNCMODE_USR_FRM, the frames the application shows. It is not finished in this version: while the
 * handle plays, *time and *unit are not set. */
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit)
{
    SFTIM_ChkRegularTime(sfd, time, unit);
    return 0;
}

/* The clock source of SFD_SYNCMODE_EXT_CLOCK, the application's. Its count is added up only while the time goes on, so that a
 * pause leaves it out; one that starts at 0 again is allowed for. While the handle does not play, SFTIM_ChkRegularTime has given
 * the answer. */
int sftim_GetTimeExtClock(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    SfdTim *tim;
    int ret;
    int now;
    int rate;
    int passed;
    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    tim = &hn->tim;
    if (tim->ext_fn == 0) {
        *time = SFTIM_NO_CLOCK;
        *unit = 1;
        return 0;
    }
    ret = tim->ext_fn(tim->ext_obj, &now, &rate);
    if (sftim_IsTimeIncre(hn) != 0 && tim->ext_last != SFTIM_UNSET) {
        passed = now - tim->ext_last;
        if (passed < 0) {
            passed += tim->ext_wrap + 1;
        }
        tim->ext_time += passed;
    }
    tim->ext_last = now;
    tim->ext_unit = rate;
    *time = tim->ext_time;
    *unit = tim->ext_unit;
    return ret;
}

/* Whether the handle plays or has played; else the time is SFTIM_NOT_PLAYING. */
int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    int stat = hn->stat;
    if ((stat != SFD_STAT_PLAY) && (stat != -SFD_STAT_PLAY) && (stat != SFD_STAT_FIN) && (stat != -SFD_STAT_FIN)) {
        *time = SFTIM_NOT_PLAYING;
        *unit = 1;
        return 0;
    }
    return 1;
}

/* With SFD_SYNCMODE_USR_FRM the application calls this for each frame it shows. A bug of the original: the count is kept but
 * nothing reads it, so that clock never runs. `pending` makes the next server step run. */
int SFD_OutUsrFrmSync(SfdPly *hn)
{
    SfdTim *tim;
    int err = SFLIB_CheckHn(hn);
    if (err != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_OUT_USR_FRM_SYNC));
    }
    tim = &hn->tim;
    tim->usr_frm_sync++;
    hn->pending = 1;
    return err;
}

int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn)
{
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_USR_IS_SKIP_FN));
    }
    hn->tim.isSkipFn = fn;
    return 0;
}

int SFD_CmpTime(int num0, int den0, int num1, int den1)
{
    return UTY_CmpTime(num0, den0, num1, den1);
}

int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn)
{
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_USR_TIME_FN));
    }
    SFTIM_SetTimeFn(hn, fn, SFD_SYNCMODE_USR_FN);
    if (fn != 0) {
        SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_USR_FN);
    }
    return 0;
}

/* Has the handle run by a clock of the application's: get gives its count and the counts per second, wrap is the count after
 * which it starts at 0 again. Without get the V-sync is the clock again. */
int SFD_SetExtClockFn(void *sfd, SfdExtClockFn get, int wrap, int ctx)
{
    SfdPly *hn = sfd;
    SfdTim *tim;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_EXT_CLOCK_FN));
    }
    tim = &hn->tim;
    if (get != 0) {
        tim->ext_fn = get;
        tim->ext_wrap = wrap;
        tim->ext_obj = ctx;
        SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_EXT_CLOCK);
        SFSET_SetCond(hn, SFD_COND_TIME_BY_VBIN, 0);
    } else {
        SFSET_SetCond(hn, SFD_COND_TIME_BY_VBIN, 1);
        SFSET_SetCond(hn, SFD_COND_SYNCMODE, SFD_SYNCMODE_VSYNC);
        tim->ext_obj = ctx;
        tim->ext_wrap = wrap;
        tim->ext_fn = 0;
    }
    return 0;
}

/* For hn 0, all handles. */
int SFD_UpdateTime(void *sfd)
{
    SfdPly *hn = sfd;
    int result;
    int status;
    int i;
    if (hn == 0) {
        SfdPly **handles = SFLIB_libwork.hn;
        result = 0;
        for (i = 0; i < SFD_NHN; i++) {
            if (handles[i] != 0) {
                status = sftim_UpdateTimeHn(handles[i]);
                if (status != 0) {
                    result = status;
                }
            }
        }
        return result;
    }
    return sftim_UpdateTimeHn(hn);
}

int sftim_UpdateTimeHn(SfdPly *hn)
{
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_UPDATE_TIME));
    }
    if (SFSET_GetCond(hn, SFD_COND_TIME_BY_VBIN) == 1) {
        return 0;
    }
    sftim_UpdateTime(hn);
    return 0;
}

void sftim_UpdateTime(SfdPly *hn)
{
    SfdTim *tim = &hn->tim;
    int time;
    int unit;
    SFTIM_GetNowTime(hn, &time, &unit);
    if (tim->now != time || tim->now_unit != unit) {
        sftim_ResetVtimeTmr(hn, tim);
        tim->now = time;
        tim->now_unit = unit;
    }
    hn->pending = 1;
}

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index)
{
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;

    tim->timefn[index] = fn;
}

/* A time code as a time in frames times 1000 (a field is 500), over the frame rate times 1000. */
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit)
{
    int prate = tc->rate;
    int rate = SFTIM_prate[prate];
    SfdTcFn fn = sftim_tc2time[prate][tc->drop];
    if (fn == 0) {
        SFLIB_SetErr(0, SFD_ERR_FRAME_RATE);
        *time = 0;
        *unit = 1;
        return;
    }
    fn(rate, tc, time, unit);
}

/* The time of a time code without dropped frames; rate is the frames per 1000 seconds, and so is the unit of the time, which
 * counts in 1/1000 of a frame. A field is half a frame. matching construct: the products in locals and `rate` unsigned (natural:
 * 29 words differ) */
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *time, int *unit)
{
    int hours = tc->hour * rate;
    int minutes = tc->minute * rate;
    int frames = tc->frame + tc->add;
    *time = tc->second * rate + tc->field * 500 + (hours * 3600 + minutes * 60 + frames * 1000);
    *unit = rate;
}

/* The time codes without dropped frames at 23.976, 29.97 and 59.94 frames a second. They count 24, 30 and 60 frames to a
 * second, so the time is worked out with these; its unit is the true rate. */
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    sftim_Tc2TimeN(24000, tc, time, unit);
    *unit = rate;
}

void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    sftim_Tc2TimeN(30000, tc, time, unit);
    *unit = rate;
}

void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    sftim_Tc2TimeN(60000, tc, time, unit);
    *unit = rate;
}

/* The time of a time code with dropped frames, in frames times 1000. A minute has 2 frame numbers less than rate * 60 (1438),
 * but every tenth has them all: that makes 86292 in an hour. A field is half a frame. A bug of the original: at 59.94 frames
 * too only two are dropped in a minute; sfmpv_Pts2Tc drops four. */
void sftim_Tc2Time23D(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    int minute, seconds, minutes, frames;
    minute = tc->minute;
    minutes = tc->hour * 86292 + minute * 1438;
    frames = tc->frame + tc->add;
    seconds = (tc->second * 12 + minute / 10) * 2; /* with the two frames every tenth minute keeps */
    *time = (seconds + minutes + frames) * 1000 + tc->field * 500;
    *unit = rate;
}

/* The same at 29.97 frames a second: 1798 frame numbers in a minute, 107892 in an hour. */
void sftim_Tc2Time29D(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    int minute, seconds, minutes, frames;
    minute = tc->minute;
    minutes = tc->hour * 107892 + minute * 1798;
    frames = tc->frame + tc->add;
    seconds = (tc->second * 15 + minute / 10) * 2; /* with the two frames every tenth minute keeps */
    *time = (seconds + minutes + frames) * 1000 + tc->field * 500;
    *unit = rate;
}

/* The time of a 59.94 time code with dropped frames, in frames times 1000; a field is half a frame. A minute counts as 3598
 * frames (60 * 60 less 2 dropped numbers), every tenth has them all, and that makes 215892 in an hour. A bug of the original:
 * at this rate four numbers are dropped in a minute, and sfmpv_Pts2Tc does drop four. */
void sftim_Tc2Time59D(int rate, SfdTimeCode *tc, int *time, int *unit)
{
    int frames = tc->frame + tc->add;
    int minute = tc->minute;
    int second = tc->second;
    int hour = tc->hour;
    int field = tc->field;
    int seconds = (second * 30 + minute / 10) * 2; /* with the two frames every tenth minute keeps */
    int minutes = hour * 215892 + minute * 3598;
    *time = (seconds + minutes + frames) * 1000 + field * 500;
    *unit = rate;
}

/* A step while paused moves the clocks on by one video frame. */
void SFTIM_Pause(void *sfd, unsigned int mode)
{
    SfdPly *hn = sfd;
    int time;
    int unit;
    switch (mode) {
    case SFD_PAUSE_OFF:
    case SFD_PAUSE_ON:
        break;
    case SFD_PAUSE_STEP:
        SFTIM_GetTimeOneFrmVideo(hn, &time, &unit);
        sftim_AddHnVbIn(hn, time, unit);
        sftim_AddExtClock(hn, time, unit);
        break;
    }
}

void sftim_AddHnVbIn(SfdPly *hn, int time, int unit)
{
    SfdTim *tim = &hn->tim;
    int cs;
    int delta;
    delta = UTY_MulDiv(SFLIB_libwork.tim.vrate, time, unit);
    SFLIB_LockCs(&cs);
    tim->vsync_time += delta;
    tim->wait_time += delta;
    SFLIB_UnlockCs(&cs);
}

void sftim_AddExtClock(SfdPly *hn, int time, int unit)
{
    SfdTim *tim = &hn->tim;
    int cs;
    int delta;
    delta = UTY_MulDiv(tim->ext_unit, time, unit);
    SFLIB_LockCs(&cs);
    tim->ext_time += delta;
    SFLIB_UnlockCs(&cs);
}

/* How long a frame of the movie is shown. */
void SFTIM_GetTimeOneFrmVideo(void *sfd, int *time, int *unit)
{
    SfdPly *hn = sfd;
    int prate = hn->mvInf.frameRate;
    int rate;
    if (prate == 0) {
        *time = 0;
        *unit = 29970; /* the rate is not known: no time, in the unit of 29.97 */
        return;
    }
    rate = SFTIM_prate[prate];
    *time = 1000; /* a rate is per 1000 seconds */
    *unit = rate;
}

int SFD_GetFps(void *sfd, int *rate)
{
    SfdPly *hn = sfd;
    int prate;
    *rate = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_FPS));
    }
    prate = hn->mvInf.frameRate;
    if (prate != 0) {
        *rate = SFTIM_prate[prate];
    }
    return 0;
}

int SFD_GetPlayFps(SfdPly *hn, int *out)
{
    SfdTim *tim;
    int prate;
    *out = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_PLAY_FPS));
    }
    prate = hn->mvInf.frameRate;
    tim = &hn->tim;
    if (prate == 0) {
        return 0;
    }
    *out = UTY_MulDiv(SFTIM_prate[prate], tim->speed, SFTIM_SPEED_NORMAL);
    return 0;
}

int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm)
{
    SfdPly *hn = sfd;
    if (frm == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(hn, frm->time, frm->unit);
}

/* Whether a frame of this time may be handed out now. When the application itself decides about drawing (SFD_COND_USR_DRAW_TIME)
 * every frame may; else those due within the lead. */
int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit)
{
    SfdPly *hn = sfd;
    int *cond = hn->cond;
    int due;
    if (cond[SFD_COND_USR_DRAW_TIME] != 0) {
        return 1;
    }
    SFTIM_IsExecTime(hn, time, unit, &due, cond[SFD_COND_GETFRM_LEAD]);
    return due;
}

/* The application says that it shows a frame now, and the frame's time. The first of these calls lets the playback start when
 * the application decides about drawing. */
int SFD_OutDispSync(SfdPly *hn, int time, int unit)
{
    SfdTim *tim;
    int err = SFLIB_CheckHn(hn);
    if (err != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_OUT_DISP_SYNC));
    }
    tim = &hn->tim;
    tim->disp_sync_unit = unit;
    tim->disp_sync_time = time;
    tim->disp_sync_cnt++;
    hn->pending = 1;
    return err;
}

/* Whether a frame the application holds is to be drawn now. Always, unless it has taken that decision on itself
 * (SFD_COND_USR_DRAW_TIME); then during playback from SFD_COND_DRAW_LEAD before the frame's time. */
int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *due)
{
    int ret;
    int *cond;
    *due = 0;
    ret = SFLIB_CheckHn(hn);
    cond = hn->cond;
    if (ret != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_IS_DRAW_TIME));
    }
    if (cond[SFD_COND_USR_DRAW_TIME] == 0) {
        *due = 1;
        return 0;
    }
    if (hn->reqStat != SFD_STAT_PLAY) {
        *due = 0;
        return 0;
    }
    SFTIM_IsExecTime(hn, time, unit, due, cond[SFD_COND_DRAW_LEAD]);
    return 0;
}

/* Whether a frame of the given time is due, lead (V-syncs times 1000) before that time. */
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *due, int lead)
{
    SfdTimLib *lib = &SFLIB_libwork.tim;
    int time_now, unit_now;
    float frame;
    float now;
    SFTIM_GetTime(hn, &time_now, &unit_now);
    if (unit_now == 1) {
        if (time_now == SFTIM_NO_CLOCK) {
            *due = 1;
            return;
        }
        sftim_IsTakeOffExecTime(hn, time, unit, due);
        return;
    }
    time_now += unit_now * lead / lib->vrate;
    /* both in 1/10000 s */
    frame = (float)time * 10000.0f / (float)unit;
    now = (float)time_now * 10000.0f / (float)unit_now;
    if (hn->cond[SFD_COND_SYNCMODE] != SFD_SYNCMODE_VSYNC) {
        sftim_IsGrExecTime(hn, due, frame, now);
        return;
    }
    if (frame <= now)
        *due = 1;
    else
        *due = 0;
}

/* Whether a frame is due while the clock does not run yet. The first frame asked for is, and starts a count of V-syncs
 * (wait_time); the next ones are due by that count. */
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *due)
{
    SfdTim *tim = &hn->tim;
    SfdTimLib *lib = &SFLIB_libwork.tim;
    if (tim->wait_time < 0) {
        tim->wait_time = 0;
        *due = 1;
    } else if (UTY_CmpTime(time, unit, tim->wait_time, lib->vrate) != 0) {
        *due = 1;
    } else {
        *due = 0;
    }
}

/* With a clock other than the V-sync the two run apart a little. A frame within SFD_COND_SYNC_MARGIN of the clock, both in
 * 1/10000 s, gets the answer of the last such close frame, so that a decision does not swing from one V-sync to the next. */
void sftim_IsGrExecTime(SfdPly *hn, int *due, float frame, float now)
{
    float margin = (float)hn->cond[SFD_COND_SYNC_MARGIN];
    SfdTim *tim = &hn->tim;
    int limit;
    if (now + margin < frame) {
        *due = 0;
        return;
    }
    if (frame <= now - margin) {
        *due = 1;
        if (tim->gr_time == frame || tim->gr_passed_time == frame)
            return;
        tim->gr_passed_time = frame;
        tim->gr_passed++;
        return;
    }
    limit = 0;
    if (SFLIB_libwork.tim.vrate == VSYNC_NTSC && hn->mvInf.frameRate < 3) /* 23.976 or 24 frames */
        limit = tim->speed == SFTIM_SPEED_NORMAL;
    if (limit >= tim->gr_passed)
        *due = tim->gr_verdict;
    else if (now < frame)
        *due = 0;
    else
        *due = 1;
    tim->gr_passed = 0;
    tim->gr_time = frame;
    tim->gr_verdict = *due;
}

/* Whether the last frame handed out has been shown long enough: two V-syncs past its time. */
int SFTIM_IsVideoTerm(void *sfd)
{
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    int time = tim->out_time;
    int unit = tim->out_unit;
    int now;
    int now_unit;
    if (hn->plyInf.numTotalDec == 0) {
        return 1;
    }
    if (time == SFTIM_UNSET) {
        return 0;
    }
    SFTIM_GetTime(hn, &now, &now_unit);
    return UTY_CmpTime(time + unit * (2 * 1000) / VSYNC_NTSC, unit, now, now_unit) != 0;
}

void SFTIM_SetSpeed(void *sfd, int speed)
{
    SfdPly *hn = sfd;
    hn->tim.speed = speed;
}

int SFTIM_GetSpeed(void *sfd)
{
    SfdPly *hn = sfd;
    return hn->tim.speed;
}

void SFTMR_InitTsum(SfdTsum *tsum)
{
    SfdTsum *stat = tsum;
    stat->sum = 0;
    stat->min = 0x7FFFFFFFFFFFFFFFL;
    stat->max = 0;
    stat->count = 0;
}

void SFTMR_AddTsum(SfdTsum *tsum, long time)
{
    SfdTsum *stat = tsum;
    stat->sum += time;
    stat->min = (time < stat->min) ? time : stat->min;
    stat->max = (stat->max < time) ? time : stat->max;
    stat->count++;
}
