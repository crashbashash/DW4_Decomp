#include "dw4/game/beSvConnectCheck.h"
#include "dw4/game/beSvDeliver.h"
#include "dw4/game/beSvEndApi.h"
#include "dw4/game/beSvFileFindApi.h"
#include "dw4/game/beSvFileMakeApi.h"
#include "dw4/game/beSvFormatApi.h"
#include "dw4/game/beSvGetFreeSizeApi.h"
#include "dw4/game/beSvPlatDataPS2.h"
#include "dw4/game/beSvPs2McImage128k.h"
#include "dw4/game/beSvReadMediaApi.h"
#include "dw4/game/beSvStartApi.h"
#include "dw4/game/beSvUseCheckApi.h"
#include "dw4/game/beSvWriteMediaApi.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>
#include "dw4/sony/libmc.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/sony/libmtap.h"
#include "dw4/game/beMemoryPool.h"

/* libmc request numbers: sceMcSync reports the number of the request that finished. */
enum SceMcFuncNo {
    SCE_MC_FUNC_GET_INFO = 1,
    SCE_MC_FUNC_OPEN = 2,
    SCE_MC_FUNC_CLOSE = 3,
    SCE_MC_FUNC_SEEK = 4,
    SCE_MC_FUNC_READ = 5,
    SCE_MC_FUNC_WRITE = 6,
    SCE_MC_FUNC_FLUSH = 10,
    SCE_MC_FUNC_MKDIR = 11,
    SCE_MC_FUNC_GET_DIR = 13,
    SCE_MC_FUNC_DELETE = 15,
    SCE_MC_FUNC_FORMAT = 16
};

/* What a finished libmc request answers when it failed. */
enum SceMcResult {
    SCE_MC_RES_CHANGED_CARD = -1,
    SCE_MC_RES_NO_FORMAT = -2,
    SCE_MC_RES_FULL_DEVICE = -3,
    SCE_MC_RES_NO_ENTRY = -4,
    SCE_MC_RES_DENIED = -5,
    SCE_MC_RES_NOT_EMPTY = -6,
    SCE_MC_RES_TOO_MANY_OPEN = -7,
    SCE_MC_RES_FAILED_REPLACE = -8
};

/* The modes sceMcOpen takes, and the kind of card sceMcGetInfo tells. */
enum { SCE_MC_READ = 1, SCE_MC_READ_WRITE = 3, SCE_MC_CREATE_WRITE = 0x202 };
enum SceMcCardType { SCE_MC_TYPE_NONE = 0, SCE_MC_TYPE_PS1 = 1, SCE_MC_TYPE_PS2 = 2, SCE_MC_TYPE_PDA = 3 };
/* What it tells of the card's format, and how sceMcSync is asked: it waits for the request's end or only looks. */
enum { SCE_MC_UNFORMATTED = 0, SCE_MC_FORMATTED = 1 };
enum { SCE_MC_SYNC_WAIT = 0, SCE_MC_SYNC_LOOK = 1 };

/* What an unformatted card will have free: its bytes, and a number of files that is never the limit. */
enum { UNFORMATTED_FREE = 0x04E00000, FREE_FILES = 128 };
enum { DIR_ENTRIES = 7 };

/* Request state per libmc request number: 1 while issued, 2 once beSvConnectCheck::poll() stores its
 * result. */
enum { SV_MC_REQUEST_ISSUED = 1, SV_MC_REQUEST_DONE = 2 };

/* The cards that can be in the console: one in each port, or four on a multitap in port 1 and one in port 2. Port 2 is libmtap's number for the
 * memory-card side of port 1. A change is believed when it has been seen this many times running. */
enum { CARDS_WITHOUT_MULTITAP = 2, CARDS_WITH_MULTITAP = 5, CARD_PLACES = 8 };
enum { CARD_MULTITAP_PORT = 2, MULTITAP_POLLS = 3 };
/* g_svMultitapState, and g_svMultitapChanged besides 0. */
enum { MULTITAP_THERE = 1, MULTITAP_GONE = -1 };
/* The request numbers that are watched lie below this. */
enum { REQUEST_NUMBERS = 22 };
/* The save stands twice in its file. */
enum { SAVE_COPIES = 2 };

/* beSaveApi::_st0 of a request that is only one call of the library: it is prepared, sent, and its result waited for. */
enum CallPhase { CALL_PREPARE = 0, CALL_SEND = 1, CALL_WAIT = 2 };

struct CardSlot { int port; int slot; };

static bool g_svCardBusy;
static int g_svMcRequestState[24];
static int g_svMcRequestResult[24];
static bool g_svConnectCheckPending;
static beSvPlatDataPS2 *g_svPlatformData[1];
static CardSlot g_svCardSlots[CARD_PLACES] = {{0, 0}, {1, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 1}, {1, 2}, {1, 3}};
static int g_svSaveFd[1];
static int g_svConnectMax[1] = {CARDS_WITHOUT_MULTITAP};
static int g_svSaveVersion[1];
static signed char g_svMultitapState = -1;
static bool g_svMcModulesLoaded;
static char g_svMultitapChanged;
static int g_svSlotPresent[CARD_PLACES];
static int g_svMultitapPollCount[1];
static int g_svMultitapPollSuspended[1];
static sceMcTblGetDir g_svDirEntries[DIR_ENTRIES] __attribute__((aligned(64)));

