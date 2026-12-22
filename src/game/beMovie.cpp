#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beMovie.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/setString.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/support/softfloat.h"
#include <string.h>
#include "dw4/support/emptyString.h"
#include "dw4/cri/cri_sndf.h"

/* 60-step fade curves: the rising one starts at 0.04, the falling one at 0.96. */
static float g_fadeInCurve[60] = {
    0.04f, 0.07f, 0.1f, 0.13f, 0.17f, 0.19f, 0.22f, 0.25f, 0.28f, 0.31f,
    0.34f, 0.36f, 0.39f, 0.42f, 0.44f, 0.47f, 0.49f, 0.51f, 0.54f, 0.56f,
    0.58f, 0.6f, 0.62f, 0.64f, 0.67f, 0.68f, 0.7f, 0.72f, 0.74f, 0.75f,
    0.77f, 0.79f, 0.8f, 0.82f, 0.83f, 0.85f, 0.86f, 0.87f, 0.88f, 0.89f,
    0.9f, 0.92f, 0.92f, 0.93f, 0.94f, 0.95f, 0.96f, 0.97f, 0.97f, 0.98f,
    0.98f, 0.99f, 0.99f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
static float g_fadeOutCurve[60] = {
    0.96f, 0.93f, 0.9f, 0.87f, 0.83f, 0.81f, 0.78f, 0.75f, 0.72f, 0.69f,
    0.66f, 0.64f, 0.61f, 0.58f, 0.56f, 0.53f, 0.51f, 0.49f, 0.46f, 0.44f,
    0.42f, 0.4f, 0.38f, 0.36f, 0.33f, 0.32f, 0.3f, 0.28f, 0.26f, 0.25f,
    0.23f, 0.21f, 0.2f, 0.18f, 0.17f, 0.15f, 0.14f, 0.13f, 0.12f, 0.11f,
    0.1f, 0.08f, 0.08f, 0.07f, 0.06f, 0.05f, 0.04f, 0.03f, 0.03f, 0.02f,
    0.02f, 0.01f, 0.01f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

/* beCriAudio::_audioType: an ADX stream played from a file or from memory, or a sound-bank voice. */
enum beCriAudioType { kAudioAdxFile = 1, kAudioAdxMemory = 2, kAudioSndf = 3 };
/* The sound-bank sequence commands, named by the error strings of the calls that send them. */
enum SndfSeqCommand { kSeqSet = 1, kSeqPlay = 2, kSeqStop = 3, kSeqVolume = 4, kSeqGetStatus = 7 };
/* An ADX level in 0.1 dB that means silence, and "no level saved" in _errVolume. */
enum { kSilentVolume = -999 };

namespace Gap {
namespace Bec {

static inline bool isSndfVoice(beCriAudio *s) { return s->_sndf != 0 && s->_audioType == kAudioSndf; }
static inline bool isAdxFileVoice(beCriAudio *s) { return s->_adxt != 0 && s->_audioType == kAudioAdxFile; }
static inline bool isAdxMemoryVoice(beCriAudio *s) { return s->_adxt != 0 && s->_audioType == kAudioAdxMemory; }

bool beCriAudio::setup(int channels) {
    if (channels < 0) {
        igMemoryPool *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
        _sndf = beCriSndf::_instantiateRefFromPool(pool);
        _adxt = 0;
        _audioType = kAudioSndf;
    } else {
        igMemoryPool *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
        _adxt = igAdxAudio::_instantiateRefFromPool(pool);
        _sndf = 0;
        _audioType = kAudioAdxFile;
        int frequency = (channels == 2) ? 48000 : 24000;
        if (_adxt->initialize(channels, 1, 2, frequency) == 0) return 0;
        if (_adxt->createHandle(channels, 1, 2, frequency, 0) == 0) return 0;
    }
    _errVolume = kSilentVolume;
    return 1;
}

void beCriAudio::shutdown() {
    _sndf = 0;
    if (_adxt != 0) {
        _adxt->shutdown();
    }
    _adxt = 0;
}

bool beCriAudio::playFile(const char *name) {
    bool ready = 0;
    igAdxAudio *adxt = _adxt;
    if (adxt != 0) {
        if (_audioType == kAudioAdxFile) ready = 1;
    }
    if (ready) {
        adxt->stop();
        return _adxt->startFile(name);
    }
    return 0;
}

int beCriAudio::playMemory(void *data, int size) {
    bool ready = false;
    igAdxAudio *adxt = _adxt;
    if (adxt != 0) {
        if (_audioType == kAudioAdxMemory) ready = true;
    }
    if (ready) {
        int started = adxt->startMemory(data, size);
        return started;
    }
    return 0;
}

bool beCriAudio::playSfp(int requestId, long long sequence) {
    int ready = _sndf != 0;
    if (ready) ready = _audioType == kAudioSndf;
    if (ready) {
        if (requestId < 1 || requestId > 255) {
            reportError(requestId, "playSfp() - REQUESTID");
            return 0;
        }
        if (SNDF_SeqCommand(kSeqSet, requestId, (int)sequence)) {
            reportError(requestId, "playSfp() - SNDF_SEQ_SET");
            return 0;
        }
        if (SNDF_SeqCommand(kSeqPlay, requestId, 0)) {
            reportError(requestId, "playSfp() - SNDF_SEQ_PLAY");
            return 0;
        }
        _sndf->_req = requestId;
        _sndf->_seq = sequence;
        _sndf->_isPlaying = 0;
        return 1;
    }
    return 0;
}

void beCriAudio::stop() {
    if (isSndfVoice(this)) {
        int requestId = _sndf->_req;
        if (requestId != 0) {
            if (requestId <= 0 || requestId > 255) {
                reportError(requestId, "stop() - REQUESTID");
            } else {
                int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xFF, 0);
                if (status < 0) {
                    reportError(status, "stop() - SNDF_SEQ_GETSTATUS");
                    return;
                }
                if (status > 0) {
                    status = SNDF_SeqCommand(kSeqStop, _sndf->_req & 0xFF, 0);
                    if (status < 0) reportError(status, "stop() - SNDF_SEQ_STOP");
                }
                _sndf->_req = 0;
                _sndf->_seq = 0;
            }
        }
    } else {
        bool adxFile = isAdxFileVoice(this);
        if (adxFile || isAdxMemoryVoice(this)) {
            _adxt->setOutVolume(kSilentVolume);
            _adxt->pause(1);
            _adxt->stop();
        }
    }
}

void beCriAudio::setVolume(int volume) {
    if (isSndfVoice(this)) {
        int requestId = _sndf->_req;
        if (requestId != 0) {
            if (requestId <= 0 || requestId > 255) {
                reportError(requestId, "setVolume() - REQUESTID");
            } else {
                int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xFF, 0);
                if (status < 0) {
                    reportError(status, "setVolume() - SNDF_SEQ_GETSTATUS");
                    return;
                }
                status = SNDF_SeqCommand(kSeqVolume, _sndf->_req & 0xFF, volume);
                if (status < 0) reportError(status, "setVolume() - SNDF_SEQ_VOLUME");
            }
        }
    } else {
        bool adxFile = isAdxFileVoice(this);
        if (adxFile || isAdxMemoryVoice(this)) _adxt->setOutVolume(volume);
    }
}

/* 1 while the voice plays, 0 once it has finished, -1 on an error. */
int beCriAudio::getStatus() {
    if (isSndfVoice(this)) {
        int requestId = _sndf->_req;
        if (requestId == 0) return 0;
        if (requestId < 1 || requestId > 255) {
            reportError(requestId, "getStatus() - REQUESTID");
            return -1;
        }
        int status = SNDF_SeqCommand(kSeqGetStatus, requestId & 0xff, 0);
        if (status < 0) {
            reportError(status, "getStatus() - SNDF_SEQ_GETSTATUS");
            return -1;
        }
        switch (status) {
        case 1: case 2:
            _sndf->_isPlaying = 1;
            return 1;
        default:
            return _sndf->_isPlaying == 0;
        }
    }
    bool adxFile = isAdxFileVoice(this);
    if (adxFile || isAdxMemoryVoice(this)) {
        switch (_adxt->getStatus()) {
        case 0: return 0;
        case 1: case 2: case 3: case 4: return 1;
        case 5: return 0;
        case 6: default: return -1;
        }
    }
    return -1;
}

void beCriAudio::pause(bool pause) {
    if (!isSndfVoice(this)) {
        bool adxFile = isAdxFileVoice(this);
        if (adxFile || isAdxMemoryVoice(this)) _adxt->pause(pause);
    }
}

int beCriAudio::isPaused() {
    bool adxFile;
    if (isSndfVoice(this)) {
        return 0;
    }
    adxFile = isAdxFileVoice(this);
    if (adxFile || isAdxMemoryVoice(this)) {
        return _adxt->getPauseState();
    }
    return 0;
}

/* Mutes and pauses a playing ADX voice, saving its level in _errVolume for resume(). */
void beCriAudio::suspend() {
    bool adxFile;
    int volume;
    int type;
    if (isSndfVoice(this)) {
        _errVolume = 127;
        return;
    }
    adxFile = false;
    if (_adxt != 0) {
        type = _audioType;
        if (type == kAudioAdxFile) {
            adxFile = true;
        }
    }
    if (adxFile || isAdxMemoryVoice(this)) {
        volume = _adxt->getOutVolume();
        if (volume != kSilentVolume) {
            if (_adxt->getPauseState() == 0) {
                _errVolume = volume;
                _adxt->setOutVolume(kSilentVolume);
                _adxt->pause(1);
            }
        } else {
            _errVolume = kSilentVolume;
        }
    }
}

void beCriAudio::resume() {
    bool adxFile;
    if (isSndfVoice(this)) {
        _errVolume = kSilentVolume;
        return;
    }
    adxFile = isAdxFileVoice(this);
    if (adxFile || isAdxMemoryVoice(this)) {
        if (_errVolume != kSilentVolume) {
            _adxt->setOutVolume(_errVolume);
            _adxt->pause(0);
            _errVolume = kSilentVolume;
        }
    }
}

void beCriAudio::reportError(int code, char *where)
{
}
}
}

