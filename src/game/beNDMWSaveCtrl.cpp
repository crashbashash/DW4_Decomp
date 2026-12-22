#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"

namespace Gap {
namespace Bec {

static inline int st1(const beNDMWSaveCtrlCtrlData *data) { return data->_st1; }

void beNDMWSaveCtrl::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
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
    bool allClosed;
    int j;
    int k;
    int readyCount;
    beDataObjList *gameCommon;

    if (ram->_dataList == 0) {
        _messenger->sendNamed("SAVECTRL", 0, -1, "GENERATE");
        return;
    }
    ctrl = (beNDMWSaveCtrlCtrlData *)ram->getData("CTRL");
    common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
    switch (ctrl->_st0) {
    case 0:
        break;
    case 1:
        switch (ctrl->_st1) {
        case 0:
            common->_mcUtilCtrl.p->generate();
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            if (common->_mcUtilCtrl.p->checkReady() == 1) {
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
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_OPEN");
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            _messenger->selectReceivers("MODELCTRL", "j_chrselback", 0);
            _messenger->appendString("SQ_OPEN");
            _messenger->dispatchSelected("ISSEQNAME");
            if (_messenger->getBool(0) == 0) {
                ctrl->_st1 = ctrl->_st1 + 1;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
            }
            break;
        case 2:
            _messenger->sendNamed("SAVEINTF_ALL", 0, -1, "GENERATE");
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 3:
            switch (common->_intfStat) {
            case 0:
                common->updateCutConnect();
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
                for (j = 0; j < 4; j++) {
                    if (common->_flagWork->get(j)->_isClose != 1) { allClosed = 0; break; }
                }
                if (allClosed == 1) {
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                }
                break;
            case 2:
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "GENERATE");
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0, "SQ_BLOUT30");
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "SQ_CLOSE");
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                break;
            case 3:
                _messenger->sendNamed("MODELCTRL", "j_chrselback", 0, "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                }
                break;
            case 4:
                /* The players who did not join lose their stage chip; the rest are counted into NINZU. */
                _messenger->sendNamed("SAVEINTF_ALL", 0, -1, "SETSELECT_DATA");
                _messenger->sendGroup("GAMERAM", "GETCOMMON");
                gameCommon = (beDataObjList *)_messenger->getObject(0);
                playerCount = 0;
                for (k = 0; k < 4; k++) {
                    if (common->_flagWork->get(k)->_isRdy == 1) {
                        playerCount++;
                    } else {
                        gameCommon->searchStringList("BKCHIPSTAGE")->_data->set(k, igStringRef((const char *)0));
                    }
                }
                gameCommon->searchInt("NINZU")->_data = playerCount;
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
            common->_mcUtilCtrl.p->remove();
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            if (common->_mcUtilCtrl.p->isRemoved() == 1) {
                readyCount = 0;
                for (int player = 0; player < 4; player++) {
                    if (common->_flagWork->get(player)->_isRdy == 1) readyCount++;
                }
                if (readyCount <= 0) {
                    _messenger->selectGroup("STAGECTL");
                    _messenger->appendString("stagis10");
                    _messenger->dispatchSelected("NEXTSTAGE");
                } else {
                    _messenger->selectReceivers("PLAYERPOINT", 0, -1);
                    _messenger->appendInt(2);
                    _messenger->dispatchSelected("SETGENERATEPOS");
                    _messenger->selectGroup("STAGECTL");
                    _messenger->appendString("stagML12");
                    _messenger->dispatchSelected("NEXTSTAGE");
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
}

igMetaObject *beNDMWSaveCtrl::getInfoMeta()
{
    return beNDMWSaveCtrlInfo::getClassMeta();
}

/* Registers the save controller with its messenger as the SAVECTRL receiver. */
void beNDMWSaveCtrl::onAddRam(beBaseInfoRam *info)
{
    _messenger->registerReceiverFromInfo(info, "SAVECTRL");
}

/* Handles a message to the save controller: 0 builds the controller list (the ctrl data at state 1 and
 * the common interface with four players' data and work records), 3 hands the common interface back. */
bool beNDMWSaveCtrl::onMessage(beBaseInfoRam *ram, beMessengerWork *work) {
    int message = _messenger->resolveEnumValue(getMessageMetaEnum(), work->_message);
    if (message == GENERATE) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            {
                igSmartPointer<beNDMWSaveCtrlCtrlData> ctrl = beNDMWSaveCtrlCtrlData::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(ctrl);
                beNDMWSaveCtrlCtrlData *data = ctrl.p;
                data->_st0 = 1;
                data->_st3 = 0;
                data->_st2 = 0;
                data->_st1 = 0;
            }
            igSmartPointer<beNDMWLoadCtrl2CommonIntf> common = beNDMWLoadCtrl2CommonIntf::_instantiateRefFromPool(userPool(this));
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            common->_system = system;
            common->_inforam = ram;
            common->_insight = _insight;
            for (int i = 0; i < 4; i++) {
                {
                    igSmartPointer<beNDMWDegiData> degi = beNDMWDegiData::_instantiateRefFromPool(userPool(this));
                    common->_gameUseData->append(degi);
                }
                {
                    igSmartPointer<beNDMWLoadSavePlWork> flag = beNDMWLoadSavePlWork::_instantiateRefFromPool(userPool(this));
                    common->_flagWork->append(flag);
                }
            }
            common->_kindHard = 0;
            common->_mcUtilCtrl.p->init(_messenger, 0);
            ram->_dataList->append(common);
        }
        return 1;
    }
    if (ram->_dataList == 0) return 1;
    ram->getData("CTRL"); /* looked up, not used */
    switch (message) {
    case GENERATE_PS:
        return 1;
    case CLOSE_WIN:
        return 1;
    case GETCOMMON:
        if (_messenger->getObjectCount() == 0) {
            _messenger->appendObject(ram->getData("COMMONINTF"));
        }
        return 1;
    default:
        return 0;
    }
}
}
}
