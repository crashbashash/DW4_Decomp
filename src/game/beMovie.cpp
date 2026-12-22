#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/beBaseInfoRam.h"
#include "dw4/game/beCriAudio.h"
#include "dw4/game/beCriVolume.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beBaseInfoRamTimer.h"
#include "dw4/game/beCriSndf.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beMovie.h"
#include "dw4/game/beMovieInfo.h"
#include "dw4/game/beMovieInfoData.h"
#include "dw4/game/bePadManager.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/support/softfloat.h"
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/cri/cri_sndf.h"

extern "C" char playSfp_REQUESTID[], playSfp_SNDF_SEQ_SET[], playSfp_SNDF_SEQ_PLAY[];
extern "C" char stop_REQUESTID[], stop_SNDF_SEQ_GETSTATUS[], stop_SNDF_SEQ_STOP[];
extern "C" char setVolume_REQUESTID[], setVolume_SNDF_SEQ_GETSTATUS[], setVolume_SNDF_SEQ_VOLUME[];
extern "C" char getStatus_REQUESTID[], getStatus_SNDF_SEQ_GETSTATUS[];
extern "C" char MOVIE[];
/* 60-step fade curves: the rising one starts at 0.04, the falling one at 0.96. */
extern "C" float g_fadeInCurve[];
extern "C" float g_fadeOutCurve[];

/* beCriAudio::_audioType: an ADX stream played from a file or from memory, or a sound-bank voice. */
enum beCriAudioType { kAudioAdxFile = 1, kAudioAdxMemory = 2, kAudioSndf = 3 };
/* The sound-bank sequence commands, named by the error strings of the calls that send them. */
enum SndfSeqCommand { kSeqSet = 1, kSeqPlay = 2, kSeqStop = 3, kSeqVolume = 4, kSeqGetStatus = 7 };
/* An ADX level in 0.1 dB that means silence, and "no level saved" in _errVolume. */
enum { kSilentVolume = -999 };

extern "C" void beCriAudio_ReportError(beCriAudio *self, int code, char *where);
extern "C" float beCriVolume_StepFade(beCriVolume *self);

static inline bool isSndfVoice(beCriAudio *s) { return s->_sndf != 0 && s->_audioType == kAudioSndf; }
static inline bool isAdxFileVoice(beCriAudio *s) { return s->_adxt != 0 && s->_audioType == kAudioAdxFile; }
static inline bool isAdxMemoryVoice(beCriAudio *s) { return s->_adxt != 0 && s->_audioType == kAudioAdxMemory; }

static inline Gap::igAdxAudio *adxOf(beCriAudio *s) { return (Gap::igAdxAudio *)s->_adxt; }
static inline beCriSndf *sndfOf(beCriAudio *s) { return (beCriSndf *)s->_sndf; }

int beCriAudio_Setup(beCriAudio *self, int channels) {
    if (channels < 0) {
        int allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
        allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
        igObject::release((igObject *)self->_sndf);
        self->_sndf = (int)Gap::Bec::beCriSndf::_instantiateFromPool((igMemoryPoolView *)allocator);
        igObject::release((igObject *)self->_adxt);
        self->_adxt = 0;
        self->_audioType = kAudioSndf;
    } else {
        int allocator = (int)((Gap::Core::igObject *)self)->getMemoryPool();
        allocator = g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0);
        igObject::release((igObject *)self->_adxt);
        self->_adxt = (int)Gap::igAdxAudio::_instantiateFromPool((igMemoryPoolView *)allocator);
        igObject::release((igObject *)self->_sndf);
        self->_sndf = 0;
        self->_audioType = kAudioAdxFile;
        int frequency = (channels == 2) ? 48000 : 24000;
        if (adxOf(self)->initialize(channels, 1, 2, frequency) == 0) return 0;
        if (adxOf(self)->createHandle(channels, 1, 2, frequency, 0) == 0) return 0;
    }
    self->_errVolume = kSilentVolume;
    return 1;
}

void beCriAudio_Release(beCriAudio *self) {
    igObject::release((igObject *)self->_sndf);
    self->_sndf = 0;
    if (self->_adxt != 0) {
        adxOf(self)->shutdown();
    }
    igObject::release((igObject *)self->_adxt);
    self->_adxt = 0;
}