/* A float's sign bit, cleared to take its magnitude. */
typedef union FloatBits { float f; struct { unsigned magnitude : 31; unsigned sign : 1; } bits; } FloatBits;

namespace Gap {
namespace Bec {

/* Arms a fade from `from` to `to` over `frames` frames along the matching curve and returns the
 * starting ADX level: the base volume plus the curve factor scaled to 0.1 dB below full level. */
int beCriVolume::startFade(int baseVolume, float from, float to, float frames) {
    FloatBits level;
    int first, last, i, j, first2, last2, m, k;
    _isExec = 3;
    _sta = from;
    _end = to;
    if (from < to) {
        first = -1; last = -1;
        for (i = 0; i < 60; i++) {
            if (from <= g_fadeInCurve[i]) { first = i; break; }
        }
        for (j = 59; j > -1; j--) {
            if (to >= g_fadeInCurve[j]) { last = j; break; }
        }
        _current = (float)first;
        _unit = (float)(last - first) / frames;
        level.f = -210.0f * g_fadeInCurve[(int)_current];
        level.bits.sign = 0;
        return baseVolume + ((int)level.f - 210 + _max);
    }
    first2 = -1; last2 = -1;
    for (m = 0; m < 60; m++) {
        if (from >= g_fadeOutCurve[m]) { first2 = m; break; }
    }
    for (k = 59; k > -1; k--) {
        if (to <= g_fadeOutCurve[k]) { last2 = k; break; }
    }
    _current = (float)first2;
    _unit = (float)(last2 - first2) / frames;
    level.f = -210.0f * g_fadeOutCurve[(int)_current];
    level.bits.sign = 0;
    return baseVolume + ((int)level.f - 210 + _max);
}

/* Advances the fade by one frame and returns its curve factor. */
float beCriVolume::stepFade() {
    float position;
    if (_sta < _end) {
        position = _current + _unit;
        _current = position;
        return g_fadeInCurve[(int)position];
    }
    position = _current + _unit;
    _current = position;
    return g_fadeOutCurve[(int)position];
}
}
}

