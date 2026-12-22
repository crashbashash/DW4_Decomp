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
#include "dw4/core/igobject_release.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* Takes the request and starts it, unless one is still running. */
bool beSaveUtil::startApi(beSaveUtilInfoRam *info, beSaveApi *request) {
    bool started = false;

    if (_api == 0) {
        _api = request;
        _api->start(info->_deliver);
        info->_deliver->_operate = _api->_orderType;
        info->_deliver->_isEndOperat = 0;
        setState(info, 1);
        setStep(info, 1);
        setSubStep(info, 1);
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

/* Steps one save request through its life: _st1 0 starts the card session (the connect-check object
 * and the slot lists are made, then a start request is issued), 1 serves requests (polling the
 * cards, one request at a time) and 2 ends the session with an end request; _st2 is the sub-step
 * of a request, issued at 0 and polled at 1. _st0 3 is idle once the session has ended. */
void beSaveUtil::updateRam(beBaseInfoRam *ram) {
    beSaveUtilInfoRam *info = (beSaveUtilInfoRam *)ram;

    int i;
    switch (info->_st0) {
    case 0:
        break;
    case 1:
        switch (info->_st1) {
        case 0:
            switch (info->_st2) {
            case 0:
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
            case 1:
                if (_api->update()) {
                    _api = 0;
                    info->_isRdy = 1;
                    setStep(info, 1);
                }
                break;
            }
            break;
        case 1:
            pollConnectCheck(info);
            switch (info->_st2) {
            case 0:
                break;
            case 1:
                if (_api == 0) {
                    setSubStep(info, 0);
                } else if (_api->update()) {
                    _api->report(info->_deliver);
                    setSubStep(info, 0);
                    _api = 0;
                }
                break;
            }
            break;
        case 2:
            switch (info->_st2) {
            case 0: {
                igSmartPointer<beSvEndApi> request = beSvEndApi::_instantiateRefFromPool(userPool(this));
                request->start(info->_deliver);
                _api = request;
                nextSubStep(info);
                break;
            }
            case 1:
                if (_api->update()) {
                    _api = 0;
                    setState(info, 2);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        clearList(info->_deliver->_actConnect);
        clearList(info->_deliver->_freeSizeList);
        clearList(info->_deliver->_freeFileList);
        clearList(info->_deliver->_formatList);
        info->_isRdy = 0;
        setState(info, 3);
        break;
    case 3:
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
        setState(info, 1);
        setStep(info, 0);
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
        setState(info, 1);
        setStep(info, 2);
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