unsigned char beCriAudio_PlayFile(beCriAudio *self, const char *name) {
    unsigned char ready = 0;
    Gap::igAdxAudio *adxt = adxOf(self);
    if (adxt != 0) {
        if (self->_audioType == kAudioAdxFile) ready = 1;
    }
    if (ready) {
        adxt->stop();
        return adxOf(self)->startFile(name);
    }
    return 0;
}

int beCriAudio_PlayMemory(beCriAudio *self, void *data, int size) {
    bool ready = false;
    Gap::igAdxAudio *adxt = (Gap::igAdxAudio *)self->_adxt;
    if (adxt != 0) {
        if (self->_audioType == kAudioAdxMemory) ready = true;
    }
    if (ready) {
        int started = adxt->startMemory(data, size);
        return started;
    }
    return 0;
}

int beCriAudio_PlaySfp(beCriAudio *self, int requestId, long long sequence) {
    int ready = self->_sndf != 0;
    if (ready) ready = self->_audioType == kAudioSndf;
    if (ready) {
        if (requestId < 1 || requestId > 255) {
            beCriAudio_ReportError(self, requestId, playSfp_REQUESTID);
            return 0;
        }
        if (SNDF_SeqCommand(kSeqSet, requestId, (int)sequence)) {
            beCriAudio_ReportError(self, requestId, playSfp_SNDF_SEQ_SET);
            return 0;
        }
        if (SNDF_SeqCommand(kSeqPlay, requestId, 0)) {
            beCriAudio_ReportError(self, requestId, playSfp_SNDF_SEQ_PLAY);
            return 0;
        }
        sndfOf(self)->_req = requestId;
        sndfOf(self)->_seq = sequence;
        sndfOf(self)->_isPlaying = 0;
        return 1;
    }
    return 0;
}

void beCriAudio_Stop(beCriAudio *self) {
    if (isSndfVoice(self)) {
        int requestId = sndfOf(self)->_req;
        if (requestId != 0) {
            if (requestId <= 0 || requestId > 255) {
                beCriAudio_ReportError(self, requestId, stop_REQUESTID);
            } else {
                int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xFF, 0);
                if (status < 0) {
                    beCriAudio_ReportError(self, status, stop_SNDF_SEQ_GETSTATUS);
                    return;
                }
                if (status > 0) {
                    status = SNDF_SeqCommand(kSeqStop, sndfOf(self)->_req & 0xFF, 0);
                    if (status < 0) beCriAudio_ReportError(self, status, stop_SNDF_SEQ_STOP);
                }
                sndfOf(self)->_req = 0;
                sndfOf(self)->_seq = 0;
            }
        }
    } else {
        bool adxFile = isAdxFileVoice(self);
        if (adxFile || isAdxMemoryVoice(self)) {
            adxOf(self)->setOutVolume(kSilentVolume);
            adxOf(self)->pause(1);
            adxOf(self)->stop();
        }
    }
}

void beCriAudio_SetVolume(beCriAudio *self, int volume) {
    if (isSndfVoice(self)) {
        int requestId = sndfOf(self)->_req;
        if (requestId != 0) {
            if (requestId <= 0 || requestId > 255) {
                beCriAudio_ReportError(self, requestId, setVolume_REQUESTID);
            } else {
                int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xFF, 0);
                if (status < 0) {
                    beCriAudio_ReportError(self, status, setVolume_SNDF_SEQ_GETSTATUS);
                    return;
                }
                status = SNDF_SeqCommand(kSeqVolume, sndfOf(self)->_req & 0xFF, volume);
                if (status < 0) beCriAudio_ReportError(self, status, setVolume_SNDF_SEQ_VOLUME);
            }
        }
    } else {
        bool adxFile = isAdxFileVoice(self);
        if (adxFile || isAdxMemoryVoice(self)) adxOf(self)->setOutVolume(volume);
    }
}

/* 1 while the voice plays, 0 once it has finished, -1 on an error. */
int beCriAudio_GetStatus(beCriAudio *self) {
    if (isSndfVoice(self)) {
        int requestId = sndfOf(self)->_req;
        if (requestId == 0) return 0;
        if (requestId < 1 || requestId > 255) {
            beCriAudio_ReportError(self, requestId, getStatus_REQUESTID);
            return -1;
        }
        int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xff, 0);
        if (status < 0) {
            beCriAudio_ReportError(self, status, getStatus_SNDF_SEQ_GETSTATUS);
            return -1;
        }
        switch (status) {
        case 1: case 2:
            sndfOf(self)->_isPlaying = 1;
            return 1;
        default:
            return sndfOf(self)->_isPlaying == 0;
        }
    }
    bool adxFile = isAdxFileVoice(self);
    if (adxFile || isAdxMemoryVoice(self)) {
        switch (adxOf(self)->getStatus()) {
        case 0: return 0;
        case 1: case 2: case 3: case 4: return 1;
        case 5: return 0;
        case 6: default: return -1;
        }
    }
    return -1;
}