namespace Gap {
namespace Bec {

void beSaveDataDeliver::allocateData(int size) {
    _size = size;
    _data = (char *)Gap::Core::igMemory::igMallocFromPool(size, userPool(this));
}

void beSaveDataDeliver::freeData() {
    if (_data != 0) {
        Gap::Core::igMemory::igFreeToPool(_data, userPool(this));
    }
    _data = 0;
    _size = 0;
}

void beSaveMemoryObj::allocate(int size, int alignment) {
    if (alignment == 0) {
        _mem = (char *)Gap::Core::igMemory::igMallocFromPool(size, userPool(this));
    } else {
        _mem = (char *)Gap::Core::igMemory::igMallocAlignedFromPool(size, alignment & 0xFFFF, userPool(this));
    }
    memset(_mem, 0, size);
}

void beSaveMemoryObj::free() {
    if (_mem != 0) {
        Gap::Core::igMemory::igFreeToPool(_mem, userPool(this));
    }
    _mem = 0;
}

void beSaveMemoryObj::userRelease() {
    free();
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

/* Puts a request at its first step and takes the card. */
static inline void begin(beSaveApi *request)
{
    request->_st0 = 0;
    request->firstStep();
    g_svCardBusy = true;
    request->_retryCount = 0;
}

/* Runs when a request has been made. It asks how many objects of its class there are and makes nothing of the answer: the
 * engine's shaders find their first and last object with the same question, to make and drop what all of them share
 * (igEnvironmentMapShader2), and here nothing is shared that way. The requests at the end of this file do the same. */
inline void beSaveApi::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

/* Sums the words that follow the leading checksum word. */
int beSaveApi::checksum(int *data, int size) {
    int sum = 0;
    size = size - sizeof(int);
    int count = size / sizeof(int);
    data++;
    for (int i = 0; i < count; i++) {
        sum += *data++;
    }
    return sum;
}

/* Starts a save: builds the save image in a new beSaveMemoryObj of the platform's data size: the checksum word,
 * the save version, then the game data. */
void beSvFileMakeApi::start(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    g_svPlatformData[0] = platform;
    _connect = deliver->_targetConnect;
    _isEnd = false;
    _result = APIRES_BUSY;
    _saveWork = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
    _saveWork->allocate(platform->_dataSize, 0);
    int *image = (int *)_saveWork->_mem;
    int *field = image;
    field++;
    *field++ = g_svSaveVersion[0];
    beSaveDataDeliver *gameData = deliver->_gameData;
    memcpy(field, gameData->_data, gameData->_size);
    image[0] = checksum(image, platform->_dataSize);
    _imagePass = 0;
    g_svCardBusy = true;
}

/* Counts a failed request; true while it may be tried again. */
static inline bool shouldRetry(beSaveApi *request)
{
    request->_retryCount++;
    return request->mayRetry();
}

static inline beSvPs2McImage128k *platformImage(beSvPlatDataPS2 *platform, int index) {
    return ((beSvPs2McImage128k **)platform->_image->_data)[index];
}

/* Steps to the next icon file; false once every icon has been written. */
static inline int moreIcons(beSvFileMakeApi *self, int count) {
    int next = ++self->_fileIndex;
    return next < count;
}

enum MakePhase {
    MAKE_FOLDER = 0,
    MAKE_FIRST_ICON,
    MAKE_ICON_OPEN,
    MAKE_ICON_WRITE,
    MAKE_ICON_CLOSE,
    MAKE_SAVE_OPEN,
    MAKE_SAVE_WRITE,
    MAKE_SAVE_CLOSE,
    MAKE_ICONSYS_OPEN,
    MAKE_ICONSYS_BUILD,
    MAKE_ICONSYS_WRITE,
    MAKE_ICONSYS_CLOSE,
    MAKE_CONFIRM
};

/* Makes a new save on the card, polled once per frame. _st0 is the phase, _st1 the step in it, _st2 the sub-step of a step
 * that sends a request and waits for its result. A request is retried up to three times; after that the save fails. What an
 * earlier save left in the folder is deleted first; at the end the folder is listed to confirm the save. */
bool beSvFileMakeApi::update() {
    int i;
    int mcResult;

    if (_isEnd) {
        return true;
    }
    if (g_svConnectCheckPending == true) {
        return false;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case MAKE_FOLDER:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s", (const char *)platform->_dirName);
                if (sceMcMkdir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_MKDIR] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_MKDIR] == SV_MC_REQUEST_ISSUED) {
                    return false;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_MKDIR];
                if (mcResult >= 0) {
                    _retryCount = 0;
                    nextPhase();
                } else {
                    if (shouldRetry(this) == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case SCE_MC_RES_NO_ENTRY:
                            nextStep();
                            break;
                        case SCE_MC_RES_NO_FORMAT:
                        case SCE_MC_RES_FULL_DEVICE:
                        case SCE_MC_RES_DENIED:
                            finish(APIRES_NG);
                            break;
                        default:
                            finish(APIRES_CONNECT_NOT);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 2:
            _retryCount = 0;
            nextStep();
            break;
        case 3:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s/*", (const char *)platform->_dirName);
                if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, DIR_ENTRIES, g_svDirEntries) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                    return false;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
                if (mcResult >= 0) {
                    _entryCount = mcResult;
                    if (_entryCount > 2) {    /* more than "." and ".." */
                        nextStep();
                    } else {
                        nextPhase();
                    }
                } else {
                    if (shouldRetry(this) == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case SCE_MC_RES_NO_FORMAT:
                        case SCE_MC_RES_NO_ENTRY:
                        case SCE_MC_RES_DENIED:
                        case SCE_MC_RES_NOT_EMPTY:
                            finish(APIRES_NG);
                            break;
                        default:
                            finish(APIRES_CONNECT_NOT);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 4:
            _fileIndex = 2;
            nextStep();
            /* fall through */
        case 5:
            _retryCount = 0;
            nextStep();
            break;
        case 6:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, g_svDirEntries[_fileIndex].EntryName);
                if (sceMcDelete(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_DELETE] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_DELETE] == SV_MC_REQUEST_ISSUED) {
                    return false;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_DELETE];
                if (mcResult >= 0) {
                    if (++_fileIndex < _entryCount) {
                        _st1 = getStep() - 1;
                        _st3 = 0;
                        _st2 = 0;
                    } else {
                        _st0 = MAKE_FIRST_ICON;
                        firstStep();
                    }
                } else {
                    if (shouldRetry(this) == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case 0:
                        case SCE_MC_RES_NO_FORMAT:
                        case SCE_MC_RES_NO_ENTRY:
                        case SCE_MC_RES_DENIED:
                        case SCE_MC_RES_NOT_EMPTY:
                            finish(APIRES_NG);
                            break;
                        default:
                            finish(APIRES_CONNECT_NOT);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        }
        break;
    case MAKE_FIRST_ICON:
        _fileIndex = 0;
        nextPhase();
        /* fall through */
    case MAKE_ICON_OPEN:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            const char *name;
            switch (_fileIndex) {
            default:
                name = platform->_fnameIcon0;
                break;
            case 1:
                name = platform->_fnameIcon1;
                break;
            case 2:
                name = platform->_fnameIcon2;
                break;
            }
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, name);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, SCE_MC_CREATE_WRITE) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
                _retryCount = 0;
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_ICON_WRITE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], platformImage(platform, _fileIndex)->_data, platformImage(platform, _fileIndex)->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_ICON_CLOSE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                if (!moreIcons(this, platform->_iconCount)) {
                    nextPhase();
                } else {
                    _st0 = MAKE_ICON_OPEN;
                    firstStep();
                }
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case 0:
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_SAVE_OPEN:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, SCE_MC_CREATE_WRITE) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_SAVE_WRITE:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0:
                _retryCount = 0;
                nextSubStep();
                break;
            case 1:
                if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_imagePass], 0) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            case 2:
                if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                    return false;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
                if (mcResult >= 0) {
                    nextStep();
                } else {
                    if (shouldRetry(this) == true) {
                        setSubStep(1);
                    } else {
                        switch (mcResult) {
                        case SCE_MC_RES_NO_FORMAT:
                        case SCE_MC_RES_NO_ENTRY:
                        case SCE_MC_RES_DENIED:
                            finish(APIRES_NG);
                            break;
                        default:
                            finish(APIRES_CONNECT_NOT);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 1:
            switch (_st2) {
            case 0:
                _retryCount = 0;
                nextSubStep();
                break;
            case 1:
                if (sceMcWrite(g_svSaveFd[0], _saveWork->_mem, platform->_dataSize) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            case 2:
                if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                    return false;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
                if (mcResult >= 0) {
                    if (_imagePass == 0) {
                        _imagePass = 1;
                        _st1 = 0;
                        _st3 = 0;
                        _st2 = 0;
                    } else {
                        nextPhase();
                    }
                } else {
                    if (shouldRetry(this) == true) {
                        setSubStep(1);
                    } else {
                        switch (mcResult) {
                        case SCE_MC_RES_NO_FORMAT:
                        case SCE_MC_RES_NO_ENTRY:
                        case SCE_MC_RES_DENIED:
                        case SCE_MC_RES_FAILED_REPLACE:
                            finish(APIRES_NG);
                            break;
                        default:
                            finish(APIRES_CONNECT_NOT);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        }
        break;
    case MAKE_SAVE_CLOSE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_ICONSYS_OPEN:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/icon.sys", (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, SCE_MC_CREATE_WRITE) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_ICONSYS_BUILD:
        _iconSys.Head[0] = 'P';
        _iconSys.Head[1] = 'S';
        _iconSys.Head[2] = '2';
        _iconSys.Head[3] = 'D';
        _iconSys.Reserv1 = 0;
        _iconSys.OffsLF = platform->_offsLF;
        _iconSys.Reserv2 = 0;
        _iconSys.TransRate = platform->_transRate;
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[0][i] = platform->_bgColor0[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[1][i] = platform->_bgColor1[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[2][i] = platform->_bgColor2[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[3][i] = platform->_bgColor3[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[0][i] = platform->_lightDir0[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[1][i] = platform->_lightDir1[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[2][i] = platform->_lightDir2[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[0][i] = platform->_lightColor0[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[1][i] = platform->_lightColor1[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[2][i] = platform->_lightColor2[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.Ambient[i] = platform->_ambient[i];
        }
        strcpy(_iconSys.TitleName, platform->_title);
        strcpy(_iconSys.FnameView, platform->_fnameIcon0);
        strcpy(_iconSys.FnameCopy, platform->_fnameIcon1);
        strcpy(_iconSys.FnameDel, platform->_fnameIcon2);
        memset(_iconSys.Reserve3, 0, sizeof(_iconSys.Reserve3));
        nextPhase();
        /* fall through */
    case MAKE_ICONSYS_WRITE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], &_iconSys, sizeof(sceMcIconSys)) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                char buffer[256];
                /* Shift-JIS "Icon Sys he no kakikomi %d baito": "wrote %d bytes to icon.sys" */
                sprintf(buffer, "Icon Sys \x82\xd6\x82\xcc\x8f\x91\x82\xab\x8d\x9e\x82\xdd %d \x83o\x83" "C\x83g\n", mcResult);
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_ICONSYS_CLOSE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case MAKE_CONFIRM:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/*", (const char *)platform->_dirName);
            if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, DIR_ENTRIES, g_svDirEntries) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
            if (mcResult >= 0) {
                finish(APIRES_OK);
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_NOT_EMPTY:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    if (_isEnd) {
        _saveWork->free();
        g_svCardBusy = false;
    }
    return _isEnd;
}

void beSvFileMakeApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

void beSvFileFindApi::start(beSvDeliver *deliver) {

    int target = deliver->_targetConnect;
    if (target == -1) {
        _connect = 0;
        _isConAllChk = 1;
    } else {
        _connect = target;
        _isConAllChk = 0;
    }
    _isEnd = false;
    _result = APIRES_BUSY;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    begin(this);
}

/* The search: _st0, _st1 of a listing, and _stage, the file that is looked for. The icons between the first and the save are only there when
 * the save has three. */
enum FindPhase { FIND_BEGIN = 0, FIND_LIST = 1 };
enum ListStep { LIST_PREPARE = 0, LIST_SEND = 1, LIST_WAIT = 2 };
enum FindFile { FIND_ICON_SYS = 0, FIND_ICON0 = 1, FIND_ICON1 = 2, FIND_ICON2 = 3, FIND_SAVE = 4 };
enum { THREE_ICONS = 3 };

/* Looks for the save on the card in slot _connect: lists the save directory and checks that icon.sys,
 * the icon files and the save file are all in it, one listing per file (_stage). A listing that fails
 * three times ends the search with APIRES_NO_DATA for the codes below, or APIRES_CONNECT_NOT otherwise; a
 * missing file is APIRES_NO_DATA, the save file present is APIRES_OK. When every card is being
 * searched (_isConAllChk) a miss restarts the search on the next slot (of two, or five with a multitap). */
bool beSvFileFindApi::update() {
    char path[256];
    beSvPlatDataPS2 *platform;
    int mcResult;
    bool found;

    if (_isEnd) {
        return true;
    }
    if (g_svConnectCheckPending == true) {
        return false;
    }
    platform = g_svPlatformData[0];
    switch (getPhase()) {
    case FIND_BEGIN:
        _stage = FIND_ICON_SYS;
        nextPhase();
        /* fall through */
    case FIND_LIST:
        switch (_st1) {
        case LIST_PREPARE:
            _retryCount = 0;
            nextStep();
            break;
        case LIST_SEND:
            switch (_stage) {
            default:
                sprintf(path, "/%s/icon.sys", (const char *)platform->_dirName);
                break;
            case FIND_ICON0:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon0);
                break;
            case FIND_ICON1:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon1);
                break;
            case FIND_ICON2:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon2);
                break;
            case FIND_SAVE:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
                break;
            }
            if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, DIR_ENTRIES, g_svDirEntries) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case LIST_WAIT:
            if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
            if (mcResult >= 0) {
                if (mcResult <= DIR_ENTRIES) {
                    found = 0;
                    for (int i = 0; i < mcResult; i++) {
                        switch (_stage) {
                        case FIND_ICON_SYS:
                            if (strcmp("icon.sys", (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = FIND_ICON0;
                                setStep(LIST_SEND);
                                found = 1;
                            }
                            break;
                        case FIND_ICON0:
                            if (strcmp(platform->_fnameIcon0, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                if (platform->_iconCount >= THREE_ICONS) {
                                    _stage = FIND_ICON1;
                                    setStep(LIST_SEND);
                                } else {
                                    _stage = FIND_SAVE;
                                    setStep(LIST_SEND);
                                }
                                found = 1;
                            }
                            break;
                        case FIND_ICON1:
                            if (strcmp(platform->_fnameIcon1, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = FIND_ICON2;
                                found = 1;
                                setStep(LIST_SEND);
                            }
                            break;
                        case FIND_ICON2:
                            if (strcmp(platform->_fnameIcon2, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = FIND_SAVE;
                                found = 1;
                                setStep(LIST_SEND);
                            }
                            break;
                        case FIND_SAVE:
                            if (strcmp(platform->_dirName, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _result = APIRES_OK;
                                found = 1;
                                _isEnd = true;
                            }
                            break;
                        }
                    }
                    if (!found) {
                        finish(APIRES_NO_DATA);
                    }
                }
            } else {
                if (shouldRetry(this) == true) {
                    setStep(LIST_SEND);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NOT_EMPTY:
                    case SCE_MC_RES_NO_ENTRY:
                        finish(APIRES_NO_DATA);
                        break;
                    case SCE_MC_RES_DENIED:
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    if (_isConAllChk && _isEnd && _result != APIRES_OK) {
        int connectMax = g_svMultitapState == 1 ? 5 : 2;
        _connect++;
        if (_connect < connectMax) {
            _isEnd = false;
            _result = APIRES_BUSY;
            _st0 = 0;
            firstStep();
        }
    }
    if (_isEnd) {
        g_svCardBusy = false;
    }
    return _isEnd;
}

void beSvFileFindApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

void beSvFormatApi::start(beSvDeliver *deliver) {
    _isEnd = false;
    _connect = deliver->_targetConnect;
    _result = APIRES_BUSY;
    begin(this);
}

bool beSvFormatApi::update() {
    int slot;
    int mcResult;
    if (_isEnd) return true;
    if (g_svConnectCheckPending == true) return false;
    switch (_st0) {
    case CALL_PREPARE:
        _retryCount = 0;
        nextPhase();
        break;
    case CALL_SEND:
        slot = _connect;
        if (sceMcFormat(g_svCardSlots[slot].port, g_svCardSlots[slot].slot) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_FORMAT] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case CALL_WAIT:
        if (g_svMcRequestState[SCE_MC_FUNC_FORMAT] == SV_MC_REQUEST_ISSUED) return false;
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_FORMAT];
        if (mcResult >= 0) {
            _isEnd = true;
            _result = APIRES_OK;
        } else {
            if (shouldRetry(this) == true) {
                _st0 = CALL_SEND;
                firstStep();
            } else {
                switch (mcResult) {
                case SCE_MC_RES_DENIED:
                    finish(APIRES_CONNECT_NOT);
                    break;
                default:
                    finish(APIRES_CONNECT_NOT);
                    break;
                }
            }
        }
        break;
    default:
        break;
    }
    if (_isEnd) g_svCardBusy = false;
    return _isEnd;
}

void beSvFormatApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

void beSvUseCheckApi::start(beSvDeliver *deliver) {
    _connect = deliver->_targetConnect;
    _isEnd = false;
    _result = APIRES_BUSY;
    begin(this);
}

bool beSvUseCheckApi::update() {
    int slot;
    int mcResult;
    if (_isEnd) return true;
    if (g_svConnectCheckPending == true) return false;
    switch (_st0) {
    case CALL_PREPARE:
        _retryCount = 0;
        nextPhase();
        break;
    case CALL_SEND:
        slot = _connect;
        if (sceMcGetInfo(g_svCardSlots[slot].port, g_svCardSlots[slot].slot, &_cardType, 0, &_format) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_GET_INFO] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case CALL_WAIT:
        if (g_svMcRequestState[SCE_MC_FUNC_GET_INFO] == SV_MC_REQUEST_ISSUED) return false;
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_INFO];
        if (mcResult >= 0) {
            switch (_cardType) {
            case SCE_MC_TYPE_PS2:
                if (_format == SCE_MC_FORMATTED) {
                    _result = APIRES_OK;
                } else {
                    _result = APIRES_NEED_FORMAT;
                }
                break;
            case SCE_MC_TYPE_NONE:
            case SCE_MC_TYPE_PS1:
            case SCE_MC_TYPE_PDA:
                _result = APIRES_CONNECT_NOT;
                break;
            }
            _isEnd = true;
        } else {
            if (shouldRetry(this) == true) {
                _st0 = CALL_SEND;
                firstStep();
            } else {
                switch (mcResult) {
                case SCE_MC_RES_DENIED:
                    _result = APIRES_NOT_USE;
                    break;
                case SCE_MC_RES_CHANGED_CARD:
                case SCE_MC_RES_NO_FORMAT:
                default:
                    _result = APIRES_CONNECT_NOT;
                    break;
                }
                _isEnd = true;
            }
        }
        break;
    default:
        break;
    }
    if (_isEnd) g_svCardBusy = false;
    return _isEnd;
}

void beSvUseCheckApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

/* Starts a read: keeps the game data to fill and queues two save-sized buffers for the passes. */
void beSvReadMediaApi::start(beSvDeliver *deliver) {

    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _connect = deliver->_targetConnect;
    _lodeData = deliver->_gameData;
    _gameData = deliver->_gameData;
    _isEnd = false;
    _result = APIRES_BUSY;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    for (int i = 0; i < 2; i++) {
        igSmartPointer<beSaveMemoryObj> buffer = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
        buffer->allocate(platform->_dataSize, 0);
        _loadWorkList->append(buffer);
    }
    begin(this);
}

static inline beSaveMemoryObj *loadBuffer(beSvReadMediaApi *self, int index) {
    return (beSaveMemoryObj *)self->_loadWorkList->get(index);
}

enum ReadPhase {
    READ_OPEN = 0,
    READ_FIRST_COPY,
    READ_SEEK,
    READ_COPY,
    READ_CLOSE,
    READ_CHECK
};

/* Reads both copies of the save and hands the first one whose checksum is right to the game. A request is retried up to three
 * times. */
bool beSvReadMediaApi::update() {
    char path[256];
    int mcResult;

    if (_isEnd) {
        return true;
    }
    if (g_svConnectCheckPending == true) {
        return false;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case READ_OPEN:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, SCE_MC_READ) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NO_DATA);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case READ_FIRST_COPY:
        _readPass = 0;
        nextPhase();
        /* fall through */
    case READ_SEEK:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_readPass], 0) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case READ_COPY:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcRead(g_svSaveFd[0], loadBuffer(this, _readPass)->_mem, platform->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_READ] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_READ] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_READ];
            if (mcResult >= 0) {
                if (_readPass == 0) {
                    _readPass = 1;
                    _st0 = READ_SEEK;
                    firstStep();
                } else {
                    nextPhase();
                }
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case READ_CLOSE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case READ_CHECK: { /* the sums are calculated once more at the end, and not used */
        int stored;
        int i;
        int *image;
        bool intact;
        beSaveDataDeliver *gameData;
        int j;
        intact = false;
        for (i = 0; i < SAVE_COPIES; i++) {
            int actual;
            image = (int *)loadBuffer(this, i)->_mem;
            stored = image[0];
            image[1] = g_svSaveVersion[0];
            actual = checksum(image, platform->_dataSize);
            if (actual == stored) {
                gameData = _gameData;
                image++;    /* past the checksum */
                image++;    /* past the save version */
                memcpy(gameData->_data, image, gameData->_size);
                _result = APIRES_OK;
                intact = true;
                break;
            }
        }
        for (j = 0; j < SAVE_COPIES; j++) {
            checksum((int *)loadBuffer(this, j)->_mem, platform->_dataSize);
        }
        if (!intact) {
            _result = APIRES_BREAK_SDT;
        }
        _isEnd = true;
        break;
    }
    }
    if (_isEnd) {
        int i;
        for (i = 0; i < SAVE_COPIES; i++) {
            loadBuffer(this, i)->free();
        }
        g_svCardBusy = false;
    }
    return _isEnd;
}

void beSvReadMediaApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

/* Starts a write: builds the save image like beSvFileMakeApi::start(), in a 32-byte aligned buffer, and
 * resets the passes. */
void beSvWriteMediaApi::start(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _connect = deliver->_targetConnect;
    _isEnd = false;
    _result = APIRES_BUSY;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _imagePass = 0;
    _saveWork = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
    _saveWork->allocate(platform->_dataSize, 32);
    int *image = (int *)_saveWork->_mem;
    int *field = image;
    field++;
    *field++ = g_svSaveVersion[0];
    beSaveDataDeliver *gameData = deliver->_gameData;
    memcpy(field, gameData->_data, gameData->_size);
    image[0] = checksum(image, platform->_dataSize);
    begin(this);
}

enum WritePhase {
    WRITE_OPEN = 0,
    WRITE_FIRST_COPY,
    WRITE_SEEK,
    WRITE_COPY,
    WRITE_CLOSE,
    WRITE_DONE
};

/* Writes the save's image into both copies of the file. Each phase clears the retry counter, issues its request and polls it; a
 * request is retried up to three times. */
bool beSvWriteMediaApi::update()
{
    char path[256];
    int mcResult;

    if (_isEnd) {
        return true;
    }
    if (g_svConnectCheckPending == true) {
        return false;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case WRITE_OPEN:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, SCE_MC_READ_WRITE) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_FULL_DEVICE:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_TOO_MANY_OPEN:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case WRITE_FIRST_COPY:
        _imagePass = 0;
        nextPhase();
        /* fall through */
    case WRITE_SEEK:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_imagePass], 0) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case WRITE_COPY:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], _saveWork->_mem, platform->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                nextStep();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        case 3:
            _retryCount = 0;
            nextStep();
            break;
        case 4:
            if (sceMcFlush(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_FLUSH] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 5:
            if (g_svMcRequestState[SCE_MC_FUNC_FLUSH] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_FLUSH];
            if (mcResult >= 0) {
                if (_imagePass == 0) {
                    _imagePass = 1;
                    _st0--;
                    firstStep();
                } else {
                    nextPhase();
                }
            } else {
                if (shouldRetry(this) == true) {
                    /* A bug of the original: 1 is the write, not the flush (4), and it goes on behind the copy just written. */
                    setStep(1);
                } else switch (mcResult) {
                case SCE_MC_RES_NO_FORMAT:
                    finish(APIRES_NG);
                    break;
                default:
                    finish(APIRES_CONNECT_NOT);
                    break;
                }
            }
            break;
        }
        break;
    case WRITE_CLOSE:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return false;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                _isEnd = true;
                _result = APIRES_OK;
                nextPhase();
            } else {
                if (shouldRetry(this) == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case SCE_MC_RES_NO_FORMAT:
                    case SCE_MC_RES_NO_ENTRY:
                    case SCE_MC_RES_DENIED:
                    case SCE_MC_RES_FAILED_REPLACE:
                        finish(APIRES_NG);
                        break;
                    default:
                        finish(APIRES_CONNECT_NOT);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case WRITE_DONE:
        break;
    }
    if (_isEnd) {
        _saveWork->free();
        g_svCardBusy = false;
    }
    return _isEnd;
}

void beSvWriteMediaApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

void beSvGetFreeSizeApi::start(beSvDeliver *deliver) {
    _connect = deliver->_targetConnect;
    _isEnd = false;
    _result = APIRES_BUSY;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    begin(this);
}

bool beSvGetFreeSizeApi::update() {
    int slot;
    int mcResult;

    if (_isEnd) {
        return true;
    }
    if (g_svConnectCheckPending == true) {
        return false;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (_st0) {
    case CALL_PREPARE:
        _retryCount = 0;
        nextPhase();
        break;
    case CALL_SEND:
        slot = _connect;
        if (sceMcGetInfo(g_svCardSlots[slot].port, g_svCardSlots[slot].slot, &_cardType, &_freeKb, &_format) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_GET_INFO] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case CALL_WAIT:
        if (g_svMcRequestState[SCE_MC_FUNC_GET_INFO] == SV_MC_REQUEST_ISSUED) {
            return false;
        }
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_INFO];
        if (mcResult >= 0) {
            switch (_cardType) {
            case SCE_MC_TYPE_PS2:
                _result = APIRES_OK;
                _fileCapa = FREE_FILES;
                _isEnd = true;
                switch (_format) {
                case SCE_MC_UNFORMATTED:
                    _memCapa = UNFORMATTED_FREE;
                    break;
                case SCE_MC_FORMATTED:
                    _memCapa = _freeKb * 1024;
                    break;
                }
                if (platform->_memNeed <= (unsigned int)_memCapa) {
                    _result = APIRES_OK;
                } else {
                    _result = APIRES_ENP_MEM;
                }
                break;
            case SCE_MC_TYPE_NONE:
            case SCE_MC_TYPE_PDA:
            case SCE_MC_TYPE_PS1:
                _result = APIRES_CONNECT_NOT;
                break;
            }
            _isEnd = true;
            break;
        }
        if (shouldRetry(this) == true) {
            _st0 = CALL_SEND;
            firstStep();
        } else {
            switch (mcResult) {
            case SCE_MC_RES_NO_FORMAT:
                _memCapa = UNFORMATTED_FREE;
                _fileCapa = FREE_FILES;
                finish(APIRES_OK);
                break;
            case SCE_MC_RES_DENIED:
                finish(APIRES_NOT_USE);
                break;
            default:
            case SCE_MC_RES_CHANGED_CARD:
                finish(APIRES_CONNECT_NOT);
                break;
            }
        }
        break;
    }
    if (_isEnd == 1) {
        g_svCardBusy = false;
    }
    return _isEnd;
}

void beSvGetFreeSizeApi::report(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = g_svPlatformData[0];

    deliver->_result = _result;
    deliver->_isEndOperat = true;
    if (_format == SCE_MC_FORMATTED) {
        deliver->_memCapa = _memCapa;
    } else {
        deliver->_memCapa = UNFORMATTED_FREE;
    }
    deliver->_fileCapa = _fileCapa;
    if (platform->_memNeed <= (unsigned int)_memCapa) {
        deliver->_isMemCapaOK = 1;
    } else {
        deliver->_isMemCapaOK = 0;
    }
    deliver->_isfileCapaOK = 1;
}

/* Begins the work with the memory cards: loads Sony's modules for them, the first time only, looks whether a multitap is there and
 * puts everything the later jobs share at its start. Nothing is asked of a card yet. */
void beSvStartApi::start(beSvDeliver *deliver) {
    _isEnd = false;
    if (!g_svMcModulesLoaded) {
        igPsx2_LoadIopModule("mcman.irx", kIopModuleSony, 0, 0);
        igPsx2_LoadIopModule("mcserv.irx", kIopModuleSony, 0, 0);
        sceMcInit();
        g_svMcModulesLoaded = 1;
    }
    sceMtapPortOpen(CARD_MULTITAP_PORT);
    g_svConnectMax[0] = CARDS_WITH_MULTITAP;
    g_svSaveVersion[0] = deliver->_saveVer;
    if (sceMtapGetConnection(CARD_MULTITAP_PORT) == 1) {
        g_svMultitapState = MULTITAP_THERE;
        g_svMultitapChanged = 0;
    } else {
        g_svMultitapChanged = 0;
        g_svMultitapState = MULTITAP_GONE;
    }
    g_svCardBusy = false;
    g_svConnectCheckPending = 0;
    _retryCount = 0;
    _result = APIRES_BUSY;
    _st0 = 0;
    firstStep();
}

bool beSvStartApi::update() {
    if (_isEnd) {
        return true;
    }
    _isEnd = true;
    return true;
}

void beSvStartApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

/* The last request, the counterpart of beSvStartApi: closes the port of the multitap. Its first update reports success. */
void beSvEndApi::start(beSvDeliver *deliver) {
    _isEnd = false;
    _result = APIRES_BUSY;
    sceMtapPortClose(CARD_MULTITAP_PORT);
    _st0 = 0;
    firstStep();
}

bool beSvEndApi::update() {
    if (_isEnd) {
        return true;
    }
    _isEnd = true;
    _result = APIRES_OK;
    return true;
}

void beSvEndApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = true;
}

/* Asks at once whether a PS2 card is in the place. */
bool beSvConnectCheck::probeSlot(int slot) {

    int cardType = 0;
    sceMcGetInfo(g_svCardSlots[slot].port, g_svCardSlots[slot].slot, &cardType, 0, 0);
    sceMcSync(SCE_MC_SYNC_WAIT, 0, 0);
    if (cardType == SCE_MC_TYPE_PS2) {
        g_svSlotPresent[slot] = 1;
        return 1;
    }
    g_svSlotPresent[slot] = 0;
    return 0;
}

/* Looks at every place where a card can be, or only at those that had one, and answers how many places there are. */
int beSvConnectCheck::probeSlots(int onlyPresent) {
    int count;
    int i;
    count = CARDS_WITH_MULTITAP;
    if (g_svMultitapState == MULTITAP_GONE)
        count = CARDS_WITHOUT_MULTITAP;
    else if (g_svMultitapState == MULTITAP_THERE)
        count = CARDS_WITH_MULTITAP;
    for (i = 0; i < count; i++) {
        if (!onlyPresent || g_svSlotPresent[i] == 1)
            probeSlot(i);
    }
    for (i = count; i < CARD_PLACES; i++)
        g_svSlotPresent[i] = 0;
    return count;
}

void beSvConnectCheck::pollMultitap(beSvDeliver *deliver) {
    if (g_svMultitapPollSuspended[0] == 0 || g_svMultitapPollCount[0] > 0) {
        if (sceMtapGetConnection(CARD_MULTITAP_PORT) == 1) {
            if (g_svMultitapState == MULTITAP_THERE) {
                g_svMultitapChanged = 0;
                g_svMultitapPollCount[0] = 0;
            } else {
                g_svMultitapPollCount[0] += 1;
                if (g_svMultitapPollCount[0] >= MULTITAP_POLLS) {
                    g_svMultitapPollCount[0] = 0;
                    g_svMultitapChanged = MULTITAP_THERE;
                    g_svMultitapState = MULTITAP_THERE;
                }
            }
        } else if (g_svMultitapState == MULTITAP_GONE) {
            g_svMultitapChanged = 0;
            g_svMultitapPollCount[0] = 0;
        } else {
            g_svMultitapPollCount[0] += 1;
            if (g_svMultitapPollCount[0] >= MULTITAP_POLLS) {
                g_svMultitapPollCount[0] = 0;
                g_svMultitapChanged = MULTITAP_GONE;
                g_svMultitapState = MULTITAP_GONE;
            }
        }
        deliver->_useMtap = g_svMultitapState;
        deliver->_chgUseMtap = g_svMultitapChanged;
    }
}

/* Called every frame. While a request has the card, its result is put where the request looks for it. Otherwise the places
 * are looked at, and then an empty one is asked for a card, another one each time; that answer comes in a later frame. */
void beSvConnectCheck::poll() {
    if (g_svConnectCheckPending == true) {
        int result;
        int cmd;
        result = 0;
        cmd = 0;
        int done = sceMcSync(SCE_MC_SYNC_LOOK, &cmd, &result);
        if (done != 0 && done == 1) {
            switch (result) {
            case 0:
            case SCE_MC_RES_NO_FORMAT:
            case SCE_MC_RES_CHANGED_CARD:
                g_svSlotPresent[_slot] = 1;
                _freeSizes[_slot] = _free;
                _formats[_slot] = _format;
                break;
            default:
                g_svSlotPresent[_slot] = 0;
                break;
            }
            g_svConnectCheckPending = 0;
            if (!g_svCardBusy) {
                int count = probeSlots(1);
                bool found = false;
                int tries;
                for (tries = 1; tries < count + 1; tries++) {
                    int candidate = (_slot + tries) % count;
                    if (g_svSlotPresent[candidate] == 0) {
                        _slot = candidate;
                        found = true;
                        break;
                    }
                }
                if (found == true) {
                    sceMcGetInfo(g_svCardSlots[_slot].port, g_svCardSlots[_slot].slot, 0, &_free, &_format);
                    g_svConnectCheckPending = 1;
                }
            }
        }
    } else if (g_svCardBusy == 1) {
        int result;
        int cmd;
        result = 0;
        cmd = 0;
        int done = sceMcSync(SCE_MC_SYNC_LOOK, &cmd, &result);
        if (done != 0 && done == 1) {
            if (cmd > 0 && cmd < REQUEST_NUMBERS && g_svMcRequestState[cmd] == SV_MC_REQUEST_ISSUED) {
                g_svMcRequestResult[cmd] = result;
                g_svMcRequestState[cmd] = SV_MC_REQUEST_DONE;
            }
        }
    } else {
        int count = probeSlots(0);
        _slot = 0;
        bool found = false;
        int slot;
        for (slot = 0; slot < count; slot++) {
            if (g_svSlotPresent[slot] == 0) {
                _slot = slot;
                found = true;
                break;
            }
        }
        if (found == true) {
            sceMcGetInfo(g_svCardSlots[_slot].port, g_svCardSlots[_slot].slot, 0, &_free, &_format);
            g_svConnectCheckPending = 1;
        }
    }
}

int beSvConnectCheck::fillDeliver(beSvDeliver *deliver) {
    igIntList *connected = deliver->_actConnect;
    igIntList *freeSizes = deliver->_freeSizeList;
    igIntList *formats = deliver->_formatList;
    int found = 0;
    if (g_svMultitapPollCount[0] == 0) {
        deliver->_useMtap = g_svMultitapState;
    }
    connected->setAll(0);
    for (int i = 0; i < connected->getCount(); i++) {
        connected->set(i, g_svSlotPresent[i]);
        if (g_svSlotPresent[i] == 1) {
            freeSizes->set(i, _freeSizes[i]);
            formats->set(i, _formats[i]);
            found++;
        }
    }
    return found;
}

/* The three functions every request must have. The connection check is no request that is started and waited for: beSaveUtil keeps
 * one and calls its pollMultitap, poll and fillDeliver itself. So these are empty, and nothing calls them. */
void beSvConnectCheck::start(beSvDeliver *deliver)
{
}

bool beSvConnectCheck::update() {
    return false;
}

void beSvConnectCheck::report(beSvDeliver *deliver)
{
}

/* How the requests begin and end as objects. Each userInstantiate asks for the number of its class's objects and makes nothing
 * of it, as beSaveApi's does; the userRelease of these has nothing of its own to let go of. */
void beSvConnectCheck::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvConnectCheck::userRelease() {
    igObject::userRelease();
}

void beSvEndApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvEndApi::userRelease() {
    igObject::userRelease();
}

void beSvStartApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvStartApi::userRelease() {
    igObject::userRelease();
}

void beSvGetFreeSizeApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvGetFreeSizeApi::userRelease() {
    igObject::userRelease();
}

/* The same for the requests that hold a save's memory or the list of what was read, which let go of it at the end. The format and
 * find-file requests between them hold none. */
void beSvWriteMediaApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvWriteMediaApi::userRelease() {
    if (_saveWork != 0) _saveWork = 0;
    igObject::userRelease();
}

void beSvReadMediaApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvReadMediaApi::userRelease() {
    if (_loadWorkList->getCount() != 0) _loadWorkList->removeAll();
    igObject::userRelease();
}

void beSvUseCheckApi::userRelease() {
    igObject::userRelease();
}

void beSvFormatApi::userRelease() {
    igObject::userRelease();
}

void beSvFileFindApi::userRelease() {
    igObject::userRelease();
}

void beSvFileMakeApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvFileMakeApi::userRelease() {
    if (_saveWork != 0) _saveWork = 0;
    igObject::userRelease();
}

void beSaveApi::userRelease() {
    igObject::userRelease();
}

/* A save's memory asks for the number of its objects as the requests above do, to no effect. */
void beSaveMemoryObj::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}
}
}
