/* beSound: the sound controller. It answers the SOUND messages (play, stop and fade a cue of the stage's
 * beSoundInfo, ask whether a stream is ready, hand the sound banks to the sound IOP module), keeps the
 * name of the BGM it started, and keeps a bePlaySE row per recently played effect so that the same
 * effect does not start again within 50 ms. The voices themselves belong to beCri. See
 * docs/engine/sound-format.md. */
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beSound.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include <string.h>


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

/* The allocator for an object the owner creates: its own, or the default one. */
static inline void *AllocatorFor(void *owner) {
    void *allocator = ((igObject *)owner)->getMemoryPool();
    return g_useOwnerAllocator ? allocator : igGetMemoryPool(kIGMemoryPoolHandleUser1);
}

namespace Gap {
namespace Bec {

void beSound::prepare() {
    if (_cri == 0) {
        _cri = (beCri *)_insight->getManagerByType(beCri::getClassMeta());
    }
    _playSEs->removeAll();
    _playSEs->setCapacity(0);
}

void beSound::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiver(ram, "SOUND", 0, -1);
    beSoundInfo *info = (beSoundInfo *)ram->_parentInfo;
    _cri->_baseVolume = info->_baseVolume;
    _cri.p->setSndfVolume(info->_sndfVolume);
    if (info->_dataType == 0) {
        info->_dataType = "acx";
    }
    if (strcmp(info->_dataType, "acx") == 0) {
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
        infos = (beBaseInfoList *)_messenger->getObject(0);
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
        _cri.p->setFx("REVERB");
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

bool beSound::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    beBaseInfoList *infos;
    beSoundInfo *info;
    igNamedObject *object;
    igNamedObjectList *fileNames;
    const char *direction;
    const char *name;
    float from, to, frames, span;
    int index;
    beCri *cri;
    long long handle;
    int fileIndex;
    int nameIndex;
    const char *bankName;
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
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), message->_message)) {
    case STOP:
        if (_messenger->getLongCount() == 0) return 0;
        _cri.p->stopByID(_messenger->getLong(0));
        break;
    case PLAYatPAUSE:
        _cri->_pauseOnetime = 1;
    case PLAY:
        if ((index = findData(ram, _messenger->getString(0))) == -1) return 0;
        data = (beSoundData *)info->_dataList->get(index);
        switch (data->_type) {
        case SOUND_BGM:
            if (_currentBGM != 0 && strcmp(data->getName(), _currentBGM) == 0) return 1;
            if (_cri.p->playStream(info->_fnameList, data) == 0) {
                _messenger->prepareDelayedGroup("SOUND");
                _messenger->appendString(data->getName());
                _messenger->enqueueSelected("PLAY", PLAY_RETRY_DELAY);
            } else {
                _currentBGM = data->getName();
            }
            break;
        case SOUND_ENV:
            if (_cri.p->playStream(info->_fnameList, data) == 0) {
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
            handle = _cri.p->playEffect(info->_fnameList, data);
            _messenger->appendInt(data->_type);
            _messenger->appendLong(handle);
            if (handle > 0) {
                igSmartPointer<bePlaySE> row = bePlaySE::_instantiateRefFromPool(userPool(this));
                row->_id = index;
                row->_time = now + EFFECT_REPEAT_HOLD;
                _playSEs->append(row);
            }
            break;
        }
        break;
    case PAUSEOFF:
        cri = _cri;
        cri->unpauseByName(_messenger->getString(0));
        break;
    case VOLUMECTL:
        direction = _messenger->getString(0);
        if (_messenger->getLongCount() > 0) {
            if (strcmp(direction, "UP") == 0) {
                cri = _cri;
                cri->fadeByID(_messenger->getLong(0), 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
            } else if (strcmp(direction, "DOWN") == 0) {
                cri = _cri;
                cri->fadeByID(_messenger->getLong(0), 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
            }
            break;
        }
        if (_messenger->getStringCount() <= 1) break;
        name = _messenger->getString(1);
        if (strcmp(direction, "UP") == 0) {
            _cri.p->fadeByName(name, 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
        } else if (strcmp(direction, "DOWN") == 0) {
            _cri.p->fadeByName(name, 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
        }
        if (_currentBGM != 0 && strcmp(name, _currentBGM) == 0) {
            _currentBGM = 0;
        }
        break;
    case VOLUMECTL2:
        if (_messenger->getStringCount() <= 0) return 0;
        if (_messenger->getFloatCount() < 3) return 0;
        name = _messenger->getString(0);
        from = _messenger->getFloat(0);
        to = _messenger->getFloat(1);
        frames = _messenger->getFloat(2);
        span = Abs(from - to); /* retail computes the size of the change and never uses it */
        _cri.p->fadeByName(name, from, to, frames);
        break;
    case BGMSTOP:
        _cri.p->stopGroup(CRI_GROUP_BGM);
        _currentBGM = 0;
        break;
    case ENVSTOP:
        _cri.p->stopGroup(CRI_GROUP_ENV);
        break;
    case SESTOP:
        _cri.p->stopGroup(CRI_GROUP_EFFECTS);
        break;
    case FXCTL:
        _cri.p->setFx(_messenger->getString(0));
        break;
    case GETWORDLIST:
        dataList = info->_dataList;
        dataCount = dataList->getCount();
        for (dataIndex = 0; dataIndex < dataCount; dataIndex++) {
            _messenger->appendString(dataList->get(dataIndex)->getName());
        }
        break;
    case ISREADY:
    case ISALLREADY: {
        if (_messenger->getStringCount() <= 0) {
            name = "ALL";
        } else {
            name = _messenger->getString(0);
        }
        bool ready = _cri->isReady(name);
        _messenger->appendBool(ready);
        break;
    }
    case ISBGMREADY: {
        bool ready = _cri->isReady(_cri->_hdBGM->getName());
        _messenger->appendBool(ready);
        break;
    }
    case ISENVREADY: {
        bool ready = _cri->isReady(_cri->_hdENV->getName());
        _messenger->appendBool(ready);
        break;
    }
    case SNDFVOLUME:
        _cri.p->setSndfVolume(_messenger->getInt(0));
        break;
    case ONFREEZE:
        _cri.p->setFreezeAudible(0);
        break;
    case OFFREEZE:
        _cri.p->setFreezeAudible(1);
        break;
    case MAKEBINLIST:
        if (info->_dataType == 0) return 0;
        _messenger->sendGroup("STATICINFO", "GETINFOLIST");
        if (_messenger->getObjectCount() <= 0) return 0;
        infos = (beBaseInfoList *)_messenger->getObject(0);
        fileNames = info->_fnameList;
        allocator = AllocatorFor(this);
        {
            igSmartPointer<igStringRefList> banks(igStringRefList::_instantiateRefFromPool((igMemoryPool *)allocator));
            igSmartPointer<igStringObj> scratch(_system->_globalStrObj);
            for (fileIndex = 0; fileIndex < fileNames->getCount(); fileIndex++) {
                scratch->set(fileNames->get(fileIndex)->getName());
                scratch->keepFileExtension();
                scratch->removeSub(0, 1);
                if (strcmp(info->_dataType, scratch->getBuffer()) == 0) {
                    scratch->set(fileNames->get(fileIndex)->getName());
                    scratch->removePathFromFileName();
                    scratch->toLower();
                    known = false;
                    igStringRef bank(scratch->getBuffer());
                    for (knownIndex = 0; knownIndex < banks->_count; knownIndex++) {
                        if (strcmp(bank.p, banks->get(knownIndex).p) == 0) {
                            known = true;
                            break;
                        }
                    }
                    if (known == false) {
                        banks->append(bank);
                    }
                }
            }
            for (nameIndex = 0; nameIndex < banks->_count; nameIndex++) {
                bankName = banks->get(nameIndex).p;
                bankFound = false;
                for (infoIndex = 0; infoIndex < infos->getCount(); infoIndex++) {
                    beBaseInfoDataList *objects = infos->get(infoIndex)->_dataList;
                    for (objectIndex = 0; objectIndex < objects->getCount(); objectIndex++) {
                        object = objects->get(objectIndex);
                        if (strcmp(object->getName(), bankName) == 0) {
                            _cri->_lsBinObjs->append(object);
                            bankFound = true;
                            break;
                        }
                    }
                    if (bankFound) break;
                }
            }
        }
        _cri.p->startSfpTransfers();
        break;
    case ISDONETRANS: {
        bool done = _cri->isTransferDone();
        _messenger->appendBool(done);
        break;
    }
    case FREESFPDATA:
        if (_cri->_dataType == CRI_DATA_SFP) {
            _cri.p->freeSfpData(1);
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
