#include "dw4/game/beBaseInfoRamTimer.h"
#include "dw4/game/beCriAudio.h"
#include "dw4/game/beCriVolume.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beMovie.h"
#include "dw4/game/beMovieInfo.h"
#include "dw4/game/beMovieInfoData.h"
#include "dw4/game/bePadManager.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include <string.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/cri_sndf.h"
#include "dw4/game/beTime.h"
#include "dw4/game/padBits.h"
#include "dw4/game/soundTypes.h"
#include "dw4/game/receivers.h"

/* A fade in 60 steps, fast at first and slow at the end (nearly 1 - (1 - t)^2), and the same from 1 down to 0. */
enum { FADE_STEPS = 60 };
/* A fade spans 21 dB, in ADX's unit of a tenth: a factor of 0 is that much below the full level, 1 is the full level. */
enum { FADE_RANGE = 210 };
static float g_fadeInCurve[FADE_STEPS] = {
    0.04f, 0.07f, 0.1f, 0.13f, 0.17f, 0.19f, 0.22f, 0.25f, 0.28f, 0.31f,
    0.34f, 0.36f, 0.39f, 0.42f, 0.44f, 0.47f, 0.49f, 0.51f, 0.54f, 0.56f,
    0.58f, 0.6f, 0.62f, 0.64f, 0.67f, 0.68f, 0.7f, 0.72f, 0.74f, 0.75f,
    0.77f, 0.79f, 0.8f, 0.82f, 0.83f, 0.85f, 0.86f, 0.87f, 0.88f, 0.89f,
    0.9f, 0.92f, 0.92f, 0.93f, 0.94f, 0.95f, 0.96f, 0.97f, 0.97f, 0.98f,
    0.98f, 0.99f, 0.99f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
static float g_fadeOutCurve[FADE_STEPS] = {
    0.96f, 0.93f, 0.9f, 0.87f, 0.83f, 0.81f, 0.78f, 0.75f, 0.72f, 0.69f,
    0.66f, 0.64f, 0.61f, 0.58f, 0.56f, 0.53f, 0.51f, 0.49f, 0.46f, 0.44f,
    0.42f, 0.4f, 0.38f, 0.36f, 0.33f, 0.32f, 0.3f, 0.28f, 0.26f, 0.25f,
    0.23f, 0.21f, 0.2f, 0.18f, 0.17f, 0.15f, 0.14f, 0.13f, 0.12f, 0.11f,
    0.1f, 0.08f, 0.08f, 0.07f, 0.06f, 0.05f, 0.04f, 0.03f, 0.03f, 0.02f,
    0.02f, 0.01f, 0.01f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};


namespace Gap {
namespace Bec {

/* A sequence of the sound bank plays under an id from 1 to 255; its volume goes to 127. */
enum { SNDF_LAST_ID = 255, SNDF_FULL_LEVEL = 127 };

static inline bool isSndfVoice(beCriAudio *voice) { return voice->_sndf != 0 && voice->_audioType == AUDIO_SNDF; }
static inline bool isAdxFileVoice(beCriAudio *voice) { return voice->_adxt != 0 && voice->_audioType == AUDIO_ADX_FILE; }
static inline bool isAdxMemoryVoice(beCriAudio *voice) { return voice->_adxt != 0 && voice->_audioType == AUDIO_ADX_MEMORY; }

/* Makes the voice's player: for the sound bank when `channels` is negative, else for ADX, at 48000 samples a second for two
 * channels and 24000 for one. False when the ADX player cannot be
 * made. */
bool beCriAudio::setup(int channels) {
    if (channels < 0) {
        igMemoryPool *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
        _sndf = beCriSndf::_instantiateRefFromPool(pool);
        _adxt = 0;
        _audioType = AUDIO_SNDF;
    } else {
        igMemoryPool *pool = getMemoryPool();
        pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleUser0);
        _adxt = igAdxAudio::_instantiateRefFromPool(pool);
        _sndf = 0;
        _audioType = AUDIO_ADX_FILE;
        int frequency = channels == 2 ? 48000 : 24000;
        if (_adxt->initialize(channels, 1, 2, frequency) == 0) return 0;
        if (_adxt->createHandle(channels, 1, 2, frequency, 0) == 0) return 0;
    }
    _errVolume = ADX_SILENT;  /* no level saved */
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
    if (isAdxFileVoice(this)) {
        _adxt->stop();
        return _adxt->startFile(name);
    }
    return 0;
}

int beCriAudio::playMemory(void *data, int size) {
    /* matching construct: natural, isAdxMemoryVoice(this) as in playFile: 16 bytes less */
    bool ready = false;
    igAdxAudio *adxt = _adxt;
    if (adxt != 0) {
        if (_audioType == AUDIO_ADX_MEMORY) ready = true;
    }
    if (ready) {
        int started = adxt->startMemory(data, size);
        return started;
    }
    return 0;
}

/* Plays a sequence of the sound bank under an id of its own, by which the other functions find it again. */
bool beCriAudio::playSfp(int requestId, long long sequence) {
    if (isSndfVoice(this)) {
        if (requestId < 1 || requestId > SNDF_LAST_ID) {
            reportError(requestId, "playSfp() - REQUESTID");
            return 0;
        }
        if (SNDF_SeqCommand(SNDF_SEQ_SET, requestId, (int)sequence)) {
            reportError(requestId, "playSfp() - SNDF_SEQ_SET");
            return 0;
        }
        if (SNDF_SeqCommand(SNDF_SEQ_PLAY, requestId, 0)) {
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
            if (requestId <= 0 || requestId > SNDF_LAST_ID) {
                reportError(requestId, "stop() - REQUESTID");
            } else {
                int status = SNDF_SeqCommand(SNDF_SEQ_GETSTATUS, requestId & 0xFF, 0);
                if (status < 0) {
                    reportError(status, "stop() - SNDF_SEQ_GETSTATUS");
                    return;
                }
                if (status > 0) {
                    status = SNDF_SeqCommand(SNDF_SEQ_STOP, _sndf->_req & 0xFF, 0);
                    if (status < 0) reportError(status, "stop() - SNDF_SEQ_STOP");
                }
                _sndf->_req = 0;
                _sndf->_seq = 0;
            }
        }
    } else {
        if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) {
            _adxt->setOutVolume(ADX_SILENT);
            _adxt->pause(1);
            _adxt->stop();
        }
    }
}

void beCriAudio::setVolume(int volume) {
    if (isSndfVoice(this)) {
        int requestId = _sndf->_req;
        if (requestId != 0) {
            if (requestId <= 0 || requestId > SNDF_LAST_ID) {
                reportError(requestId, "setVolume() - REQUESTID");
            } else {
                int status = SNDF_SeqCommand(SNDF_SEQ_GETSTATUS, requestId & 0xFF, 0);
                if (status < 0) {
                    reportError(status, "setVolume() - SNDF_SEQ_GETSTATUS");
                    return;
                }
                status = SNDF_SeqCommand(SNDF_SEQ_VOLUME, _sndf->_req & 0xFF, volume);
                if (status < 0) reportError(status, "setVolume() - SNDF_SEQ_VOLUME");
            }
        }
    } else {
        if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) _adxt->setOutVolume(volume);
    }
}

