/* SFSEE: seeking. A seek rec keeps what the first playback of a movie found out about it (headers, byte rate, size and
 * length), so that a time can be turned into a file position and a second playback can start there. The application reads the
 * file from that position itself; the handle decodes on from the headers kept in the rec. */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfh.h"

void sfsee_InitSeekInf(SfdRec *rec);
void sfsee_InitHeadInf(SfdRec *rec);
void sfsee_IsHeadAnalyEnd(SfdRec *rec, int *ended);
void sfsee_ExecHeadAnaly(SfdPly *hn);
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status);
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status);
int sfsee_IsMpsStream(SfdPly *hn);
void sfsee_IsSeekAble(SfdRec *rec, int *ready);
void sfsee_CnvTimeToPos(SfdRec *rec, int time, int unit, int *pos);
void sfsee_SearchTimeToPos(int posTbl, int time, int unit, int *pos);
void sfsee_CnvPosToTime(SfdRec *rec, int pos, int *time, int *unit);
void sfsee_SearchPosToTime(int posTbl, int pos, int *time, int *unit);
void sfsee_ExecFinAnaly(SfdPly *hn);
int sfsee_GetInSjReadTot(SfdPly *hn);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* A new handle: no seek record, no seek asked for. */
void SFSEE_InitHn(SfdRecSlot *slot)
{
    SfdRecSub *sub = &slot->sub;
    sub->rsv = 0;
    sub->time = SFSEE_NO_SEEK;
    sub->unit = 1;
    slot->rec = 0;
}

void SFD_InitSeek(SfdRec *recs, int count) {
    int i;
    for (i = 0; i < count; i++) {
        sfsee_InitSeekInf(&recs[i]);
    }
}

void sfsee_InitSeekInf(SfdRec *rec) {
    UTY_MemsetDword(rec, 0, sizeof(SfdRec) / 4);
    sfsee_InitHeadInf(rec);
    rec->rate = 0;
    rec->playedSize = 0;
    rec->playedTime = SFSEE_UNKNOWN;
    rec->playedUnit = 1;
    rec->video_on = -1;
    rec->audio_on = -1;
    rec->posTbl = 0;
    rec->fsize = 0;
    rec->tottime = SFSEE_UNKNOWN;
    rec->tunit = 1;
    rec->byterate = 0;
    rec->seekpos = -1;
}

/* Empties what the seek record has from the movie's headers; the first picture's time is `never` until it is known. */
void sfsee_InitHeadInf(SfdRec *rec) {
    SfdRecSys *sys = &rec->sys;
    SfdRecAudio *audio = &rec->audio;
    SfdRecVideo *video = &rec->video;
    rec->headEnd = 0;
    rec->byteRate = 0;
    rec->unit = 0;
    SFHDS_InitFhd(&rec->hdrInf);
    sys->valid = 0;
    sys->byteRate = 0;
    sys->unit = 0;
    sys->nvid = 0;
    sys->naud = 0;
    sys->scrBase = 0;
    sys->ptsMin = 0;
    sys->stmidVid = 0;
    sys->stmidAud = 0;
    video->valid = 0;
    video->byteRate = 0;
    video->unit = 0;
    SFTIM_InitTtu(&rec->video.stamp, SFTIM_NEVER);
    audio->valid = 0;
    audio->byteRate = 0;
    audio->nch = 0;
    audio->sfreq = 0;
    audio->nsmpl = 0;
    audio->unit = 1;
}

/* Gives the handle a seek record: what this playback finds out about the movie is kept in it, and a seek starts from it. Without
 * one the handle cannot seek. */
int SFD_EntrySeek(void *sfd, SfdRec *rec) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_ENTRY_SEEK));
    }
    hn->see.rec = rec;
    return 0;
}

int SFD_SetSeekPosTbl(SfdPly *hn, int posTbl) {
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_SEEK_POS_TBL));
    }
    hn->see.rec->posTbl = posTbl;
    return 0;
}

