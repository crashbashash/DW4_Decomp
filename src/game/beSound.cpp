/* beSound: the sound controller. It answers the SOUND messages (play, stop and fade a cue of the stage's
 * beSoundInfo, ask whether a stream is ready, hand the sound banks to the sound IOP module), keeps the
 * name of the BGM it started, and keeps a bePlaySE row per recently played effect so that the same
 * effect does not start again within 50 ms. The voices themselves belong to beCri. See
 * docs/engine/sound-format.md. */
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beCri.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePlaySE.h"
#include "dw4/game/beSound.h"
#include "dw4/game/beSoundInfo.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include <string.h>

/* beMessenger_ResolveEnumValue values of the handler's command names. */
enum SoundMessage {
    MESSAGE_MODENONE, MESSAGE_STOP, MESSAGE_PLAY, MESSAGE_PLAYatPAUSE, MESSAGE_PAUSEOFF, MESSAGE_VOLUMECTL,
    MESSAGE_BGMSTOP, MESSAGE_ENVSTOP, MESSAGE_SESTOP, MESSAGE_GETWORDLIST, MESSAGE_VOLUMECTL2, MESSAGE_FXCTL,
    MESSAGE_ISREADY, MESSAGE_ISBGMREADY, MESSAGE_ISENVREADY, MESSAGE_ISALLREADY, MESSAGE_GETCURRENTBGM,
    MESSAGE_SNDFVOLUME, MESSAGE_OFFREEZE, MESSAGE_ONFREEZE, MESSAGE_MAKEBINLIST, MESSAGE_ISDONETRANS,
    MESSAGE_FREESFPDATA
};

/* beSoundData::_type: music and ambience stream; every other type is a resident effect. */
enum SoundType { SOUND_BGM = 1, SOUND_ENV = 2 };

/* beBaseInfoRam::_st0 of the controller: the first update drops the stage's static infos, later ones
 * drop the expired play rows. */
enum SoundState { STATE_START = 0, STATE_RUN = 1 };

/* beCri_StopGroup groups. */
enum CriGroup { CRI_GROUP_BGM = 1, CRI_GROUP_ENV = 2, CRI_GROUP_EFFECTS = 4 };

/* beCri::_dataType: every cue streams from the AFS archives, or the effects sit in sound banks. */
enum CriDataType { CRI_DATA_ADX = 0, CRI_DATA_SFP = 1 };

/* igInsightCore::_worldTime nanoseconds an effect is held back after it starts. */
#define EFFECT_REPEAT_HOLD 49999998
/* Frames of the UP and DOWN fades of VOLUMECTL. */
#define VOLUMECTL_FADE_FRAMES 10.0f
/* beMessenger_EnqueueSelected delay of the PLAY retried while a stream fades out. */
#define PLAY_RETRY_DELAY 0xB

#include "dw4/support/emptyString.h"

/* An IEEE single split into its magnitude and sign bit. */
struct FloatBits { unsigned mantissa : 31; unsigned sign : 1; };

static inline float Abs(float value) {
    ((FloatBits *)&value)->sign = 0;
    return value;
}

/* An object's name; an unnamed object reads as the empty string. */
static inline char *NameOf(int name) { return name ? (char *)name : emptyString; }

static inline char *HandleName(int handle) { return NameOf(((beCriHandle *)handle)->_name); }

/* Drops a share of a pooled string; the reference count is the word before the text. */
static inline void ReleaseString(char *text) {
    if (text != 0) {
        int *header = (int *)text - 2;
        int count = ((int *)text)[-1] - 1;
        ((int *)text)[-1] = count;
        if (count == 0) StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header);
    }
}