/* 1 while the voice plays, 0 once it has finished, -1 on an error. */
int beCriAudio::getStatus() {
    if (isSndfVoice(this)) {
        int requestId = _sndf->_req;
        if (requestId == 0) return 0;
        if (requestId < 1 || requestId > SNDF_LAST_ID) {
            reportError(requestId, "getStatus() - REQUESTID");
            return -1;
        }
        int status = SNDF_SeqCommand(SNDF_SEQ_GETSTATUS, requestId & 0xff, 0);
        if (status < 0) {
            reportError(status, "getStatus() - SNDF_SEQ_GETSTATUS");
            return -1;
        }
        switch (status) {
        case SNDF_SEQ_VOICES: case SNDF_SEQ_NOTES:
            _sndf->_isPlaying = 1;
            return 1;
        /* Not begun yet counts as playing. A bug of the original: notes and voices at once, 3, come here too, so a sequence that goes on after a
         * pause without voices counts as over, and beCri::update stops it. */
        default:
            return _sndf->_isPlaying == 0;
        }
    }
    if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) {
        switch (_adxt->getStatus()) {
        case ADXT_STAT_STOP: return 0;
        case ADXT_STAT_DECINFO: case ADXT_STAT_PREP: case ADXT_STAT_PLAYING: case ADXT_STAT_DECEND: return 1;
        case ADXT_STAT_PLAYEND: return 0;
        case ADXT_STAT_ERROR: default: return -1;
        }
    }
    return -1;
}

void beCriAudio::pause(bool pause) {
    if (!isSndfVoice(this)) {
        if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) _adxt->pause(pause);
    }
}

int beCriAudio::isPaused() {
    if (isSndfVoice(this)) {
        return 0;
    }
    if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) {
        return _adxt->getPauseState();
    }
    return 0;
}