void SFD_StartHeadAnaly(SfdPly *hn) {
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_START_HEAD_ANALY));
        return;
    }
    SFSET_SetCond(hn, SFD_COND_HEAD_ANALY, 1);
    SFPL2_Standby(hn);
}

/* Whether the first playback has found out about the movie's headers, so that the seek record has them. */
int SFD_IsHeadAnalyEnd(SfdPly *hn, int *ended)
{
    *ended = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_IS_HEAD_ANALY_END));
    }
    sfsee_IsHeadAnalyEnd(hn->see.rec, ended);
    return 0;
}

void sfsee_IsHeadAnalyEnd(SfdRec *rec, int *ended)
{
    int headEnd = rec->headEnd;
    *ended = (headEnd ^ 1) == 0 ? headEnd : 0;
}

void SFSEE_FixAvPlay(void *sfd, int video_on, int audio_on)
{
    SfdPly *hn = sfd;
    SfdRec *rec = hn->see.rec;
    if (rec != 0) {
        if (rec->video_on < 0) {
            rec->video_on = video_on;
        }
        if (rec->audio_on < 0) {
            rec->audio_on = audio_on;
        }
    }
}

/* The server step for a handle with a seek record: takes what the playback has found out by now, about the headers and, at the
 * end, the length. */
void SFSEE_ExecServer(void *sfd)
{
    SfdPly *hn = sfd;
    if (hn->see.rec == 0) {
        return;
    }
    sfsee_ExecHeadAnaly(hn);
    sfsee_ExecFinAnaly(hn);
}

/* Takes the movie's byte rate from the headers once the audio and the video handler have analysed theirs. */
void sfsee_ExecHeadAnaly(SfdPly *hn)
{
    SfdRec *rec = hn->see.rec;
    SfdHdrInf *hdr = &rec->hdrInf;
    SfdRecSys *sys = &rec->sys;
    SfdRecVideo *video = &rec->video;
    SfdRecAudio *audio = &rec->audio;
    int hasAudio;
    int hasVideo;
    int byteRate;
    int unit;

    if (rec->headEnd != 0) {
        return;
    }
    if (sfsee_IsAudioAnalyzing(hn, audio, &hasAudio) != 0) {
        return;
    }
    if (sfsee_IsVideoAnalyzing(hn, video, &hasVideo) != 0) {
        return;
    }
    if (sfsee_IsMpsStream(hn) != 0) {
        sys->valid = 1;
        if (hdr->valid == 0) {
            byteRate = sys->byteRate;
        } else if (hdr->byteRate > 0) {
            int hdrByteRate = hdr->byteRate;
            int fsize = rec->fsize;
            int msec = hdr->mux.maxPlyLenVid;
            if (fsize > 0 && msec > 0) {
                byteRate = UTY_MulDiv(fsize, 1000, msec);
            } else {
                byteRate = hdrByteRate;
            }
        } else if (SFHDS_GetMuxVerNum(hn) < SFH_VERSION(1, 8)) {
            byteRate = (sys->byteRate << 11) / 2018; /* 2048 / 2018: older movies give too low a rate */
        } else {
            byteRate = sys->byteRate;
        }
        unit = sys->unit;
    } else if (hasVideo != 0) {
        byteRate = video->byteRate;
        unit = video->unit;
    } else if (hasAudio != 0) {
        byteRate = audio->byteRate;
        unit = audio->unit;
    } else {
        return;
    }
    rec->byteRate = byteRate;
    rec->unit = unit;
    rec->headEnd = 1;
    sfsee_UpdateEByteRate(hn);
}

/* Whether the movie's audio parameters are still to come. *hasAudio: it has audio and that is played. */
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *audio, int *hasAudio)
{
    int audioOn;
    if (SFTRN_IsSetup(hn, SFD_TR_AUDIO) != 0) {
        audioOn = SFSET_GetCond(hn, SFD_COND_AUDIO);
        if (audioOn == 1) {
            *hasAudio = audioOn;
            return audio->valid == 0;
        }
    }
    *hasAudio = 0;
    return 0;
}

