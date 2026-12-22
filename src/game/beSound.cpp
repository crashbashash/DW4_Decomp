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
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include <string.h>
#pragma push
#pragma readonly_strings on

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
#include "dw4/support/list-services.h"
extern "C" {

}

/* An IEEE single split into its magnitude and sign bit. */
struct FloatBits { unsigned mantissa : 31; unsigned sign : 1; };

static inline float Abs(float value) {
    ((FloatBits *)&value)->sign = 0;
    return value;
}

/* The text of a string object; an empty one has no buffer. */
static inline char *TextOf(igStringObj *string) {
    char *text = (char *)string->_buffer;
    if (text == 0) return g_stringObjEmptyText;
    return text;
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
    igStringObj *p;
    GlobalStrRef(igStringObj *o) : p(o) { if (p != 0) p->_refCount = p->_refCount + 1; }
    ~GlobalStrRef() { igObject::release(p); }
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
    beMessenger_RegisterReceiver((::beMessenger *)_messenger, (::beBaseInfoRam *)ram, "SOUND", 0, -1);
    beSoundInfo *info = (beSoundInfo *)ram->_parentInfo;
    _cri->_baseVolume = info->_baseVolume;
    beCri_SetSndfVolume((::beCri *)_cri.p, info->_sndfVolume);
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
        beMessenger_SendGroup((::beMessenger *)_messenger, "STATICINFO", "GETINFOLIST");
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) <= 0) break;
        infos = (Gap::Bec::beBaseInfoList *)beMessenger_GetObject((::beMessenger *)_messenger, 0);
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
        beCri_SetFx((::beCri *)_cri.p, "REVERB");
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
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beSound_GetMessageEnum(), (const char *)message->_message)) {
    case MESSAGE_STOP:
        if (beMessenger_GetLongCount((::beMessenger *)_messenger) == 0) return 0;
        beCri_StopByID((::beCri *)_cri.p, beMessenger_GetLong((::beMessenger *)_messenger, 0));
        break;
    case MESSAGE_PLAYatPAUSE:
        _cri->_pauseOnetime = 1;
    case MESSAGE_PLAY:
        if ((index = findData(ram, beMessenger_GetString((::beMessenger *)_messenger, 0))) == -1) return 0;
        data = (beSoundData *)info->_dataList->get(index);
        switch (data->_type) {
        case SOUND_BGM:
            if (_currentBGM != 0 && strcmp(data->getName(), _currentBGM.p) == 0) return 1;
            if (beCri_PlayStream((::beCri *)_cri.p, (::igObjectList *)info->_fnameList.get(), (::beSoundData *)data) == 0) {
                beMessenger_PrepareDelayedGroup((::beMessenger *)_messenger, "SOUND");
                beMessenger_AppendString((::beMessenger *)_messenger, data->getName());
                beMessenger_EnqueueSelected((::beMessenger *)_messenger, "PLAY", PLAY_RETRY_DELAY);
            } else {
                _currentBGM = data->getName();
            }
            break;
        case SOUND_ENV:
            if (beCri_PlayStream((::beCri *)_cri.p, (::igObjectList *)info->_fnameList.get(), (::beSoundData *)data) == 0) {
                beMessenger_PrepareDelayedGroup((::beMessenger *)_messenger, "SOUND");
                beMessenger_AppendString((::beMessenger *)_messenger, data->getName());
                beMessenger_EnqueueSelected((::beMessenger *)_messenger, "PLAY", PLAY_RETRY_DELAY);
            }
            break;
        default:
            now = _insight->_worldTime;
            for (int i = 0; i < _playSEs->getCount(); i++) {
                bePlaySE *playSE = _playSEs->get(i);
                if (playSE->_id == index && playSE->_time > now) {
                    beMessenger_AppendInt((::beMessenger *)_messenger, 0);
                    beMessenger_AppendLong((::beMessenger *)_messenger, 0);
                    return 1;
                }
            }
            handle = beCri_PlayEffect((::beCri *)_cri.p, (::igObjectList *)info->_fnameList.get(), (::beSoundData *)data);
            beMessenger_AppendInt((::beMessenger *)_messenger, data->_type);
            beMessenger_AppendLong((::beMessenger *)_messenger, handle);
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
        beCri_UnpauseByName((::beCri *)cri, beMessenger_GetString((::beMessenger *)_messenger, 0));
        break;
    case MESSAGE_VOLUMECTL:
        direction = (char *)(beMessenger_GetString((::beMessenger *)_messenger, 0));
        if (beMessenger_GetLongCount((::beMessenger *)_messenger) > 0) {
            if (strcmp(direction, "UP") == 0) {
                cri = _cri;
                beCri_FadeByID((::beCri *)cri, beMessenger_GetLong((::beMessenger *)_messenger, 0), 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
            } else if (strcmp(direction, "DOWN") == 0) {
                cri = _cri;
                beCri_FadeByID((::beCri *)cri, beMessenger_GetLong((::beMessenger *)_messenger, 0), 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
            }
            break;
        }
        if (beMessenger_GetStringCount((::beMessenger *)_messenger) <= 1) break;
        name = (char *)(beMessenger_GetString((::beMessenger *)_messenger, 1));
        if (strcmp(direction, "UP") == 0) {
            beCri_FadeByName((::beCri *)_cri.p, name, 0.0f, 1.0f, VOLUMECTL_FADE_FRAMES);
        } else if (strcmp(direction, "DOWN") == 0) {
            beCri_FadeByName((::beCri *)_cri.p, name, 1.0f, 0.0f, VOLUMECTL_FADE_FRAMES);
        }
        if (_currentBGM != 0 && strcmp(name, _currentBGM.p) == 0) {
            _currentBGM = (const char *)0;
        }
        break;
    case MESSAGE_VOLUMECTL2:
        if (beMessenger_GetStringCount((::beMessenger *)_messenger) <= 0) return 0;
        if (beMessenger_GetFloatCount((::beMessenger *)_messenger) < 3) return 0;
        name = (char *)(beMessenger_GetString((::beMessenger *)_messenger, 0));
        from = beMessenger_GetFloat((::beMessenger *)_messenger, 0);
        to = beMessenger_GetFloat((::beMessenger *)_messenger, 1);
        frames = beMessenger_GetFloat((::beMessenger *)_messenger, 2);
        span = Abs(from - to); /* retail computes the size of the change and never uses it */
        beCri_FadeByName((::beCri *)_cri.p, name, from, to, frames);
        break;
    case MESSAGE_BGMSTOP:
        beCri_StopGroup((::beCri *)_cri.p, CRI_GROUP_BGM);
        _currentBGM = (const char *)0;
        break;
    case MESSAGE_ENVSTOP:
        beCri_StopGroup((::beCri *)_cri.p, CRI_GROUP_ENV);
        break;
    case MESSAGE_SESTOP:
        beCri_StopGroup((::beCri *)_cri.p, CRI_GROUP_EFFECTS);
        break;
    case MESSAGE_FXCTL:
        beCri_SetFx((::beCri *)_cri.p, beMessenger_GetString((::beMessenger *)_messenger, 0));
        break;
    case MESSAGE_GETWORDLIST:
        dataList = info->_dataList;
        dataCount = dataList->getCount();
        for (dataIndex = 0; dataIndex < dataCount; dataIndex++) {
            beMessenger_AppendString((::beMessenger *)_messenger, dataList->get(dataIndex)->getName());
        }
        break;
    case MESSAGE_ISREADY:
    case MESSAGE_ISALLREADY:
        if (beMessenger_GetStringCount((::beMessenger *)_messenger) <= 0) {
            name = "ALL";
        } else {
            name = (char *)(beMessenger_GetString((::beMessenger *)_messenger, 0));
        }
        /* matching construct: retail widens the one-byte answer (andi) before passing it on */
        beMessenger_AppendBool((::beMessenger *)_messenger, (int)beCri_IsReady((::beCri *)_cri.p, name));
        break;
    case MESSAGE_ISBGMREADY:
        beMessenger_AppendBool((::beMessenger *)_messenger, (int)beCri_IsReady((::beCri *)_cri.p, HandleName((int)_cri->_hdBGM.p)));
        break;
    case MESSAGE_ISENVREADY:
        beMessenger_AppendBool((::beMessenger *)_messenger, (int)beCri_IsReady((::beCri *)_cri.p, HandleName((int)_cri->_hdENV.p)));
        break;
    case MESSAGE_SNDFVOLUME:
        beCri_SetSndfVolume((::beCri *)_cri.p, beMessenger_GetInt((::beMessenger *)_messenger, 0));
        break;
    case MESSAGE_ONFREEZE:
        beCri_SetFreezeAudible((::beCri *)_cri.p, 0);
        break;
    case MESSAGE_OFFREEZE:
        beCri_SetFreezeAudible((::beCri *)_cri.p, 1);
        break;
    case MESSAGE_MAKEBINLIST:
        if (info->_dataType == 0) return 0;
        beMessenger_SendGroup((::beMessenger *)_messenger, "STATICINFO", "GETINFOLIST");
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) <= 0) return 0;
        infos = (Gap::Bec::beBaseInfoList *)beMessenger_GetObject((::beMessenger *)_messenger, 0);
        fileNames = info->_fnameList;
        allocator = AllocatorFor(this);
        {
            NameListRef banks((::igStringRefList *)igStringRefList::_instantiateFromPool((igMemoryPoolView *)allocator));
            GlobalStrRef scratch((igStringObj *)_system->_globalStrObj);
            for (fileIndex = 0; fileIndex < fileNames->getCount(); fileIndex++) {
                igStringObj_Set(scratch.p, fileNames->get(fileIndex)->getName());
                igStringObj_KeepExtension(scratch.p);
                igStringObj_Erase(scratch.p, 0, 1);
                const char *dataType = info->_dataType.p;
                if (strcmp(dataType, TextOf(scratch.p)) == 0) {
                    igStringObj_Set(scratch.p, fileNames->get(fileIndex)->getName());
                    igStringObj_StripDirectory(scratch.p);
                    igStringObj_ToLower(scratch.p);
                    known = false;
                    igStringRef bank(TextOf(scratch.p));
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
        beCri_StartSfpTransfers((::beCri *)_cri.p);
        break;
    case MESSAGE_ISDONETRANS:
        beMessenger_AppendBool((::beMessenger *)_messenger, (int)beCri_IsTransferDone((::beCri *)_cri.p));
        break;
    case MESSAGE_FREESFPDATA:
        if (_cri->_dataType == CRI_DATA_SFP) {
            beCri_FreeSfpData((::beCri *)_cri.p, 1);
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

#pragma pop
