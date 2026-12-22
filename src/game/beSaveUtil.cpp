#include "dw4/game/beMessenger.h"
#include "dw4/game/beSaveUtil.h"
#include "dw4/game/beSaveUtilInfo.h"
#include "dw4/game/beSaveUtilInfoRam.h"
#include "dw4/game/beSvEndApi.h"
#include "dw4/game/beSvFileFindApi.h"
#include "dw4/game/beSvFileMakeApi.h"
#include "dw4/game/beSvFormatApi.h"
#include "dw4/game/beSvGetFreeSizeApi.h"
#include "dw4/game/beSvReadMediaApi.h"
#include "dw4/game/beSvStartApi.h"
#include "dw4/game/beSvUseCheckApi.h"
#include "dw4/game/beSvWriteMediaApi.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* beBaseInfoRam::_st0 of a session with the cards; _st1 while it is on; and _st2, whether a request runs. */
enum SessionState { SESSION_OFF = 0, SESSION_ON = 1, SESSION_ENDED = 2, SESSION_IDLE = 3 };
enum SessionStep { SESSION_BEGIN = 0, SESSION_SERVE = 1, SESSION_END = 2 };
enum RequestStep { REQUEST_NONE = 0, REQUEST_RUNNING = 1 };

/* Takes the request and starts it, unless one is still running. */
bool beSaveUtil::startApi(beSaveUtilInfoRam *info, beSaveApi *request) {
    bool started = false;

    if (_api == 0) {
        _api = request;
        _api->start(info->_deliver);
        info->_deliver->_operate = _api->_orderType;
        info->_deliver->_isEndOperat = 0;
        setState(info, SESSION_ON);
        setStep(info, SESSION_SERVE);
        setSubStep(info, REQUEST_RUNNING);
        started = true;
    }
    return started;
}

void beSaveUtil::pollConnectCheck(beSaveUtilInfoRam *info) {
    _connectCheck->pollMultitap(info->_deliver);
    _connectCheck->poll();
    _connectCheck->fillDeliver(info->_deliver);
}

void beSaveUtil::prepare() {
    if (_api != 0) _api = 0;
    if (_connectCheck != 0) _connectCheck = 0;
}

static inline void clearList(igIntList *list) {
    if (list->getCount() > 0) list->_count = 0;
}

/* Runs a session with the cards: makes the connection check and the lists of the places and sends the start request, then looks at the cards every
 * frame and serves one request at a time, and at the end sends the end request. */
void beSaveUtil::updateRam(beBaseInfoRam *ram) {
    beSaveUtilInfoRam *info = (beSaveUtilInfoRam *)ram;

    int i;
    switch (info->_st0) {
    case SESSION_OFF:
        break;
    case SESSION_ON:
        switch (info->_st1) {
        case SESSION_BEGIN:
            switch (info->_st2) {
            case REQUEST_NONE:
                if (_connectCheck == 0) {
                    _connectCheck = beSvConnectCheck::_instantiateRefFromPool(userPool(this));
                }
                clearList(info->_deliver->_actConnect);
                clearList(info->_deliver->_freeSizeList);
                clearList(info->_deliver->_freeFileList);
                clearList(info->_deliver->_formatList);
                clearList(info->_deliver->_totalSizeList);
                for (i = 0; i < info->getDeliver()->_platformData->_connectMax; i++) {
                    info->_deliver->_actConnect->append(0);
                    info->_deliver->_freeSizeList->append(0);
                    info->_deliver->_freeFileList->append(0);
                    info->_deliver->_formatList->append(0);
                    info->_deliver->_totalSizeList->append(0);
                }
                {
                    igSmartPointer<beSvStartApi> request = beSvStartApi::_instantiateRefFromPool(userPool(this));
                    request->start(info->_deliver);
                    _api = request;
                    nextSubStep(info);
                }
                break;
            case REQUEST_RUNNING:
                if (_api->update()) {
                    _api = 0;
                    info->_isRdy = 1;
                    setStep(info, SESSION_SERVE);
                }
                break;
            }
            break;
        case SESSION_SERVE:
            pollConnectCheck(info);
            switch (info->_st2) {
            case REQUEST_NONE:
                break;
            case REQUEST_RUNNING:
                if (_api == 0) {
                    setSubStep(info, REQUEST_NONE);
                } else if (_api->update()) {
                    _api->report(info->_deliver);
                    setSubStep(info, REQUEST_NONE);
                    _api = 0;
                }
                break;
            }
            break;
        case SESSION_END:
            switch (info->_st2) {
            case REQUEST_NONE: {
                igSmartPointer<beSvEndApi> request = beSvEndApi::_instantiateRefFromPool(userPool(this));
                request->start(info->_deliver);
                _api = request;
                nextSubStep(info);
                break;
            }
            case REQUEST_RUNNING:
                if (_api->update()) {
                    _api = 0;
                    setState(info, SESSION_ENDED);
                }
                break;
            }
            break;
        }
        break;
    case SESSION_ENDED:
        clearList(info->_deliver->_actConnect);
        clearList(info->_deliver->_freeSizeList);
        clearList(info->_deliver->_freeFileList);
        clearList(info->_deliver->_formatList);
        info->_isRdy = 0;
        setState(info, SESSION_IDLE);
        break;
    case SESSION_IDLE:
        break;
    }
}

