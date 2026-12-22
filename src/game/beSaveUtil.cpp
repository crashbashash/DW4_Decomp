#include "dw4/support/reflected.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSaveUtil.h"
#include "dw4/game/beSaveUtilInfo.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"

extern "C" char SAVEUTILITY_2[];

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
        info->_st0 = 1;
        info->_st3 = 0;
        info->_st2 = 0;
        info->_st1 = 0;
        info->_st1 = 1;
        info->_st3 = 0;
        info->_st2 = 0;
        info->_st2 = 1;
        info->_st3 = 0;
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
void beSaveUtil::updateRam(beBaseInfoRam *infoArg) {
    beSaveUtilInfoRam *info = (beSaveUtilInfoRam *)infoArg;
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
                /* matching construct: variant trials — the test reads the deliver through a const reference, apart
                 * from the body's read of the same field */
                for (i = 0; i < ((const igSmartPointer<beSvDeliver> &)info->_deliver)->_platformData->_connectMax; i++) {
                    info->_deliver->_actConnect->append(0);
                    info->_deliver->_freeSizeList->append(0);
                    info->_deliver->_freeFileList->append(0);
                    info->_deliver->_formatList->append(0);
                    info->_deliver->_totalSizeList->append(0);
                }
                {
                    igSmartPointer<beSvStartApi> request(beSvStartApi::_instantiateFromPool(userPool(this)));
                    request->start(info->_deliver);
                    _api = request.get();
                    info->_st2 = info->_st2 + 1;
                    info->_st3 = 0;
                }
                break;
            case 1:
                if (_api->update() != 0) {
                    _api = 0;
                    info->_isRdy = 1;
                    info->_st1 = 1;
                    info->_st3 = 0;
                    info->_st2 = 0;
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
                    info->_st2 = 0;
                    info->_st3 = 0;
                } else if (_api->update() != 0) {
                    _api->report(info->_deliver);
                    info->_st2 = 0;
                    info->_st3 = 0;
                    _api = 0;
                }
                break;
            }
            break;
        case 2:
            switch (info->_st2) {
            case 0: {
                igSmartPointer<beSvEndApi> request(beSvEndApi::_instantiateFromPool(userPool(this)));
                request->start(info->_deliver);
                _api = request.get();
                info->_st2 = info->_st2 + 1;
                info->_st3 = 0;
                break;
            }
            case 1:
                if (_api->update() != 0) {
                    _api = 0;
                    info->_st0 = 2;
                    info->_st3 = 0;
                    info->_st2 = 0;
                    info->_st1 = 0;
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
        info->_st0 = 3;
        info->_st3 = 0;
        info->_st2 = 0;
        info->_st1 = 0;
        break;
    case 3:
        break;
    }
}

igMetaObject *beSaveUtil::getInfoMeta()
{
    return beSaveUtilInfo::getClassMeta();
}

void beSaveUtil::onAddRam(beBaseInfoRam *ramArg)
{
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, (::beBaseInfoRam *)ramArg, SAVEUTILITY_2);
}

#define TAKE_SLOT_ARGUMENT(info) \
    info->_deliver->_targetConnect = -1; \
    for (i = 0; i < beMessenger_GetIntCount((::beMessenger *)_messenger); i++) { \
        int v = beMessenger_GetInt((::beMessenger *)_messenger, i); \
        switch (i) { case 0: info->_deliver->_targetConnect = v; break; } \
    }