void beCriAudio_Pause(beCriAudio *self, unsigned char pause) {
    if (!isSndfVoice(self)) {
        bool adxFile = isAdxFileVoice(self);
        if (adxFile || isAdxMemoryVoice(self)) adxOf(self)->pause(pause);
    }
}

int beCriAudio_IsPaused(beCriAudio *self) {
    bool adxFile;
    if (isSndfVoice(self)) {
        return 0;
    }
    adxFile = isAdxFileVoice(self);
    if (adxFile || isAdxMemoryVoice(self)) {
        return adxOf(self)->getPauseState();
    }
    return 0;
}

/* Mutes and pauses a playing ADX voice, saving its level in _errVolume for beCriAudio_Resume. */
void beCriAudio_Suspend(beCriAudio *self) {
    bool adxFile;
    int volume;
    int type;
    if (isSndfVoice(self)) {
        self->_errVolume = 127;
        return;
    }
    adxFile = false;
    if (self->_adxt != 0) {
        type = self->_audioType;
        if (type == kAudioAdxFile) {
            adxFile = true;
        }
    }
    if (adxFile || isAdxMemoryVoice(self)) {
        volume = adxOf(self)->getOutVolume();
        if (volume != kSilentVolume) {
            if (adxOf(self)->getPauseState() == 0) {
                self->_errVolume = volume;
                adxOf(self)->setOutVolume(kSilentVolume);
                adxOf(self)->pause(1);
            }
        } else {
            self->_errVolume = kSilentVolume;
        }
    }
}

void beCriAudio_Resume(beCriAudio *self) {
    bool adxFile;
    if (isSndfVoice(self)) {
        self->_errVolume = kSilentVolume;
        return;
    }
    adxFile = isAdxFileVoice(self);
    if (adxFile || isAdxMemoryVoice(self)) {
        if (self->_errVolume != kSilentVolume) {
            adxOf(self)->setOutVolume(self->_errVolume);
            adxOf(self)->pause(0);
            self->_errVolume = kSilentVolume;
        }
    }
}

void beCriAudio_ReportError(beCriAudio *, int, char *)
{
}

/* A float's sign bit, cleared to take its magnitude. */
typedef union FloatBits { float f; struct { unsigned magnitude : 31; unsigned sign : 1; } bits; } FloatBits;

/* Arms a fade from `from` to `to` over `frames` frames along the matching curve and returns the
 * starting ADX level: the base volume plus the curve factor scaled to 0.1 dB below full level. */
int beCriVolume_StartFade(beCriVolume *self, int baseVolume, float from, float to, float frames) {
    FloatBits level;
    int first, last, i, j, first2, last2, m, k;
    self->_isExec = 3;
    self->_sta = from;
    self->_end = to;
    if (from < to) {
        first = -1; last = -1;
        for (i = 0; i < 60; i++) {
            if (from <= g_fadeInCurve[i]) { first = i; break; }
        }
        for (j = 59; j > -1; j--) {
            if (to >= g_fadeInCurve[j]) { last = j; break; }
        }
        self->_current = (float)first;
        self->_unit = (float)(last - first) / frames;
        level.f = -210.0f * g_fadeInCurve[(int)self->_current];
        level.bits.sign = 0;
        return baseVolume + ((int)level.f - 210 + self->_max);
    }
    first2 = -1; last2 = -1;
    for (m = 0; m < 60; m++) {
        if (from >= g_fadeOutCurve[m]) { first2 = m; break; }
    }
    for (k = 59; k > -1; k--) {
        if (to <= g_fadeOutCurve[k]) { last2 = k; break; }
    }
    self->_current = (float)first2;
    self->_unit = (float)(last2 - first2) / frames;
    level.f = -210.0f * g_fadeOutCurve[(int)self->_current];
    level.bits.sign = 0;
    return baseVolume + ((int)level.f - 210 + self->_max);
}

