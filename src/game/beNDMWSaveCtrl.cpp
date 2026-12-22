#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWDegiData.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/ndmw/beNDMWMcUtilCtrl.h"
#include "dw4/game/ndmw/beNDMWSaveCtrl.h"
#include "dw4/game/ndmw/beNDMWSaveCtrlCtrlData.h"
#include "dw4/game/ndmw/beNDMWSaveCtrlInfo.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/game/beDBManager.h"

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

/* The memory pool for an object `owner` creates: its own, or the default one. */
static inline igMemoryPoolView *poolFor(igObject *owner) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* A ram without a data list gets a fresh one. */
static inline void ensureDataList(beBaseInfoRam *ram) {
    if (ram->_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateFromPool(poolFor(ram)));
        ram->_dataList = list;
    }
}

static inline int st1(const beNDMWSaveCtrlCtrlData *data) { return data->_st1; }

void beNDMWSaveCtrl::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(Gap::Bec::bePadManager::getClassMeta());
    }
}

/* Steps the save controller: asks for the controller list while the ram has none, then runs the ctrl
 * data through its states. _st0 1 starts the memory-card utility and waits for it, 2 runs the save
 * screen (the model controller's sequences, the save interfaces, their closing and the hand-off of the
 * player data to GAMERAM) and 3 removes the utility again and sends the game on to the next stage. */
void beNDMWSaveCtrl::updateRam(beBaseInfoRam *ram) {
    beNDMWSaveCtrlCtrlData *ctrl;
    beNDMWLoadCtrl2CommonIntf *common;
    int i;
    int playerCount;
    unsigned char allClosed;
    int j;
    beNDMWLoadSavePlWorkList *flagWork;
    int k;
    int readyCount;
    int m;
    beNDMWLoadSavePlWorkList *flagList;
    igObject *gameCommon;

    if (ram->_dataList == 0) {
        beMessenger_SendNamed((::beMessenger *)_messenger, "SAVECTRL", 0, -1, "GENERATE");
        return;
    }
    ensureDataList(ram);
    ctrl = (beNDMWSaveCtrlCtrlData *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "CTRL");
    ensureDataList(ram);
    common = (beNDMWLoadCtrl2CommonIntf *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "COMMONINTF");
    switch (ctrl->_st0) {
    case 0:
        break;
    case 1:
        switch (ctrl->_st1) {
        case 0:
            beNDMWMcUtilCtrl__Generate((::beNDMWMcUtilCtrl *)common->_mcUtilCtrl.p);
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            if (beNDMWMcUtilCtrl__CheckReady((::beNDMWMcUtilCtrl *)common->_mcUtilCtrl.p) == 1) {
                ctrl->_st0 = 2;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                ctrl->_st1 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (st1(ctrl)) {
        case 0:
            beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_chrselback", 0, "GENERATE");
            beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_chrselback", 0, "SQ_OPEN");
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            beMessenger_SelectReceivers((::beMessenger *)_messenger, "MODELCTRL", "j_chrselback", 0);
            beMessenger_AppendString((::beMessenger *)_messenger, "SQ_OPEN");
            beMessenger_DispatchSelected((::beMessenger *)_messenger, "ISSEQNAME");
            if (beMessenger_GetBool((::beMessenger *)_messenger, 0) == 0) {
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
            }
            break;
        case 2:
            beMessenger_SendNamed((::beMessenger *)_messenger, "SAVEINTF_ALL", 0, -1, "GENERATE");
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 3:
            switch (common->_intfStat) {
            case 0:
                beNDMWLoadCtrl2CommonIntf__UpdateCutConnect((::beNDMWLoadCtrl2CommonIntf *)common);
                break;
            case 2:
                break;
            case 3:
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                break;
            }
            break;
        case 4:
            switch (ctrl->_st2) {
            case 0:
                i = 0;
                do {
                    beNDMWLoadSavePlWork *work;
                    common->_flagWork->get(i)->_isClose = 0;
                    work = common->_flagWork->get(i);
                    i++;
                    work->_sysStat0 = 2;
                    work->_sysStat3 = 0;
                    work->_sysStat2 = 0;
                    work->_sysStat1 = 0;
                } while (i < 4);
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                break;
            case 1:
                allClosed = 1;
                j = 0;
                flagWork = common->_flagWork;
                do {
                    if (flagWork->get(j)->_isClose != 1) { allClosed = 0; break; }
                    j++;
                    flagWork = common->_flagWork;
                } while (j < 4);
                if (allClosed == 1) {
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                }
                break;
            case 2:
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0, "GENERATE");
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0, "SQ_BLOUT30");
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_chrselback", 0, "SQ_CLOSE");
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                break;
            case 3:
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_chrselback", 0, "ISRUN");
                if (beMessenger_GetBool((::beMessenger *)_messenger, 0) == 0) {
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                }
                break;
            case 4:
                /* The players who did not join lose their stage chip; the rest are counted into NINZU. */
                beMessenger_SendNamed((::beMessenger *)_messenger, "SAVEINTF_ALL", 0, -1, "SETSELECT_DATA");
                beMessenger_SendGroup((::beMessenger *)_messenger, "GAMERAM", "GETCOMMON");
                gameCommon = (igObject *)beMessenger_GetObject((::beMessenger *)_messenger, 0);
                playerCount = 0;
                for (k = 0; k < 4; k++) {
                    if (common->_flagWork->get(k)->_isRdy == 1) {
                        playerCount++;
                    } else {
                        ((igStringRefList *)igProperty_GetRecordStringList((::igObject *)gameCommon, "BKCHIPSTAGE")->_data)->set(k, igStringRef((const char *)0));
                    }
                }
                igProperty_GetRecord((::igObject *)gameCommon, "NINZU")->_data = playerCount;
                ctrl->_st0 = 3;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                ctrl->_st1 = 0;
                break;
            }
            break;
        }
        break;
    case 3:
        switch (ctrl->_st1) {
        case 0:
            beNDMWMcUtilCtrl__Remove((::beNDMWMcUtilCtrl *)common->_mcUtilCtrl.p);
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            if (beNDMWMcUtilCtrl__IsRemoved((::beNDMWMcUtilCtrl *)common->_mcUtilCtrl.p) == 1) {
                /* matching construct: hand search — the count loop's list load is the out-of-line block
                 * after the return, as retail lays it out */
                readyCount = 0;
                m = 0;
                goto count_start;
            count_body:
                if (flagList->get(m)->_isRdy == 1) readyCount++;
                m++;
            count_test:
                if (m < 4) goto count_body;
                if (readyCount <= 0) {
                    beMessenger_SelectGroup((::beMessenger *)_messenger, "STAGECTL");
                    beMessenger_AppendString((::beMessenger *)_messenger, "stagis10");
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, "NEXTSTAGE");
                } else {
                    beMessenger_SelectReceivers((::beMessenger *)_messenger, "PLAYERPOINT", 0, -1);
                    beMessenger_AppendInt((::beMessenger *)_messenger, 2);
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, "SETGENERATEPOS");
                    beMessenger_SelectGroup((::beMessenger *)_messenger, "STAGECTL");
                    beMessenger_AppendString((::beMessenger *)_messenger, "stagML12");
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, "NEXTSTAGE");
                }
                ctrl->_st0++;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                ctrl->_st1 = 0;
            }
            break;
        }
        break;
    }
    return;
