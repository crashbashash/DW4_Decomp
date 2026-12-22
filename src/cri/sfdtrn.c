/* SFTRN: the stream modules of an SFD handle. A module is a table of entries (SFD_TRF_*). When a handle is created, the modules it
 * was configured with are connected through its buffers; from then on the library calls them all in a row (SFTRN_CallTrSetup)
 * or one (SFTRN_CallTrtTrif). */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sftrn_CallTrEntry(const SfdTrnModules *modules, int entry);
void sftrn_InitTrData(SfdTrnSlot *slot, const SfdTrnFn *fns);
int sftrn_BuildAll(SfdPly *hn, const SfdTrnConfig *config);
void sftrn_BuildSystem(SfdPly *hn, const SfdTrnConfig *config);
void sftrn_BuildVideo(SfdPly *hn, const SfdTrnConfig *config);
void sftrn_BuildAudio(SfdPly *hn, const SfdTrnConfig *config);
void sftrn_BuildUsr(SfdPly *hn, const SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBuf(SfdPly *hn, int from, int out, int to);
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to);

int SFTRN_Init(SfdTrnModules *dst, const SfdTrnModules *src)
{
    *dst = *src;
    return sftrn_CallTrEntry(src, SFD_TRF_INIT);
}

int SFTRN_Finish(SfdTrnModules *modules)
{
    return sftrn_CallTrEntry(modules, SFD_TRF_FINISH);
}

/* Calls function `entry` of each stream module the library has, without a handle: to start and to finish it. */
int sftrn_CallTrEntry(const SfdTrnModules *modules, int entry)
{
    const SfdTrnFn *const *module = modules->fns;
    int i;
    int err = 0;
    for (i = 0; i < SFTRN_NMODULE; i++) {
        const SfdTrnFn *fns = *module++;
        if (fns == 0) break;
        err = fns[entry](0, 0, 0, 0);
        if (err != 0) break;
    }
    return err;
}

/* The stream modules of a new handle: each gets its functions by the configuration, then they are connected. `arg` is not
 * used. */
void SFTRN_InitHn(void *sfd, SfdTrnSlot *slots, SfdCrePrm *prm, int arg)
{
    SfdPly *hn = sfd;
    const SfdTrnConfig *config = prm->trnConfig;
    int i;
    for (i = 0; i < SFD_TR_NUM; i++) {
        slots[i].hn.obj = 0;
        sftrn_InitTrData(&slots[i], config->fns[i]);
    }
    if (sftrn_BuildAll(hn, config) != 0) {
        SFLIB_SetErr(hn, SFD_ERR_TR_GRAPH);
    }
}

void sftrn_InitTrData(SfdTrnSlot *slot, const SfdTrnFn *fns)
{
    int i;
    slot->termFlg = 0;
    slot->prepFlg = 0;
    slot->fns = fns;
    slot->bufIn = SFD_BUF_NONE;
    for (i = 0; i < 3; i++) {
        slot->bufOut[i] = SFD_BUF_NONE;
    }
    slot->readTot = -1;
}

/* Connects the stream modules of a configuration with the buffers between them. The input goes to the first there is of these:
 * the demultiplexer (a movie), the video decoder, the audio decoder, the user output. Without a demultiplexer the kinds of
 * stream that cannot come are switched off, for this playback and for those after a reset (cond2). -1 when there is none of the
 * four. */