int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *video, int *status)
{
    int result;
    if (SFTRN_IsSetup(hn, SFD_TR_VIDEO) != 0) {
        result = SFSET_GetCond(hn, SFD_COND_VIDEO);
        if (result == 1) {
            *status = result;
            return video->valid == 0;
        }
    }
    *status = 0;
    return 0;
}

int sfsee_IsMpsStream(SfdPly *hn)
{
    return SFTRN_IsSetup(hn, SFD_TR_SYSTEM) != 0;
}

/* Whether the seek record knows enough for a seek: the headers, and a table of positions or the byte rate. */
int SFD_IsSeekAble(SfdPly *hn, int *ready)
{
    *ready = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_IS_SEEK_ABLE));
    }
    sfsee_IsSeekAble(hn->see.rec, ready);
    return 0;
}

void sfsee_IsSeekAble(SfdRec *rec, int *ready)
{
    int ended;
    *ready = 0;
    if (rec == 0) {
        return;
    }
    sfsee_IsHeadAnalyEnd(rec, &ended);
    if (ended != 0) {
        if (rec->posTbl != 0 || rec->rate > 0) {
            *ready = 1;
        }
    }
}

/* The position in the file where a playback from the given time has to start; 0 when the seek record does not know enough yet. */
int SFD_CnvTimeToPos(SfdPly *hn, int time, int unit, int *pos)
{
    SfdRecSlot *seek;
    int ready;
    *pos = 0;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_CNV_TIME_TO_POS));
    }
    seek = &hn->see;
    sfsee_IsSeekAble(seek->rec, &ready);
    if (ready == 0) {
        return 0;
    }
    sfsee_CnvTimeToPos(seek->rec, time, unit, pos);
    return 0;
}

void sfsee_CnvTimeToPos(SfdRec *rec, int time, int unit, int *pos)
{
    int posTbl = rec->posTbl;
    if (posTbl != 0) {
        sfsee_SearchTimeToPos(posTbl, time, unit, pos);
        return;
    }
    *pos = UTY_MulDiv(rec->rate, time, unit);
}

/* This version cannot read a table of positions: with one (SFD_SetSeekPosTbl, which nothing calls) every time is at the
 * start of the file. In sfsee_SearchPosToTime it is the same the other way. */
void sfsee_SearchTimeToPos(int posTbl, int time, int unit, int *pos)
{
    *pos = 0;
}

/* The other way: the time that belongs to position `pos` in the file; 0 when the seek record does not know enough yet. */
int SFD_CnvPosToTime(SfdPly *hn, int pos, int *time, int *unit)
{
    SfdRecSlot *seek;
    int ready;
    *time = 0;
    *unit = 1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_CNV_POS_TO_TIME));
    }
    seek = &hn->see;
    sfsee_IsSeekAble(seek->rec, &ready);
    if (ready == 0) {
        return 0;
    }
    sfsee_CnvPosToTime(seek->rec, pos, time, unit);
    return 0;
}

void sfsee_CnvPosToTime(SfdRec *rec, int pos, int *time, int *unit)
{
    int posTbl = rec->posTbl;
    int rate;
    if (posTbl != 0) {
        sfsee_SearchPosToTime(posTbl, pos, time, unit);
        return;
    }
    rate = rec->rate;
    if (rate <= 0) {
        *time = 0;
    } else {
        *time = UTY_MulDiv(pos, 1000, rate);
    }
    *unit = 1000;
}

void sfsee_SearchPosToTime(int posTbl, int pos, int *time, int *unit)
{
    *time = 0;
    *unit = 1000;
}

void SFD_Seek(SfdPly *hn, SfdRecSub *seek)
{
    SfdRec *rec;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SEEK));
        return;
    }
    rec = hn->see.rec;
    if (rec == 0) {
        return;
    }
    if (SFPLY_Stop(hn) != 0) {
        return;
    }
    SFSET_SetCond(hn, SFD_COND_HEAD_ANALY, 0);
    if (rec->video_on == 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
    if (rec->audio_on == 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    hn->see.sub = *seek;
    SFTRN_CallTrSetup(hn, SFD_TRF_SEEK);
}

/* Tells the seek record, when there is one, the size of the file: its byte rate is worked out anew with it. */
int SFD_SetFileSize(void *sfd, int fsize)
{
    SfdPly *hn = sfd;
    SfdRec *rec;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_FILE_SIZE));
    }
    rec = hn->see.rec;
    if (rec == 0) {
        return 0;
    }
    rec->fsize = fsize;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