/* Advances the fade by one frame and returns its curve factor. */
float beCriVolume_StepFade(beCriVolume *self) {
    float position;
    if (self->_sta < self->_end) {
        position = self->_current + self->_unit;
        self->_current = position;
        return g_fadeInCurve[(int)position];
    }
    position = self->_current + self->_unit;
    self->_current = position;
    return g_fadeOutCurve[(int)position];
}

/* The sign bit of the two scaled factors is cleared through a byte bit-field union. */
typedef union FloatBytes { float f; struct { unsigned char b0, b1, b2; unsigned char high : 7; unsigned char sign : 1; } bytes; } FloatBytes;

/* The next fade level of an ADX voice in 0.1 dB; the fade ends on reaching its target, and a fade
 * to 0 ends in silence. */
int beCriVolume_StepAdxLevel(beCriVolume *self, int baseVolume) {
    float from = self->_sta;
    float to = self->_end;
    FloatBytes current, target;
    int level, targetLevel;
    current.f = -210.0f * beCriVolume_StepFade(self);
    current.bytes.sign = 0;
    level = baseVolume + ((int)current.f - 210 + *(int *)&self->_max);
    target.f = -210.0f * to;
    target.bytes.sign = 0;
    targetLevel = baseVolume + ((int)target.f - 210 + self->_max);
    if (!(from <= to)) {
        if (level <= targetLevel) {
            self->_isExec = 0;
            if (to == 0.0f) {
                return kSilentVolume;
            }
        }
    } else {
        if (level >= targetLevel) {
            self->_isExec = 0;
        }
    }
    return level;
}

/* The next fade level of a sound-bank voice on its 0..127 scale. */
int beCriVolume_StepSndfLevel(beCriVolume *self, int baseVolume) {
    float to;
    int level;

    to = self->_end;
    level = (int)(127.0f * beCriVolume_StepFade(self));
    if (level <= (int)(127.0f * to)) {
        self->_isExec = 0;
        if (to == 0.0f) {
            level = 0;
        }
    }
    return level;
}

/* A timer is a beBaseInfoRamTimer named in the ram's _dataList. Its time is the world clock (ns)
 * with the bits above 18 scaled by _timeScale, plus _timeBias. */