int beSaveUtil::onMessage(beBaseInfoRam *ramArg, beMessengerWork *messageArg) {
    beSaveUtilInfoRam *info = (beSaveUtilInfoRam *)ramArg;
    int i;
    switch (beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beSaveUtil_GetMessageEnum(), messageArg->_message)) {
    case 3: {
        igSmartPointer<beSvFileFindApi> request(beSvFileFindApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request.get());
        break;
    }
    case 5: {
        igSmartPointer<beSvUseCheckApi> request(beSvUseCheckApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request.get());
        break;
    }
    case 8: {
        igSmartPointer<beSvGetFreeSizeApi> request(beSvGetFreeSizeApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request.get());
        break;
    }
    case 2: {
        igSmartPointer<beSvFileMakeApi> request(beSvFileMakeApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) != 0) {
            ::igObject *gameData = beMessenger_GetObject((::beMessenger *)_messenger, 0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request.get());
        break;
    }
    case 4: {
        igSmartPointer<beSvFormatApi> request(beSvFormatApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        startApi(info, request.get());
        break;
    }
    case 7: {
        igSmartPointer<beSvWriteMediaApi> request(beSvWriteMediaApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) != 0) {
            ::igObject *gameData = beMessenger_GetObject((::beMessenger *)_messenger, 0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request.get());
        break;
    }
    case 6: {
        igSmartPointer<beSvReadMediaApi> request(beSvReadMediaApi::_instantiateFromPool(userPool(this)));
        TAKE_SLOT_ARGUMENT(info)
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) != 0) {
            ::igObject *gameData = beMessenger_GetObject((::beMessenger *)_messenger, 0);
            info->_deliver->_gameData = (beSaveDataDeliver *)gameData;
        }
        startApi(info, request.get());
        break;
    }
    case 9:
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) == 0) {
            beMessenger_AppendObject((::beMessenger *)_messenger, (::igObject *)info->_deliver.p);
        }
        break;
    case 0:
        info->_st0 = 1;
        info->_st3 = 0; info->_st2 = 0; info->_st1 = 0;
        info->_st1 = 0; info->_st3 = 0; info->_st2 = 0;
        {
            beSvDeliver *deliver = info->_deliver;
            if (beMessenger_GetIntCount((::beMessenger *)_messenger) != 0) {
                deliver->_saveVer = beMessenger_GetInt((::beMessenger *)_messenger, 0);
            }
        }
        if (beMessenger_GetBoolCount((::beMessenger *)_messenger) == 0) {
            beMessenger_AppendBool((::beMessenger *)_messenger, 1);
        }
        break;
    case 1:
        info->_st0 = 1;
        info->_st3 = 0; info->_st2 = 0; info->_st1 = 0;
        info->_st1 = 2;
        info->_st3 = 0; info->_st2 = 0;
        break;
    case 11:
        if (beMessenger_GetBoolCount((::beMessenger *)_messenger) == 0) {
            if (info->_deliver->_isEndOperat == 1) {
                beMessenger_AppendBool((::beMessenger *)_messenger, 0);
            } else {
                beMessenger_AppendBool((::beMessenger *)_messenger, 1);
            }
        }
        break;
    case 12:
        if (beMessenger_GetIntCount((::beMessenger *)_messenger) == 0) {
            beMessenger_AppendInt((::beMessenger *)_messenger, info->_deliver->_result);
        }
        break;
    case 13:
        if (beMessenger_GetBoolCount((::beMessenger *)_messenger) == 0) {
            if (info->_isRdy == 1) {
                beMessenger_AppendBool((::beMessenger *)_messenger, 1);
            } else {
                beMessenger_AppendBool((::beMessenger *)_messenger, 0);
            }
        }
        break;
    case 14:
        if (beMessenger_GetBoolCount((::beMessenger *)_messenger) == 0) {
            beMessenger_AppendInt((::beMessenger *)_messenger, info->_deliver->_memCapa);
            beMessenger_AppendInt((::beMessenger *)_messenger, info->_deliver->_fileCapa);
            if (info->_deliver->_isMemCapaOK == 1) {
                beMessenger_AppendBool((::beMessenger *)_messenger, 1);
            } else {
                beMessenger_AppendBool((::beMessenger *)_messenger, 0);
            }
            if (info->_deliver->_isfileCapaOK == 1) {
                beMessenger_AppendBool((::beMessenger *)_messenger, 1);
            } else {
                beMessenger_AppendBool((::beMessenger *)_messenger, 0);
            }
        }
        break;
    case 15:
        if (beMessenger_GetIntCount((::beMessenger *)_messenger) == 0) {
            beMessenger_AppendInt((::beMessenger *)_messenger, info->_deliver->_result);
        }
        break;
    case 17:
        break;
    default:
        return 0;
    }
    return 1;
}
}
}

#undef TAKE_SLOT_ARGUMENT