igMetaObject *beSaveUtil::getInfoMeta()
{
    return beSaveUtilInfo::getClassMeta();
}

void beSaveUtil::onAddRam(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "SAVEUTILITY");
}

#define TAKE_SLOT_ARGUMENT(info) \
    info->_deliver->_targetConnect = -1; \
    for (i = 0; i < _messenger->getIntCount(); i++) { \
        int v = _messenger->getInt(i); \
        switch (i) { case 0: info->_deliver->_targetConnect = v; break; } \
    }

bool beSaveUtil::onMessage(beBaseInfoRam *ramArg, beMessengerWork *work) {
    beSaveUtilInfoRam *info = (beSaveUtilInfoRam *)ramArg;
    int i;
    switch (_messenger->resolveEnumValue(getMessageMetaEnum(), work->_message)) {
    case REQUEST_FILEFIND: {
        igSmartPointer<beSvFileFindApi> request = beSvFileFindApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request);
        break;
    }
    case REQUEST_USE_CHECK: {
        igSmartPointer<beSvUseCheckApi> request = beSvUseCheckApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request);
        break;
    }
    case REQUEST_GETFREESIZE: {
        igSmartPointer<beSvGetFreeSizeApi> request = beSvGetFreeSizeApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request);
        break;
    }
    case REQUEST_FILEMAKE: {
        igSmartPointer<beSvFileMakeApi> request = beSvFileMakeApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        if (_messenger->getObjectCount() != 0) {
            igObject *gameData = _messenger->getObject(0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request);
        break;
    }
    case REQUEST_FORMAT: {
        igSmartPointer<beSvFormatApi> request = beSvFormatApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request);
        break;
    }
    case REQUEST_WRITE_MEDIA: {
        igSmartPointer<beSvWriteMediaApi> request = beSvWriteMediaApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        if (_messenger->getObjectCount() != 0) {
            igObject *gameData = _messenger->getObject(0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request);
        break;
    }
    case REQUEST_READ_MEDIA: {
        igSmartPointer<beSvReadMediaApi> request = beSvReadMediaApi::_instantiateRefFromPool(userPool(this));
        TAKE_SLOT_ARGUMENT(info)
        if (_messenger->getObjectCount() != 0) {
            igObject *gameData = _messenger->getObject(0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request);
        break;
    }
    case GETDELIVER:
        if (_messenger->getObjectCount() == 0) {
            _messenger->appendObject(info->_deliver);
        }
        break;
    case GENERATE:
        setState(info, SESSION_ON);
        setStep(info, SESSION_BEGIN);
        {
            beSvDeliver *deliver = info->_deliver;
            if (_messenger->getIntCount() != 0) {
                deliver->_saveVer = _messenger->getInt(0);
            }
        }
        if (_messenger->getBoolCount() == 0) {
            _messenger->appendBool(1);
        }
        break;
    case REMOVE:
        setState(info, SESSION_ON);
        setStep(info, SESSION_END);
        break;
    case ISBUSY:
        if (_messenger->getBoolCount() == 0) {
            if (info->_deliver->_isEndOperat == 1) {
                _messenger->appendBool(0);
            } else {
                _messenger->appendBool(1);
            }
        }
        break;
    case GETRESULT:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(info->_deliver->_result);
        }
        break;
    case ISRDY:
        if (_messenger->getBoolCount() == 0) {
            if (info->_isRdy == 1) {
                _messenger->appendBool(1);
            } else {
                _messenger->appendBool(0);
            }
        }
        break;
    case CHECKMEM:
        if (_messenger->getBoolCount() == 0) {
            _messenger->appendInt(info->_deliver->_memCapa);
            _messenger->appendInt(info->_deliver->_fileCapa);
            if (info->_deliver->_isMemCapaOK == 1) {
                _messenger->appendBool(1);
            } else {
                _messenger->appendBool(0);
            }
            if (info->_deliver->_isfileCapaOK == 1) {
                _messenger->appendBool(1);
            } else {
                _messenger->appendBool(0);
            }
        }
        break;
    case GETOPERATE:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(info->_deliver->_result);
        }
        break;
    case XBOX_HD_CAPACHK:
        break;
    default:
        return 0;
    }
    return 1;
}
}
}

#undef TAKE_SLOT_ARGUMENT