/* The allocator new members come from: the owner's own, or the user pool. */
static inline int allocatorFor(void *owner) {
    int allocator = (int)((Gap::Core::igObject *)owner)->getMemoryPool();
    return g_useOwnerAllocator ? allocator : (int)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* The insight's world time. */
static inline long long worldTimeOf(Gap::Bec::beBaseInfoRam *ram) { return ram->_parentManager->_insight->_worldTime; }

/* The number of nanoseconds in a tick of the timers' clock, as a power of two. */
#define CLOCK_TICK_SHIFT 18

namespace Gap {
namespace Bec {

/* Starts a timer at 0, making it on first use. */
void beBaseInfoRam::startTimer(const char *name, long long endTime)
{
    beBaseInfoRamTimer *timer;
    long long now;
    unsigned ticks;
    float scaled;

    timer = (beBaseInfoRamTimer *)getData(name);
    if (timer == 0) {
        igSmartPointer<beBaseInfoRamTimer> created(beBaseInfoRamTimer::_instantiateFromPool(userPool(this)));
        created->setName(name);
        if (_dataList == 0) {
            createDataList(this);
        }
        _dataList->append(created);
        timer = created;
    }
    now = worldTimeOf(this);
    ticks = (unsigned)(now >> CLOCK_TICK_SHIFT);
    scaled = (float)ticks;
    scaled = scaled * timer->_timeScale;
    timer->_timeBias = -(__fixsfdi(scaled) << CLOCK_TICK_SHIFT);
    timer->_svWorldTime = now;
    timer->_keikaFrame = 1.0f;
    timer->_endTime = endTime;
}

bool beBaseInfoRam::hasTimer(const char *name)
{
    return getData(name) != 0;
}

/* A timer the row does not have counts as expired. */
bool beBaseInfoRam::isTimerExpired(const char *name)
{
    beBaseInfoRamTimer *timer;
    long long endTime;
    timer = (beBaseInfoRamTimer *)getData(name);
    if (timer == 0) {
        return true;
    }
    endTime = timer->_endTime;
    return endTime < getTimerElapsed(name);
}

long long beBaseInfoRam::getTimerElapsed(const char *name)
{
    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
    int ticks = (int)(worldTimeOf(this) >> CLOCK_TICK_SHIFT);
    float scaled = (float)(unsigned int)ticks;
    scaled = scaled * timer->_timeScale;
    long long scaledTicks = __fixsfdi(scaled);
    return (scaledTicks << CLOCK_TICK_SHIFT) + timer->_timeBias;
}

/* Frames (1/60 s) the timer advanced since the previous world frame, at most 3; computed once per
 * world frame. */
float beBaseInfoRam::getTimerFrameDelta(const char *name)
{
    beBaseInfoRamTimer *timer;
    long long now;
    long long time;
    float frames;
    timer = (beBaseInfoRamTimer *)getData(name);
    now = worldTimeOf(this);
    if (now != timer->_svWorldTime) {
        time = getTimerElapsed(name);
        long long elapsed = time - timer->_svBeforTime;
        if (elapsed != 0) {
            frames = __floatdisf(elapsed) / 1.6666667e7f;
            if (!(frames <= 3.0f)) {
                frames = 3.0f;
            }
            timer->_keikaFrame = frames;
            timer->_svBeforTime = time;
        } else {
            timer->_keikaFrame = 0.0f;
        }
        timer->_svWorldTime = now;
    }
    return timer->_keikaFrame;
}

/* Changes the timer's speed without moving its current time. */
void beBaseInfoRam::setTimerScale(const char *name, float scale)
{
    beBaseInfoRamTimer *timer;
    float ticks;
    float oldScale;
    long long bias;
    long long time;

    timer = (beBaseInfoRamTimer *)getData(name);
    oldScale = timer->_timeScale;
    if (scale != oldScale) {
        ticks = (float)(unsigned int)(int)(worldTimeOf(this) >> CLOCK_TICK_SHIFT);
        time = __fixsfdi(ticks * oldScale);
        time <<= CLOCK_TICK_SHIFT;
        time += timer->_timeBias;
        bias = time;
        bias -= __fixsfdi(ticks * scale) << CLOCK_TICK_SHIFT;
        timer->_timeBias = bias;
        timer->_timeScale = scale;
        timer->_keikaFrame = 0.0f;
    }
}

void beBaseInfoRam::setAllTimerScales(float scale)
{
    if (_dataList != 0) {
        int count = _dataList->_count;
        for (int i = 0; i < count; i++) {
            igMetaObject *timerMeta = beBaseInfoRamTimer::getClassMeta();
            beBaseInfoData *entry = _dataList->get(i);
            if (timerMeta == entry->getMeta()) {
                setTimerScale(entry->getName(), scale);
            }
        }
    }
}

void beBaseInfoRam::removeTimer(const char *name)
{
    if (_dataList != 0) {
        beBaseInfoData *found = getData(name);
        if (found != 0) {
            _dataList->remove(_dataList->find(found, 0));
        }
    }
}

void beBaseInfoRam::removeAllTimers()
{
    if (_dataList != 0) {
        int count = _dataList->_count;
        for (int i = 0; i < count; i++) {
            beBaseInfoData *entry = _dataList->get(i);
            igMetaObject *timerMeta = beBaseInfoRamTimer::getClassMeta();
            if (timerMeta == entry->getMeta()) {
                _dataList->remove(i);
                count--;
                i--;
            }
        }
        _dataList->setCapacity(_dataList->getCount());
    }
}

/* Takes a reference to the insight's movie manager. */
void beMovie::prepare() {
    _movie = (igMovieManager *)_insight->getManagerByType(igMovieManager::getClassMeta());
}

void beMovie::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiver((beBaseInfoRam *)ram, MOVIE, 0, -1);
}

igMetaObject *beMovie::getInfoMeta()
{
    return beMovieInfo::getClassMeta();
}
}
}

enum MovieState { kMovieFinished = 2 };
/* Start or Cross in the pad's pressed word skips the movie. */
enum MovieSkipButton { kButtonStart = 0x0008, kButtonCross = 0x4000 };

struct StringHeader { int owner; int refCount; };

/* The game's string pool, created on first use. */
static inline int stringPool(void) {
    if (g_stringPool == 0) {
        int pool = (int)StringPool_Allocate(16);
        if (pool) pool = (int)StringPool_Construct((StringPool *)pool);
        g_stringPool = (StringPool *)pool;
    }
    return (int)g_stringPool;
}

static inline void releaseString(int string) {
    if (string != 0) {
        StringHeader *header = (StringHeader *)string - 1;
        int refs = header->refCount - 1;
        header->refCount = refs;
        if (refs == 0) StringChunk_ReleaseHeader((StringChunk *)header->owner, (StringTokenHeader *)header);
    }
}