/* Mutes and pauses a playing ADX voice, saving its level in _errVolume for resume(). A sound-bank voice plays on. */
void beCriAudio::suspend() {
    if (isSndfVoice(this)) {
        _errVolume = SNDF_FULL_LEVEL;
        return;
    }
    if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) {
        int volume = _adxt->getOutVolume();
        if (volume != ADX_SILENT) {
            if (_adxt->getPauseState() == 0) {
                _errVolume = volume;
                _adxt->setOutVolume(ADX_SILENT);
                _adxt->pause(1);
            }
        } else {
            _errVolume = ADX_SILENT;
        }
    }
}

void beCriAudio::resume() {
    if (isSndfVoice(this)) {
        _errVolume = ADX_SILENT;
        return;
    }
    if (isAdxFileVoice(this) || isAdxMemoryVoice(this)) {
        if (_errVolume != ADX_SILENT) {
            _adxt->setOutVolume(_errVolume);
            _adxt->pause(0);
            _errVolume = ADX_SILENT;
        }
    }
}

void beCriAudio::reportError(int code, char *where)
{
}

/* A float's sign bit, cleared to take its magnitude. */
typedef union FloatBits { float f; struct { unsigned magnitude : 31; unsigned sign : 1; } bits; } FloatBits;

/* The ADX level for a fade's factor: 21 dB under the base volume at 0, the base volume at 1. */
static inline int fadeLevel(int baseVolume, float factor, int max)
{
    FloatBits below;
    below.f = -(float)FADE_RANGE * factor;
    below.bits.sign = 0;
    return baseVolume + ((int)below.f - FADE_RANGE + max);
}

/* Starts a fade from the factor `from` to `to`, 0 the quietest to 1 the full level, over `frames` frames, and returns the ADX level to
 * start with. The fade walks along the curve for its direction: it begins at the first step that has reached `from`, ends
 * at the last that has not passed `to`, and _unit is the part of a step it goes each frame. */