/* The allocator for an object the owner creates: its own, or the default one. */
static inline void *AllocatorFor(void *owner) {
    void *allocator = ((Gap::Core::igObject *)owner)->getMemoryPool();
    return g_useOwnerAllocator ? allocator : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* The pooled copy of `text`, creating the string pool on first use. */
static inline char *InternString(char *text) {
    if (g_stringPool == 0) {
        int pool = (int)StringPool_Allocate(0x10);
        if (pool != 0) pool = (int)(StringPool_Construct((StringPool *)pool));
        g_stringPool = (StringPool *)pool;
    }
    return StringPool_Intern(g_stringPool, text);
}

/* Stores the pooled copy of `text` in a string field, dropping the field's previous string. */
static inline void SetString(int *field, char *text) {
    char *pooled = InternString(text);
    ReleaseString((char *)*field);
    *field = (int)pooled;
}

/* Owning stack reference to the list of bank names MAKEBINLIST collects, released on scope exit. */
struct NameListRef {
    igStringRefList *p;
    NameListRef(igStringRefList *o) : p(o) {}
    ~NameListRef() { igObject::release(p); }
};
/* Shared stack reference to the system's scratch string object, released on scope exit. */
struct GlobalStrRef {
    Gap::Core::igStringObj *p;
    GlobalStrRef(Gap::Core::igStringObj *o) : p(o) { igObject::ref((igObject *)p); }
    ~GlobalStrRef() { igObject::release((igObject *)p); }
};

namespace Gap {
namespace Bec {

void beSound::prepare() {
    if (_cri == 0) {
        _cri = (Gap::Bec::beCri *)_insight->getManagerByType(Gap::Bec::beCri::getClassMeta());
    }
    _playSEs->removeAll();
    _playSEs->setCapacity(0);
}

void beSound::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiver((beBaseInfoRam *)ram, "SOUND", 0, -1);
    beSoundInfo *info = (beSoundInfo *)ram->_parentInfo;
    _cri->_baseVolume = info->_baseVolume;
    ((beCri *)_cri.p)->setSndfVolume(info->_sndfVolume);
    if (info->_dataType == 0) {
        info->_dataType = "acx";
    }
    if (strcmp(info->_dataType.p, "acx") == 0) {
        _cri->_dataType = CRI_DATA_ADX;
    } else {
        _cri->_dataType = CRI_DATA_SFP;
    }
}

igMetaObject *beSound::getInfoMeta()
{
    return beSoundInfo::getClassMeta();
}

void beSound::updateRam(beBaseInfoRam *ram) {
    beBaseInfoList *infos;
    long long now;
    beBaseInfo *info;
    int infoIndex;
    switch (ram->_st0) {
    case STATE_START:
        _messenger->sendGroup("STATICINFO", "GETINFOLIST");
        if (_messenger->getObjectCount() <= 0) break;
        infos = (Gap::Bec::beBaseInfoList *)_messenger->getObject(0);
        infoIndex = 0;
        while (infoIndex < infos->getCount()) {
            info = infos->getArray()[infoIndex];
            if (info->getName() == 0) {
                infoIndex++;
                continue;
            }
            if (strcmp(info->getName(), "_common") == 0) {
                infoIndex++;
                continue;
            }
            info->_dataList->removeAll();
            info->_dataList->setCapacity(0);
            infos->remove(infoIndex);
        }
        ((beCri *)_cri.p)->setFx("REVERB");
        ram->_st0++;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
    case STATE_RUN:
        now = _insight->_worldTime;
        for (int i = 0; i < _playSEs->getCount(); i++) {
            bePlaySE *playSE = _playSEs->get(i);
            if (playSE->_time < now) {
                _playSEs->removeByValue(playSE, i);
                i--;
            }
        }
    }
}

int beSound::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    beBaseInfoList *infos;
    beSoundInfo *info;
    igNamedObject *object;
    igNamedObjectList *fileNames;
    char *direction;
    char *name;
    float from, to, frames, span;
    int index;
    beCri *cri;
    long long handle;
    int fileIndex;
    int nameIndex;
    char *bankName;
    bool bankFound;
    int infoIndex;
    bool known;
    int knownIndex;
    int objectIndex;
    beSoundData *data;
    void *allocator;
    beBaseInfoDataList *dataList;
    int dataCount;
    int dataIndex;
    long long now;

    info = (beSoundInfo *)ram->_parentInfo;
    switch (_messenger->resolveEnumValue((igMetaEnum *)(beSound_GetMessageEnum()), (const char *)message->_message)) {
    case MESSAGE_STOP:
        if (_messenger->getLongCount() == 0) return 0;
        ((beCri *)_cri.p)->stopByID(_messenger->getLong(0));
        break;
    case MESSAGE_PLAYatPAUSE:
        _cri->_pauseOnetime = 1;
    case MESSAGE_PLAY:
        if ((index = findData(ram, _messenger->getString(0))) == -1) return 0;
        data = (beSoundData *)info->_dataList->get(index);
        switch (data->_type) {
        case SOUND_BGM:
            if (_currentBGM != 0 && strcmp(data->getName(), _currentBGM.p) == 0) return 1;
            if (((beCri *)_cri.p)->playStream((igObjectList *)info->_fnameList.get(), (beSoundData *)data) == 0) {
                _messenger->prepareDelayedGroup("SOUND");
                _messenger->appendString(data->getName());
                _messenger->enqueueSelected("PLAY", PLAY_RETRY_DELAY);
            } else {
                _currentBGM = data->getName();
            }
            break;
        case SOUND_ENV:
            if (((beCri *)_cri.p)->playStream((igObjectList *)info->_fnameList.get(), (beSoundData *)data) == 0) {
                _messenger->prepareDelayedGroup("SOUND");
                _messenger->appendString(data->getName());
                _messenger->enqueueSelected("PLAY", PLAY_RETRY_DELAY);
            }
            break;
        default:
            now = _insight->_worldTime;
            for (int i = 0; i < _playSEs->getCount(); i++) {
                bePlaySE *playSE = _playSEs->get(i);
                if (playSE->_id == index && playSE->_time > now) {
                    _messenger->appendInt(0);
                    _messenger->appendLong(0);
                    return 1;
                }
            }
            handle = ((beCri *)_cri.p)->playEffect((igObjectList *)info->_fnameList.get(), (beSoundData *)data);
            _messenger->appendInt(data->_type);
            _messenger->appendLong(handle);
            if (handle > 0) {
                allocator = AllocatorFor(this);
                igSmartPointer<bePlaySE> row(bePlaySE::_instantiateFromPool((igMemoryPoolView *)allocator));
                row->_id = index;
                row->_time = now + EFFECT_REPEAT_HOLD;
                _playSEs->append(row);
            }
            break;
        }
        break;
    case MESSAGE_PAUSEOFF:
        cri = _cri;
        ((beCri *)cri)->unpauseByName(_messenger->getString(0));
        break;
    case MESSAGE_VOLUMECTL:
        direction = (char *)(_messenger->getString(0));
        if (_messenger->getLongCount() > 0) {
            if (strcmp(direction, "UP") == 0) {
                cri = _cri;
                ((beCri *)cri)->fadeByID(_messenger->getLong(0), 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
            } else if (strcmp(direction, "DOWN") == 0) {
                cri = _cri;
                ((beCri *)cri)->fadeByID(_messenger->getLong(0), 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
            }
            break;
        }
        if (_messenger->getStringCount() <= 1) break;
        name = (char *)(_messenger->getString(1));
        if (strcmp(direction, "UP") == 0) {
            ((beCri *)_cri.p)->fadeByName(name, 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
        } else if (strcmp(direction, "DOWN") == 0) {
            ((beCri *)_cri.p)->fadeByName(name, 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
        }
        if (_currentBGM != 0 && strcmp(name, _currentBGM.p) == 0) {
            _currentBGM = (const char *)0;
        }
        break;
    case MESSAGE_VOLUMECTL2:
        if (_messenger->getStringCount() <= 0) return 0;
        if (_messenger->getFloatCount() < 3) return 0;
        name = (char *)(_messenger->getString(0));
        from = _messenger->getFloat(0);
        to = _messenger->getFloat(1);
        frames = _messenger->getFloat(2);
        span = Abs(from - to); /* retail computes the size of the change and never uses it */
        ((beCri *)_cri.p)->fadeByName(name, from, to, frames);
        break;
    case MESSAGE_BGMSTOP:
        ((beCri *)_cri.p)->stopGroup(CRI_GROUP_BGM);
        _currentBGM = (const char *)0;
        break;
    case MESSAGE_ENVSTOP:
        ((beCri *)_cri.p)->stopGroup(CRI_GROUP_ENV);
        break;
    case MESSAGE_SESTOP:
        ((beCri *)_cri.p)->stopGroup(CRI_GROUP_EFFECTS);
        break;
    case MESSAGE_FXCTL:
        ((beCri *)_cri.p)->setFx(_messenger->getString(0));
        break;
    case MESSAGE_GETWORDLIST:
        dataList = info->_dataList;
        dataCount = dataList->getCount();
        for (dataIndex = 0; dataIndex < dataCount; dataIndex++) {
            _messenger->appendString(dataList->get(dataIndex)->getName());
        }
        break;
    case MESSAGE_ISREADY:
    case MESSAGE_ISALLREADY:
        if (_messenger->getStringCount() <= 0) {
            name = "ALL";
        } else {
            name = (char *)(_messenger->getString(0));
        }
        /* matching construct: retail widens the one-byte answer (andi) before passing it on */
        _messenger->appendBool((int)((beCri *)_cri.p)->isReady(name));
        break;
    case MESSAGE_ISBGMREADY:
        _messenger->appendBool((int)((beCri *)_cri.p)->isReady(HandleName((int)_cri->_hdBGM.p)));
        break;
    case MESSAGE_ISENVREADY:
        _messenger->appendBool((int)((beCri *)_cri.p)->isReady(HandleName((int)_cri->_hdENV.p)));
        break;
    case MESSAGE_SNDFVOLUME:
        ((beCri *)_cri.p)->setSndfVolume(_messenger->getInt(0));
        break;
    case MESSAGE_ONFREEZE:
        ((beCri *)_cri.p)->setFreezeAudible(0);
        break;
    case MESSAGE_OFFREEZE:
        ((beCri *)_cri.p)->setFreezeAudible(1);
        break;
    case MESSAGE_MAKEBINLIST:
        if (info->_dataType == 0) return 0;
        _messenger->sendGroup("STATICINFO", "GETINFOLIST");
        if (_messenger->getObjectCount() <= 0) return 0;
        infos = (Gap::Bec::beBaseInfoList *)_messenger->getObject(0);
        fileNames = info->_fnameList;
        allocator = AllocatorFor(this);
        {
            NameListRef banks((::igStringRefList *)igStringRefList::_instantiateFromPool((igMemoryPoolView *)allocator));
            GlobalStrRef scratch((Gap::Core::igStringObj *)_system->_globalStrObj);
            for (fileIndex = 0; fileIndex < fileNames->getCount(); fileIndex++) {
                scratch.p->set(fileNames->get(fileIndex)->getName());
                scratch.p->keepFileExtension();
                scratch.p->removeSub(0, 1);
                const char *dataType = info->_dataType.p;
                if (strcmp(dataType, scratch.p->getBuffer()) == 0) {
                    scratch.p->set(fileNames->get(fileIndex)->getName());
                    scratch.p->removePathFromFileName();
                    scratch.p->toLower();
                    known = false;
                    igStringRef bank(scratch.p->getBuffer());
                    for (knownIndex = 0; knownIndex < banks.p->_count; knownIndex++) {
                        if (strcmp(bank.p, ((Gap::Core::igStringRefList *)banks.p)->get(knownIndex).p) == 0) {
                            known = true;
                            break;
                        }
                    }
                    if (known == false) {
                        ((Gap::Core::igStringRefList *)banks.p)->append(bank);
                    }
                }
            }
            for (nameIndex = 0; nameIndex < banks.p->_count; nameIndex++) {
                bankName = ((Gap::Core::igStringRefList *)banks.p)->get(nameIndex).p;
                bankFound = false;
                for (infoIndex = 0; infoIndex < infos->getCount(); infoIndex++) {
                    beBaseInfoDataList *objects = infos->get(infoIndex)->_dataList;
                    for (objectIndex = 0; objectIndex < objects->getCount(); objectIndex++) {
                        object = objects->get(objectIndex);
                        if (strcmp(object->getName(), bankName) == 0) {
                            ((igObjectList *)_cri->_lsBinObjs)->append(object);
                            bankFound = true;
                            break;
                        }
                    }
                    if (bankFound) break;
                }
            }
        }
        ((beCri *)_cri.p)->startSfpTransfers();
        break;
    case MESSAGE_ISDONETRANS:
        _messenger->appendBool((int)((beCri *)_cri.p)->isTransferDone());
        break;
    case MESSAGE_FREESFPDATA:
        if (_cri->_dataType == CRI_DATA_SFP) {
            ((beCri *)_cri.p)->freeSfpData(1);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

int beSound::findData(beBaseInfoRam *ram, const char *name) {
    beBaseInfoDataList *list = ram->_parentInfo->_dataList;
    int count = list->getCount();
    for (int i = 0; i < count; i++) {
        if (strcmp(name, list->get(i)->getName()) == 0) {
            return i;
        }
    }
    return -1;
}
}
}