count_start:
    flagList = common->_flagWork;
    goto count_test;
}

igMetaObject *beNDMWSaveCtrl::getInfoMeta()
{
    return beNDMWSaveCtrlInfo::getClassMeta();
}

/* Registers the save controller with its messenger as the SAVECTRL receiver. */
void beNDMWSaveCtrl::onAddRam(beBaseInfoRam *info)
{
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, (::beBaseInfoRam *)info, "SAVECTRL");
}

/* Handles a message to the save controller: 0 builds the controller list (the ctrl data at state 1 and
 * the common interface with four players' data and work records), 3 hands the common interface back. */
int beNDMWSaveCtrl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    int message = beMessenger_ResolveEnumValue((::beMessenger *)_messenger, SaveCtrlMessage_GetMetaEnum(), (const char *)work->_message);
    if (message == 0) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateFromPool(poolFor(this)));
            ram->_dataList = list;
            {
                igSmartPointer<beNDMWSaveCtrlCtrlData> ctrl(beNDMWSaveCtrlCtrlData::_instantiateFromPool(poolFor(this)));
                ram->_dataList->append(ctrl);
                beNDMWSaveCtrlCtrlData *data = ctrl.p;
                data->_st0 = 1;
                data->_st3 = 0;
                data->_st2 = 0;
                data->_st1 = 0;
            }
            igSmartPointer<beNDMWLoadCtrl2CommonIntf> common(beNDMWLoadCtrl2CommonIntf::_instantiateFromPool(poolFor(this)));
            beSystem *system = (beSystem *)_insight->getManagerByType(Gap::Bec::beSystem::getClassMeta());
            common->_system = system;
            common->_inforam = ram;
            common->_insight = _insight;
            int i = 0;
            do {
                {
                    igSmartPointer<beNDMWDegiData> degi(beNDMWDegiData::_instantiateFromPool(poolFor(this)));
                    common->_gameUseData->append(degi);
                }
                {
                    igSmartPointer<beNDMWLoadSavePlWork> flag(beNDMWLoadSavePlWork::_instantiateFromPool(poolFor(this)));
                    common->_flagWork->append(flag);
                }
                i++;
            } while (i < 4);
            common->_kindHard = 0;
            beNDMWMcUtilCtrl__Init((::beNDMWMcUtilCtrl *)common->_mcUtilCtrl.p, (int)_messenger, 0);
            ram->_dataList->append(common);
        }
        return 1;
    }
    if (ram->_dataList == 0) return 1;
    ensureDataList(ram);
    ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "CTRL");
    switch (message) {
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        if (beMessenger_GetObjectCount((::beMessenger *)_messenger) == 0) {
            ensureDataList(ram);
            beMessenger_AppendObject((::beMessenger *)_messenger, (::igObject *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "COMMONINTF"));
        }
        return 1;
    default:
        return 0;
    }
}
}
}

#pragma pop