/* Points a string field of the movie at the pooled copy of `text`, releasing the string it held. */
static inline void setMovieString(const igSmartPointer<Gap::igMovieInfo> &movie, igStringRef Gap::igMovieInfo::*field, const char *text) {
    /* matching construct: register-allocator tracer — the movie pointer, numbered after the token, colours first and takes s1 */
    char *interned;
    Gap::igMovieInfo *info = movie.p;
    interned = (char *)StringPool_Intern((StringPool *)stringPool(), text);
    releaseString((info->*field).p);
    (info->*field).p = interned;
}

namespace Gap {
namespace Bec {

/* While a movie plays: Start or Cross stops it, and once it has finished the Lua chunk its
 * beMovieInfoData names runs and the playing name is cleared. */
void beMovie::updateRam(beBaseInfoRam *ram) {
    if (_playingName != 0) {
        ::bePadData *pad = (::bePadData *)((bePadManager *)(_insight->getManagerByType(Gap::Bec::bePadManager::getClassMeta())))->getPadForPlayer(0);
        int pressed = pad->_trigger;
        if ((pressed & kButtonStart) || (pressed & kButtonCross)) {
            igMovieManager *player = _movie;
            if (player != 0) player->removeAllInfos();
        }
        igMovieManager *player = _movie;
        bool finished = false;
        if (player != 0) {
            if (player->getMovieState(_playingName.p) == kMovieFinished) finished = true;
        } else finished = true;
        if (finished) {
            beLua *lua = (beLua *)_insight->getManagerByType(g_beLua_metaObject);
            beBaseInfoDataList *list = ram->_parentInfo->_dataList.p;
            for (int i = 0; i < list->getCount(); i++) {
                beMovieInfoData *data = beMovieInfoData::dynamicCast(list->get(i));
                if (data == 0) return;
                const char *name = data->getName();
                if (strcmp(_playingName.p, name) == 0) {
                    beLua__RunNamedChunk(lua, data->_callLuaName.p, 0);
                    break;
                }
            }
            _playingName = (const char *)0;
        }
    }
}

/* A message to the movie controller: names a movie of its beMovieInfo and has it played in a layer. */
int beMovie::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    beBaseInfo *info = ram->_parentInfo;
    switch (_messenger->resolveEnumValue((igMetaEnum *)(beMovie_GetMessageEnum()), (const char *)work->_message)) {
    case 1: {
        const char *movieName = _messenger->getString(0);
        if (_playingName != 0) return 1;
        beBaseInfoDataList *list = info->_dataList;
        for (int i = 0; i < list->getCount(); i++) {
            beMovieInfoData *data = beMovieInfoData::dynamicCast(list->get(i));
            if (data == 0) return 1;
            if (strcmp(movieName, data->getName()) != 0) continue;
            if (_movie != 0) {
                igSmartPointer<igMovieInfo> movie = igMovieInfo::_instantiateRefFromPool((igMemoryPoolView *)allocatorFor(this));
                movie->setName("Movie Player");
                setMovieString(movie, &igMovieInfo::_codecType, "igCriMovieCodec");
                setMovieString(movie, &igMovieInfo::_path, data->getName());
                _insight->appendInfo(movie);
                _messenger->selectGroup("LAYERCTL");
                _messenger->appendString(data->_parentLayer.p);
                _messenger->dispatchSelected("GETLAYERNODE");
                if (_messenger->getBoolCount() <= 0) return 1;
                igGroup *layer = igGroup::dynamicCast((igObject *)_messenger->getObject(0));
                if (layer == 0) return 1;
                igAttrSet *layerNode = igAttrSet::dynamicCast(layer->_childList->get(0));
                if (layerNode == 0) return 1;
                if (movie->_sceneInfo == 0) return 1;
                igAttrSet *scene = igAttrSet::dynamicCast(movie->_sceneInfo->_sceneGraph);
                if (scene == 0) return 1;
                layerNode->appendChild(scene);
                Gap::Viewer::igViewerSceneInfoManager *viewer = (Gap::Viewer::igViewerSceneInfoManager *)_insight->getManagerByType(Gap::Viewer::igViewerSceneInfoManager::getClassMeta());
                viewer->_parameters->_scene->removeChild(scene);
            }
            _playingName = data->getName();
            break;
        }
        break;
    }
    case 0:
    case 2:
    case 3:
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