/* The sign bit of the two scaled factors is cleared through a byte bit-field union. */
typedef union FloatBytes { float f; struct { unsigned char b0, b1, b2; unsigned char high : 7; unsigned char sign : 1; } bytes; } FloatBytes;

namespace Gap {
namespace Bec {

/* The next fade level of an ADX voice in 0.1 dB; the fade ends on reaching its target, and a fade
 * to 0 ends in silence. */
int beCriVolume::stepAdxLevel(int baseVolume) {
    float from = _sta;
    float to = _end;
    FloatBytes current, target;
    int level, targetLevel;
    current.f = -210.0f * stepFade();
    current.bytes.sign = 0;
    /* matching construct: read through its address; a plain _max is read earlier */
    level = baseVolume + ((int)current.f - 210 + *(int *)&_max);
    target.f = -210.0f * to;
    target.bytes.sign = 0;
    targetLevel = baseVolume + ((int)target.f - 210 + _max);
    if (!(from <= to)) {
        if (level <= targetLevel) {
            _isExec = 0;
            if (to == 0.0f) {
                return kSilentVolume;
            }
        }
    } else {
        if (level >= targetLevel) {
            _isExec = 0;
        }
    }
    return level;
}

/* The next fade level of a sound-bank voice on its 0..127 scale. */
int beCriVolume::stepSndfLevel(int baseVolume) {
    float to;
    int level;

    to = _end;
    level = (int)(127.0f * stepFade());
    if (level <= (int)(127.0f * to)) {
        _isExec = 0;
        if (to == 0.0f) {
            level = 0;
        }
    }
    return level;
}
}
}