/* The application tells the movie's length, so that the seek record has its byte rate without playing it to the end. */
int SFD_SetTotTime(void *sfd, int time, int unit)
{
    SfdPly *hn = sfd;
    SfdRec *rec;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_TOT_TIME));
    }
    rec = hn->see.rec;
    if (rec == 0) {
        return 0;
    }
    rec->tottime = time;
    rec->tunit = unit;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

int SFD_SetByteRate(void *sfd, int byterate)
{
    SfdPly *hn = sfd;
    SfdRec *rec;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_BYTE_RATE));
    }
    rec = hn->see.rec;
    if (rec == 0) {
        return 0;
    }
    rec->byterate = byterate;
    sfsee_UpdateEByteRate(hn);
    return 0;
}

/* The application tells from which position of the file the data comes that it will supply. */
void SFD_SetSeekPos(void *sfd, int pos)
{
    SfdPly *hn = sfd;
    SfdRec *rec;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_SEEK_POS));
        return;
    }
    rec = hn->see.rec;
    if (rec != 0) {
        rec->seekpos = pos;
    }
}

/* At the end of the movie: its size and length as played. */
void sfsee_ExecFinAnaly(SfdPly *hn)
{
    SfdTimeRec *tot = &hn->tim.tot;
    SfdRecSub *seek = &hn->see.sub;
    SfdRec *rec = hn->see.rec;
    int changed, start, readTot;
    if (SFCON_IsEndcodeSkip(hn) == 0) {
        changed = 0;
        if (rec->playedSize <= 0) {
            start = 0;
            if (seek->time != SFSEE_NO_SEEK) start = rec->seekpos;
            if (start >= 0) {
                readTot = sfsee_GetInSjReadTot(hn);
                if (readTot != -1) {
                    changed = 1;
                    rec->playedSize = start + readTot;
                }
            }
        }
        if (rec->playedTime <= 0 && tot->time > 0) {
            rec->playedTime = tot->time;
            changed = 1;
            rec->playedUnit = tot->unit;
        }
        if (changed) sfsee_UpdateEByteRate(hn);
    }
}

/* The bytes of the file read up to the end code; -1 before it was seen. The module that reads the input ring keeps the count,
 * and is found by the links: the first module (the input) writes a buffer, and that knows its reader. */
int sfsee_GetInSjReadTot(SfdPly *hn)
{
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *ent = hn->buf;
    int readTot;

    ent += trn->bufOut[0];
    trn += ent->outTr;
    readTot = trn->readTot;
    if (readTot < 0) {
        readTot = -1;
    }
    return readTot;
}

/* The movie's byte rate: the application's, or its file size over its total time, or what the headers say; else the size and
 * time given are completed with those found by playing.
 * matching construct: without the jumps the rate is tested once more (2 words). */
int sfsee_UpdateEByteRate(SfdPly *hn)
{
    SfdRec *rec = hn->see.rec;
    int rate = rec->byterate;
    int size, unit, time;
    if (rate <= 0) {
        size = rec->fsize;
        time = rec->tottime;
        unit = rec->tunit;
        if (size <= 0 || time <= 0) {
            rate = rec->byteRate;
            if (rate > 0) {
                goto store;
            }
            if (size <= 0) {
                size = rec->playedSize;
            }
            if (time <= 0) {
                time = rec->playedTime;
                unit = rec->playedUnit;
            }
            if (size <= 0 || time <= 0) {
                goto store;
            }
        }
        rate = UTY_MulDiv(size, unit, time);
    }
store:
    rec->rate = rate;
    return rate;
}