int sftrn_BuildAll(SfdPly *hn, const SfdTrnConfig *config)
{
    if (config->fns[SFD_TR_SYSTEM] != 0) {
        sftrn_ConnTrnBuf0(hn, SFD_TR_INPUT, SFD_BUF_SYSTEM);
        sftrn_BuildSystem(hn, config);
    } else if (config->fns[SFD_TR_VIDEO] != 0) {
        sftrn_ConnTrnBuf0(hn, SFD_TR_INPUT, SFD_BUF_VIDEO);
        sftrn_BuildVideo(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    } else if (config->fns[SFD_TR_AUDIO] != 0) {
        sftrn_ConnTrnBuf0(hn, SFD_TR_INPUT, SFD_BUF_AUDIO);
        sftrn_BuildAudio(hn, config);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else if (config->fns[SFD_TR_USER_OUT] != 0) {
        sftrn_ConnTrnBuf0(hn, SFD_TR_INPUT, SFD_BUF_USER);
        sftrn_BuildUsr(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else {
        return -1;
    }
    return 0;
}

void sftrn_BuildSystem(SfdPly *hn, const SfdTrnConfig *config)
{
    sftrn_ConnBufTrn(hn, SFD_BUF_SYSTEM, SFD_TR_SYSTEM);
    if (config->fns[SFD_TR_VIDEO] != 0) {
        sftrn_ConnTrnBufV(hn, SFD_TR_SYSTEM, SFD_BUF_VIDEO);
        sftrn_BuildVideo(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    }
    if (config->fns[SFD_TR_AUDIO] != 0) {
        sftrn_ConnTrnBufA(hn, SFD_TR_SYSTEM, SFD_BUF_AUDIO);
        sftrn_BuildAudio(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    }
    if (config->fns[SFD_TR_USER_OUT] != 0) {
        sftrn_ConnTrnBufU(hn, SFD_TR_SYSTEM, SFD_BUF_USER);
        sftrn_BuildUsr(hn, config);
    }
}

void sftrn_BuildVideo(SfdPly *hn, const SfdTrnConfig *config)
{
    sftrn_ConnBufTrn(hn, SFD_BUF_VIDEO, SFD_TR_VIDEO);
    sftrn_ConnTrnBuf0(hn, SFD_TR_VIDEO, SFD_BUF_VFRM);
    if (config->fns[SFD_TR_VIDEO_POST] != 0) {
        sftrn_ConnBufTrn(hn, SFD_BUF_VFRM, SFD_TR_VIDEO_POST);
        sftrn_ConnTrnBuf0(hn, SFD_TR_VIDEO_POST, SFD_BUF_VFRM_POST);
        sftrn_ConnBufTrn(hn, SFD_BUF_VFRM_POST, SFD_TR_VIDEO_OUT);
        return;
    }
    sftrn_ConnBufTrn(hn, SFD_BUF_VFRM, SFD_TR_VIDEO_OUT);
}

void sftrn_BuildAudio(SfdPly *hn, const SfdTrnConfig *config)
{
    sftrn_ConnBufTrn(hn, SFD_BUF_AUDIO, SFD_TR_AUDIO);
    sftrn_ConnTrnBuf0(hn, SFD_TR_AUDIO, SFD_BUF_PCM);
    if (config->fns[SFD_TR_AUDIO_POST] != 0) {
        sftrn_ConnBufTrn(hn, SFD_BUF_PCM, SFD_TR_AUDIO_POST);
        sftrn_ConnTrnBuf0(hn, SFD_TR_AUDIO_POST, SFD_BUF_PCM_POST);
        sftrn_ConnBufTrn(hn, SFD_BUF_PCM_POST, SFD_TR_AUDIO_OUT);
        return;
    }
    sftrn_ConnBufTrn(hn, SFD_BUF_PCM, SFD_TR_AUDIO_OUT);
}

void sftrn_BuildUsr(SfdPly *hn, const SfdTrnConfig *config)
{
    sftrn_ConnBufTrn(hn, SFD_BUF_USER, SFD_TR_USER_OUT);
}

void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to)
{
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to)
{
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to)
{
    sftrn_ConnTrnBuf(hn, from, 1, to);
}

void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to)
{
    sftrn_ConnTrnBuf(hn, from, 2, to);
}

void sftrn_ConnTrnBuf(SfdPly *hn, int from, int out, int to)
{
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *ents = hn->buf;

    trn[from].bufOut[out] = to;
    ents[to].inTr = from;
}

void sftrn_ConnBufTrn(SfdPly *hn, int from, int to)
{
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *ents = hn->buf;

    trn[to].bufIn = from;
    ents[from].outTr = to;
}

/* Calls function `entry` (SFD_TRF_*) of each stream module the handle has, in order; ends at the first error and returns it. */
int SFTRN_CallTrSetup(void *sfd, int entry)
{
    SfdPly *hn = sfd;
    int i;
    int err = 0;
    SfdTrnSlot *slot = hn->trn;
    for (i = 0; i < SFD_TR_NUM; i++) {
        const SfdTrnFn *fns = (slot++)->fns;
        if (fns == 0) continue;
        err = fns[entry](hn, 0, 0, 0);
        if (err != 0) break;
    }
    return err;
}

/* Calls function `entry` (SFD_TRF_*) of stream module `index` (SFD_TR_*) with two arguments, whose meaning is the function's;
 * 0 when the handle has no such module. */
int SFTRN_CallTrtTrif(void *sfd, int index, int entry, int first, int second)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    const SfdTrnFn *fns = trn[index].fns;
    if (fns == 0) {
        return 0;
    }
    return fns[entry](hn, first, second, 0);
}

void SFTRN_SetPrepFlg(void *sfd, int index, int value)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    trn[index].prepFlg = value;
}

int SFTRN_GetPrepFlg(void *sfd, int index)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    return trn[index].prepFlg;
}

void SFTRN_SetTermFlg(void *sfd, int index, int value)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    trn[index].termFlg = value;
}

int SFTRN_GetTermFlg(void *sfd, int index)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    return trn[index].termFlg;
}

int SFTRN_IsSetup(void *sfd, int index)
{
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = hn->trn;
    return trn[index].fns != 0;
}