/* A timer is a beBaseInfoRamTimer named in the ram's _dataList. Its time is the world clock (ns)
 * with the bits above 18 scaled by _timeScale, plus _timeBias. */

/* The insight's world time. */
static inline long long worldTimeOf(beBaseInfoRam *ram) { return ram->_parentManager->_insight->_worldTime; }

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
        igSmartPointer<beBaseInfoRamTimer> created = beBaseInfoRamTimer::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool()));
        created->setName(name);
        if (_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
            _dataList = list;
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
    _messenger->registerReceiver(ram, "MOVIE", 0, -1);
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

namespace Gap {
namespace Bec {

/* While a movie plays: Start or Cross stops it, and once it has finished the Lua chunk its
 * beMovieInfoData names runs and the playing name is cleared. */
void beMovie::updateRam(beBaseInfoRam *ram) {
    if (_playingName != 0) {
        bePadData *pad = ((bePadManager *)(_insight->getManagerByType(bePadManager::getClassMeta())))->getPadForPlayer(0);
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
            beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
            beBaseInfoDataList *list = ram->_parentInfo->_dataList.p;
            for (int i = 0; i < list->getCount(); i++) {
                beMovieInfoData *data = beMovieInfoData::dynamicCast(list->get(i));
                if (data == 0) return;
                const char *name = data->getName();
                if (strcmp(_playingName.p, name) == 0) {
                    lua->runNamedChunk(data->_callLuaName.p, 0);
                    break;
                }
            }
            _playingName = (const char *)0;
        }
    }
}

/* A message to the movie controller: names a movie of its beMovieInfo and has it played in a layer. */
bool beMovie::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    beBaseInfo *info = ram->_parentInfo;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case PLAY: {
        const char *movieName = _messenger->getString(0);
        if (_playingName != 0) return 1;
        beBaseInfoDataList *list = info->_dataList;
        for (int i = 0; i < list->getCount(); i++) {
            beMovieInfoData *data = beMovieInfoData::dynamicCast(list->get(i));
            if (data == 0) return 1;
            if (strcmp(movieName, data->getName()) != 0) continue;
            if (_movie != 0) {
                igSmartPointer<igMovieInfo> movie = igMovieInfo::_instantiateRefFromPool(userPool(this));
                movie->setName("Movie Player");
                setString(movie, &igMovieInfo::_codecType, "igCriMovieCodec");
                setString(movie, &igMovieInfo::_path, data->getName());
                _insight->appendInfo(movie);
                _messenger->selectGroup("LAYERCTL");
                _messenger->appendString(data->_parentLayer.p);
                _messenger->dispatchSelected("GETLAYERNODE");
                if (_messenger->getBoolCount() <= 0) return 1;
                igGroup *layer = igGroup::dynamicCast(_messenger->getObject(0));
                if (layer == 0) return 1;
                igAttrSet *layerNode = igAttrSet::dynamicCast(layer->_childList->get(0));
                if (layerNode == 0) return 1;
                if (movie->_sceneInfo == 0) return 1;
                igAttrSet *scene = igAttrSet::dynamicCast(movie->_sceneInfo->_sceneGraph);
                if (scene == 0) return 1;
                layerNode->appendChild(scene);
                igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
                viewer->_parameters->_scene->removeChild(scene);
            }
            _playingName = data->getName();
            break;
        }
        break;
    }
    case STOP:
    case PAUSE:
    case ISPLAY:
        break;
    default:
        return 0;
    }
    return 1;
}
}
}