int beCriVolume::startFade(int baseVolume, float from, float to, float frames) {
    _isExec = beCriVolume::FLEXIBLE;
    _sta = from;
    _end = to;
    if (from < to) {
        int first = -1;
        int last = -1;
        for (int i = 0; i < FADE_STEPS; i++) {
            if (from <= g_fadeInCurve[i]) { first = i; break; }
        }
        for (int i = FADE_STEPS - 1; i > -1; i--) {
            if (to >= g_fadeInCurve[i]) { last = i; break; }
        }
        _current = (float)first;
        _unit = (float)(last - first) / frames;
        return fadeLevel(baseVolume, g_fadeInCurve[(int)_current], _max);
    }
    int first = -1;
    int last = -1;
    for (int i = 0; i < FADE_STEPS; i++) {
        if (from >= g_fadeOutCurve[i]) { first = i; break; }
    }
    for (int i = FADE_STEPS - 1; i > -1; i--) {
        if (to <= g_fadeOutCurve[i]) { last = i; break; }
    }
    _current = (float)first;
    _unit = (float)(last - first) / frames;
    return fadeLevel(baseVolume, g_fadeOutCurve[(int)_current], _max);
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

/* One frame of an ADX voice's fade: its new level, in tenths of a decibel. The fade is over once the level has reached or
 * passed that of its end, _end. A fade down to 0 then gives silence, as its lowest level is still 21 dB under the full one. */
int beCriVolume::stepAdxLevel(int baseVolume) {
    float from = _sta;
    float to = _end;
    FloatBits current;
    current.f = -(float)FADE_RANGE * stepFade();
    current.bits.sign = 0;
    /* matching construct: natural, fadeLevel(baseVolume, stepFade(), _max): _max is read too early */
    int level = baseVolume + ((int)current.f - FADE_RANGE + *(int *)&_max);
    int targetLevel = fadeLevel(baseVolume, to, _max);
    if (from > to) {
        if (level <= targetLevel) {
            _isExec = beCriVolume::STAY;
            if (to == 0.0f) return ADX_SILENT;
        }
    } else if (level >= targetLevel) {
        _isExec = beCriVolume::STAY;
    }
    return level;
}

/* The next fade level of a sound-bank voice on its 0..127 scale. A bug of the original: the direction is not asked as in
 * stepAdxLevel, so a rising fade ends on its first step. */
int beCriVolume::stepSndfLevel(int baseVolume) {
    float to = _end;
    int level = (int)((float)SNDF_FULL_LEVEL * stepFade());
    if (level <= (int)((float)SNDF_FULL_LEVEL * to)) {
        _isExec = beCriVolume::STAY;
        if (to == 0.0f) {
            level = 0;
        }
    }
    return level;
}

/* A timer is a beBaseInfoRamTimer named in the ram's _dataList. Its time is the world clock (ns)
 * with the bits above 18 scaled by _timeScale, plus _timeBias. */

/* The insight's world time. */
static inline long long worldTimeOf(beBaseInfoRam *ram) { return ram->_parentManager->_insight->_worldTime; }

/* Starts a timer at 0, making it on first use. */
void beBaseInfoRam::startTimer(const char *name, long long endTime)
{
    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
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
    long long now = worldTimeOf(this);
    timer->setAnimationTime(0, now);
    timer->_svWorldTime = now;
    timer->_keikaFrame = 1.0f;
    /* A bug of the original: _svBeforTime stays, so the first getTimerFrameDelta of a timer started again while it runs goes
     * back by the time it had run. */
    timer->_endTime = endTime;
}

bool beBaseInfoRam::hasTimer(const char *name)
{
    return getData(name) != 0;
}

/* A timer the row does not have counts as expired. */
bool beBaseInfoRam::isTimerExpired(const char *name)
{
    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
    if (timer == 0) {
        return true;
    }
    long long endTime = timer->_endTime;
    return endTime < getTimerElapsed(name);
}

long long beBaseInfoRam::getTimerElapsed(const char *name)
{
    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
    int ticks = (int)(worldTimeOf(this) >> CLOCK_TICK_SHIFT);
    float scaled = (float)(unsigned int)ticks;
    scaled = scaled * timer->_timeScale;
    long long scaledTicks = (long long)scaled;
    return (scaledTicks << CLOCK_TICK_SHIFT) + timer->_timeBias;
}

/* Frames (1/60 s) the timer advanced since the previous world frame, at most 3; computed once per
 * world frame. */
float beBaseInfoRam::getTimerFrameDelta(const char *name)
{
    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
    long long now = worldTimeOf(this);
    if (now != timer->_svWorldTime) {
        long long time = getTimerElapsed(name);
        long long elapsed = time - timer->_svBeforTime;
        if (elapsed != 0) {
            float frames = (float)elapsed / NANOSECONDS_PER_FRAME;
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

    beBaseInfoRamTimer *timer = (beBaseInfoRamTimer *)getData(name);
    float oldScale = timer->_timeScale;
    if (scale != oldScale) {
        float ticks = (float)(unsigned int)(worldTimeOf(this) >> CLOCK_TICK_SHIFT);
        long long time = (long long)(ticks * oldScale);
        time <<= CLOCK_TICK_SHIFT;
        time += timer->_timeBias;
        long long bias = time;
        bias -= (long long)(ticks * scale) << CLOCK_TICK_SHIFT;
        timer->_timeBias = bias;
        timer->_timeScale = scale;
        timer->_keikaFrame = 0.0f;
    }
}

void beBaseInfoRam::setAllTimerScales(float scale)
{
    if (_dataList != 0) {
        int count = _dataList->getCount();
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
        int count = _dataList->getCount();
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
    _messenger->registerReceiver(ram, "MOVIE", 0, ANY_RAM);
}

igMetaObject *beMovie::getInfoMeta()
{
    return beMovieInfo::getClassMeta();
}

enum MovieState { kMovieFinished = 2 };

/* While a movie plays: Start or Cross stops it, and once it has finished the Lua chunk its
 * beMovieInfoData names runs and the playing name is cleared. */
void beMovie::updateRam(beBaseInfoRam *ram) {
    if (_playingName != 0) {
        bePadData *pad = ((bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta()))->getPadForPlayer(0);
        int pressed = pad->_trigger;
        if ((pressed & PAD_START) || (pressed & PAD_CROSS)) {
            igMovieManager *player = _movie;
            if (player != 0) player->removeAllInfos();
        }
        igMovieManager *player = _movie;
        bool finished = false;
        if (player != 0) {
            if (player->getMovieState(_playingName) == kMovieFinished) finished = true;
        } else finished = true;
        if (finished) {
            beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
            beBaseInfoDataList *list = ram->_parentInfo->_dataList.p;
            for (int i = 0; i < list->getCount(); i++) {
                beMovieInfoData *data = beMovieInfoData::dynamicCast(list->get(i));
                if (data == 0) return;
                const char *name = data->getName();
                if (strcmp(_playingName, name) == 0) {
                    lua->runNamedChunk(data->_callLuaName, 0);
                    break;
                }
            }
            _playingName = 0;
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
                movie->setCodecType("igCriMovieCodec");
                movie->setPath(data->getName());
                _insight->appendInfo(movie);
                _messenger->selectGroup("LAYERCTL");
                _messenger->appendString(data->_parentLayer);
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
