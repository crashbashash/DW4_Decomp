#include "dw4/support/reflected.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

struct ModelPlacement { float x, y, z; };
extern "C" {
ModelPlacement g_saveModelPlacement[4] = {
    {-315.0f, 240.0f, 0.0f}, {-5.0f, 240.0f, 0.0f}, {-315.0f, 20.0f, 0.0f}, {-5.0f, 20.0f, 0.0f}
};
}
/* bePadData::_trigger bits the save dialogue reads. */
enum PadButton {
    PAD_START = 0x0008,
    PAD_CIRCLE = 0x2000
};
/* beNDMWSaveIntfCtrlData::_st0: where one player's save dialogue stands. */
enum SaveStep {
    SAVE_OPEN = 0,
    SAVE_OPEN_WINDOW = 1,
    SAVE_ASK = 2,
    SAVE_SELECT_CARD = 4,
    SAVE_PREPARE_DATA = 5,
    SAVE_SELECT_DATA = 6,
    SAVE_ASK_CONTINUE = 7,
    SAVE_WAIT_PLAYERS = 8,
    SAVE_DONE = 9
};
/* beNDMWLoadSavePlWork::_sysStat0: what a player's work record is doing. */
enum PlayerStage {
    STAGE_DIALOGUE = 0,
    STAGE_WAIT_UTIL = 1,
    STAGE_CLOSE = 2,
    STAGE_SAVE_DATA = 3,
    STAGE_CARD_ACCESS = 4,
    STAGE_UTIL_ERROR = 6,
    STAGE_UTIL_DONE = 7,
    STAGE_RESUME = 8
};
static inline void NextTick(beNDMWSaveIntfCtrlData *c) { c->_st3++; }
static inline void NextStageTick(beNDMWLoadSavePlWork *w) { w->_sysStat3++; }
static inline int TextId(const beBaseInfoRam *host, int token) { return (host->_ramNo << 0x10) | token; }
static inline int PlayerTextId(int player, int token) { return (player << 0x10) | token; }

/* The memory card messages have one text per console: 0x10xx, 0x20xx and 0x30xx for _kindHard 0 to 2. */
static inline int HardTextId(const beBaseInfoRam *host, int kindHard, int token) {
    int textId = -1;
    switch (kindHard) {
    case 0:
        textId = (host->_ramNo << 0x10) | (0x1000 + token);
        break;
    case 1:
        textId = (host->_ramNo << 0x10) | (0x2000 + token);
        break;
    case 2:
        textId = (host->_ramNo << 0x10) | (0x3000 + token);
        break;
    }
    return textId;
}

namespace Gap {
namespace Bec {

void beNDMWSaveIntf::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

void beNDMWSaveIntf::updateRam(beBaseInfoRam *ram) {
    int questionText;
    int noticeText;
    bool otherEntry;

    if (ram->_dataList != 0) {
        beNDMWSaveIntfCtrlData *ctrl = (beNDMWSaveIntfCtrlData *)ram->getData("CTRL");
        beNDMWLoadIntf2ComMdlCtrl *comMdl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
        beNDMWLoadIntf2MesWin *mesWin = (beNDMWLoadIntf2MesWin *)ram->getData("MESWIN");
        beNDMWLoadIntf2SelSlot *selSlot = (beNDMWLoadIntf2SelSlot *)ram->getData("SELSLOT");
        beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
        beNDMWLoadIntf2DegiStateCtrl *degiStates = (beNDMWLoadIntf2DegiStateCtrl *)ram->getData("DEGISTATECTRL");
        beNDMWLoadIntf2DataSelIntf *dataSel = (beNDMWLoadIntf2DataSelIntf *)ram->getData("DATASELINTF");
        comMdl->poll();
        mesWin->update();
        int padTrigger = 0;
        if (common->getFlagWork()->get(ram->getRamNo())->_isCtrl == true) {
            padTrigger = _padManager->getPadForPlayer(ram->getRamNo())->_trigger;
        }
        bool countdownDone;
        switch (common->getFlagWork()->get(ram->getRamNo())->_sysStat0) {
        case STAGE_WAIT_UTIL: {
            countdownDone = false;
            switch ((common->getFlagWork()->get(ram->getRamNo())->_sysStat1)) {
            case 0:
                mesWin->requestSystemMessage(TextId(ram, 0x51C));
                setStageStep(common->getFlagWork()->get(ram->getRamNo()), 1);
                break;
            case 1: {
                beNDMWLoadSavePlWork *waitWork = common->getFlagWork()->get(ram->getRamNo());
                int remaining = waitWork->_sysCount0 - 1;
                waitWork->_sysCount0 = remaining;
                if (remaining <= 0) {
                    common->getFlagWork()->get(ram->getRamNo())->_sysCount0 = 0;
                    countdownDone = true;
                }
                break;
            }
            }
            if (countdownDone != true) {
            case STAGE_DIALOGUE:
                switch (ctrl->_st0) {
                case SAVE_OPEN:
                    switch (ctrl->_st1) {
                    default: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselbase", "SQ_OPEN", comMdl->_pos, 1);
                        nextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            nextStep(ctrl);
                            return;
                        }
                        break;
                    case 2: {
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(ram->getRamNo());
                        _messenger->dispatchSelected("GETPLAYER");
                        beDataObjList *playerData = (beDataObjList *)_messenger->getObject(0);
                        if (playerData->searchBool("ISUSE")->_data == true) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->dispatchSelected("CURRENT2BASE");
                            (common->getGameUseData()->get(ram->getRamNo()))->loadFromProperties(playerData);
                            setState(ctrl, SAVE_OPEN_WINDOW);
                            common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                            common->getFlagWork()->get(ram->getRamNo())->_isEntry = true;
                            return;
                        }
                        if (ram->getRamNo() == 0) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->appendString(g_playerModelRow[0].model);
                            _messenger->appendString("\202\305\202\316\202\301\202\255\202\361"); /* Shift-JIS "debakkun" */
                            _messenger->dispatchSelected("GAMESTART");
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->dispatchSelected("GETPLAYER");
                            playerData = (beDataObjList *)_messenger->getObject(0);
                            (common->getGameUseData()->get(ram->getRamNo()))->loadFromProperties(playerData);
                            return;
                        }
                        common->getFlagWork()->get(ram->getRamNo())->_isEntry = false;
                        setState(ctrl, SAVE_DONE);
                        return;
                        break;
                    }
                    }
                    break;
                case SAVE_OPEN_WINDOW:
                    switch (ctrl->_st1) {
                    case 0: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselmesswin", "SQ_OPEN", comMdl->_pos, 1);
                        mesWin->requestOpen();
                        nextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            mesWin->requestMesErase();
                            setState(ctrl, SAVE_ASK);
                            return;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK:
                    switch (ctrl->_st1) {
                    default:
                        mesWin->requestQuestion(TextId(ram, 0x502), 0);
                        nextStep(ctrl);
                        return;
                    case 1:
                        if (mesWin->getIsCtrl() == 0) {
                            switch (mesWin->getCurPoint()) {
                            case 0:
                                setState(ctrl, SAVE_SELECT_CARD);
                                return;
                            case 1:
                                nextStep(ctrl);
                                return;
                            }
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0: {
                            int degiNo = ram->getRamNo();
                            (degiStates->_statDataList->get(0))->requestOpen(1, degiNo);
                            nextSubStep(ctrl);
                            return;
                        }
                        case 1:
                            if ((degiStates->_statDataList->get(0))->update() == 1) {
                                if (ram->getRamNo() == 0) {
                                    otherEntry = false;
                                    for (int player = 1; player < 4; player++) {
                                        if (common->getFlagWork()->get(player)->_isEntry == 1) {
                                            otherEntry = true;
                        break;
                                        }
                                    }
                                    if (otherEntry == true) {
                                        setState(ctrl, SAVE_WAIT_PLAYERS);
                                        return;
                                    }
                                    setState(ctrl, SAVE_ASK_CONTINUE);
                                    return;
                                }
                                setState(ctrl, SAVE_ASK_CONTINUE);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_SELECT_CARD:
                    switch (ctrl->_st1) {
                    case 0:
                        switch (ctrl->_st2) {
                        case 0:
                            common->removeAccessPlayer(ram->getRamNo());
                            selSlot->init();
                            setState(selSlot, 0);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (selSlot->open(-1) == 1) {
                                mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x24));
                                setState(selSlot, 1);
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (selSlot->updateSelection(common->getFlagWork()->get(ram->getRamNo())->_isCtrl, 1) == 1) {
                                if (selSlot->_isReOpenReq == true) {
                                    nextStep(ctrl);
                                    return;
                                }
                                if (selSlot->_isCansel == true) {
                                    nextStep(ctrl);
                                    return;
                                }
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case 1:
                            switch (ctrl->_st3) {
                            case 0:
                                mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x04));
                                common->startUtilFor(ram->getRamNo(), STAGE_CARD_ACCESS);
                                NextTick(ctrl);
                                return;
                            case 1:
                                switch (common->getFlagWork()->get(ram->getRamNo())->_utilReturn) {
                                case 0:
                                    nextStep(ctrl);
                                    return;
                                case 1:
                                case 2:
                                    mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x24));
                                    selSlot->publishCursor();
                                    setStep(ctrl, 1);
                                    return;
                                case 4:
                                    mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x24));
                                    selSlot->publishCursor();
                                    setStep(ctrl, 1);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            setState(selSlot, 2);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (selSlot->close() == 1) {
                                if (selSlot->_isReOpenReq == true) {
                                    setState(ctrl, SAVE_SELECT_CARD);
                                    return;
                                }
                                if (selSlot->_isCansel == true) {
                                    setState(ctrl, SAVE_ASK);
                                    return;
                                }
                                setState(ctrl, SAVE_PREPARE_DATA);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_PREPARE_DATA:
                    switch (ctrl->_st1) {
                    case 0:
                        dataSel->init(ram->getRamNo(), 1);
                        nextStep(ctrl);
                        return;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (dataSel->openSaveArea(0) == 1) {
                                setState(ctrl, SAVE_SELECT_DATA);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_SELECT_DATA:
                    switch (ctrl->_st1) {
                    case 0x0:
                        if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == true) {
                            setStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        case 0:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (dataSel->updateSelection(0) == 1) {
                                if (dataSel->_isCancel != false) {
                                    nextSubStep(ctrl);
                                    return;
                                }
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case 3:
                            if (dataSel->closeAll(0) == 1) {
                                setState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x1:
                        switch (ctrl->_st2) {
                        case 0x0:
                            common->startUtilFor(ram->getRamNo(), STAGE_SAVE_DATA);
                            nextSubStep(ctrl);
                            return;
                        case 0x1:
                            switch (common->getFlagWork()->get(ram->getRamNo())->_utilReturn) {
                            case 0:
                                ctrl->_isOneSave = true;
                                nextStep(ctrl);
                                return;
                            case 1:
                                setSubStep(ctrl, 0x32);
                                return;
                            case 3:
                                selSlot->_isSelect = false;
                                setStep(ctrl, 0);
                                return;
                            case 2:
                                setSubStep(ctrl, 0x32);
                                return;
                            }
                            break;
                        case 0x32:
                            setState(selSlot, 2);
                            nextSubStep(ctrl);
                            return;
                        case 0x33:
                            if (selSlot->close() == 1) {
                                setStep(ctrl, 0x64);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x2:
                        if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == true) {
                            setStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        default:
                        case 0:
                            mesWin->requestPrompt(TextId(ram, 0x50B));
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x50D), 0);
                            nextSubStep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    setSubStep(ctrl, 5);
                                    return;
                                case 1:
                                    setSubStep(ctrl, 4);
                                    return;
                                }
                            }
                            break;
                        case 4:
                            switch (ctrl->_st3) {
                            case 0:
                                dataSel->clearStatesFrom(0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (dataSel->openAreaCursor(0) == 1) {
                                    setState(ctrl, SAVE_SELECT_DATA);
                                    return;
                                }
                                break;
                            }
                            break;
                        case 5:
                            switch (ctrl->_st3) {
                            case 0:
                                common->removeAccessPlayer(ram->getRamNo());
                                dataSel->clearStatesFrom(0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (dataSel->closeSaveArea(0) == 1) {
                                    if (ram->getRamNo() == 0) {
                                        otherEntry = false;
                                        for (int player = 1; player < 4; player++) {
                                            if (common->getFlagWork()->get(player)->_isEntry == 1) {
                                                otherEntry = true;
                                                break;
                                            }
                                        }
                                        if (otherEntry == true) {
                                            setState(ctrl, SAVE_WAIT_PLAYERS);
                                            return;
                                        }
                                        setState(ctrl, SAVE_ASK_CONTINUE);
                                        return;
                                    }
                                    setState(ctrl, SAVE_ASK_CONTINUE);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                        break;
                    case 0x64:
                        switch (ctrl->_st2) {
                        case 0:
                            mesWin->cancel();
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (dataSel->closeAll(0) == 1) {
                                setState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK_CONTINUE:
                    switch (ctrl->_st1) {
                    case 0:
                    default:
                        switch (ctrl->_st2) {
                        case 0:
                            mesWin->requestPrompt(TextId(ram, 0x50E));
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x510), 0);
                            nextSubStep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    setState(ctrl, SAVE_WAIT_PLAYERS);
                                    return;
                                case 1:
                                    nextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        }
                    break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (ctrl->_isOneSave == true) {
                                setSubStep(ctrl, 4);
                                return;
                            }
                            mesWin->requestPrompt(TextId(ram, 0x527));
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x529), 1);
                            nextSubStep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    setSubStep(ctrl, 4);
                                    return;
                                case 1:
                                    setSubStep(ctrl, 5);
                                    return;
                                }
                            }
                            break;
                        case 4:
                            switch (ctrl->_st3) {
                            case 0:
                                (degiStates->_statDataList->get(0))->requestClose(1);
                                comMdl->close(ram->getRamNo(), "j_chrselmesswin", "SQ_CLOSE", 1);
                                mesWin->requestClose();
                                NextTick(ctrl);
                                return;
                            case 1:
                                if (((degiStates->_statDataList->get(0))->update() == 1) && (comMdl->isCloseQueueEmpty() == 1)) {
                                    setState(ctrl, SAVE_DONE);
                                    common->getFlagWork()->get(ram->getRamNo())->_isEntry = false;
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                                    return;
                                }
                                break;
                            }
                            break;
                        case 5:
                            switch (ctrl->_st3) {
                            case 0:
                                (degiStates->_statDataList->get(0))->requestClose(0);
                                NextTick(ctrl);
                                return;
                            case 1:
                                if ((degiStates->_statDataList->get(0))->update() == 1) {
                                    setState(ctrl, SAVE_ASK);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                    break;
                    }
                    break;
                case SAVE_WAIT_PLAYERS:
                    switch (ctrl->_st1) {
                    case 0: {
                        common->getFlagWork()->get(ram->getRamNo())->_isRdy = true;
                        int ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                mesWin->requestMessage(TextId(ram, 0x51D));
                                setStep(ctrl, 3);
                                return;
                            }
                            mesWin->requestMessage(TextId(ram, 0x530));
                            nextStep(ctrl);
                            return;
                        }
                        mesWin->requestMessage(PlayerTextId(ramNo, 0x530));
                        nextStep(ctrl);
                        return;
                    }
                    case 1:
                        switch (ctrl->_st3) {
                        case 0:
                            if (ram->getRamNo() == 0) {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    setStep(ctrl, 3);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                                    nextStep(ctrl);
                                    return;
                                }
                            } else {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    mesWin->requestMessage(TextId(ram, 0x51F));
                                    NextTick(ctrl);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                                    nextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        case 1:
                            if (AllEntriesReady(common->getFlagWork()) == 0) {
                                mesWin->requestMessage(TextId(ram, 0x530));
                                ctrl->_st3 = 0;
                                return;
                            }
                            if (padTrigger & PAD_CIRCLE) {
                                common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            (degiStates->_statDataList->get(0))->requestClose(2);
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if ((degiStates->_statDataList->get(0))->update() == 1) {
                                setState(ctrl, SAVE_ASK);
                                return;
                            }
                            break;
                        }
                        break;
                    case 3:
                        switch (ctrl->_st2) {
                        case 0:
                            mesWin->requestMessage(TextId(ram, 0x51D));
                            nextSubStep(ctrl);
                            return;
                        case 1:
                            if (padTrigger & PAD_CIRCLE) {
                                common->getFlagWork()->get(ram->getRamNo())->_isRdy = false;
                                setStep(ctrl, 2);
                                return;
                            }
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                if (padTrigger & PAD_START) {
                                    common->_intfStat = 3;
                        BlockPads(common->getFlagWork());
                                    nextSubStep(ctrl);
                                    return;
                                }
                            } else {
                                mesWin->requestMessage(TextId(ram, 0x530));
                                setStep(ctrl, 1);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_DONE:
                    switch (ctrl->_st1) {
                    case 0: {
                        int ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            mesWin->requestMessage(PlayerTextId(ramNo, 0x51F));
                            common->_intfStat = 3;
                        BlockPads(common->getFlagWork());
                        }
                        nextStep(ctrl);
                        return;
                    }
                    case 1:
                        break;
                    }
                    break;
                }
            }
            break;
        }
        case STAGE_CLOSE:
            switch (common->getFlagWork()->get(ram->getRamNo())->_sysStat1) {
            case 0:
                switch (ctrl->_st0) {
                case SAVE_DONE:
                default:
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), 1);
                    break;
                case SAVE_WAIT_PLAYERS:
                    comMdl->close(ram->getRamNo(), "j_chrselmesswin", "SQ_CLOSE", 1);
                    mesWin->requestClose();
                    (degiStates->_statDataList->get(0))->requestConfirmClose();
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), 2);
                    break;
                }
                comMdl->close(ram->getRamNo(), "j_chrselbase", "SQ_CLOSE", 1);
                return;
            case 1:
                if (comMdl->isCloseQueueEmpty() == 1) {
                    common->getFlagWork()->get(ram->getRamNo())->_isClose = true;
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), 3);
                    return;
                }
                break;
            case 2:
                if (((degiStates->_statDataList->get(0))->update() == 1) && (comMdl->isCloseQueueEmpty() == 1)) {
                    common->getFlagWork()->get(ram->getRamNo())->_isClose = true;
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), 3);
                    return;
                }
                break;
            case 3:
                break;
            }
            break;
        case STAGE_SAVE_DATA: {
            beNDMWLoadSavePlWork *selectWork = common->getFlagWork()->get(ram->getRamNo());
            switch (selectWork->_sysStat1) {
            case 0x0:
                switch (selectWork->_sysStat2) {
                case 0:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case 1:
                    if (dataSel->showSelectedStatus(0) == 1) {
                        nextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case 0x1:
                switch (selectWork->_sysStat2) {
                default:
                    if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == true) {
                        setStageStep(selectWork, 0x64);
                        return;
                    }
                    switch (selectWork->_sysStat3) {
                    case 0:
                        if (selectWork->_haveSaveData->_saveDataList->get(dataSel->_svDataSelPoint)->_isUse == 0) {
                            mesWin->requestPrompt(TextId(ram, 0x508));
                        } else {
                            mesWin->requestPrompt(TextId(ram, 0x505));
                        }
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (mesWin->getIsCtrl() == 0) {
                            NextStageTick(selectWork);
                            return;
                        }
                        break;
                    case 2:
                        if (selectWork->_haveSaveData->_saveDataList->get(dataSel->_svDataSelPoint)->_isUse == true) {
                            mesWin->requestQuestion(TextId(ram, 0x50A), 0);
                        } else {
                            mesWin->requestQuestion(TextId(ram, 0x507), 0);
                        }
                        NextStageTick(selectWork);
                        return;
                    case 3:
                        if (mesWin->getIsCtrl() == 0) {
                            nextStageSubStep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case 1:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        dataSel->clearStatesFrom(0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (mesWin->getCurPoint() == 0) {
                            if (dataSel->closeStatusWindows(0) == 1) {
                                nextStageSubStep(selectWork);
                                return;
                            }
                        } else if (dataSel->restoreSaveArea(0) == 1) {
                            nextStageSubStep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case 2:
                    switch (mesWin->getCurPoint()) {
                    case 0:
                        nextStageStep(selectWork);
                        mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x0B));
                        return;
                    case 1:
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case 3:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        dataSel->clearStatesFrom(0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if (dataSel->openAreaCursor(0) == 1) {
                            setStage(selectWork, STAGE_UTIL_DONE);
                            selectWork->_utilReturn = 3;
                            return;
                        }
                        break;
                    }
                    break;
                }
                break;
            case 0x2:
                switch (selectWork->_sysStat2) {
                case 0:
                    switch (selectWork->_sysStat3) {
                    case 0:
                        _system_->_isResetEnable = false;
                        selSlot->reset();
                        setState(selSlot, 0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                            NextStageTick(selectWork);
                            return;
                        }
                        if (selSlot->open(-1) == 1) {
                            nextStageSubStep(selectWork);
                            return;
                        }
                        break;
                    case 2:
                        if (selSlot->open(-1) == 1) {
                            common->getMcUtilCtrl()->_result = 0xC;
                            _system_->_isResetEnable = true;
                            setStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                        break;
                    }
                    break;
                case 1:
                    switch (common->stepCheckMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3)) {
                    case 0:
                        break;
                    case 1:
                        nextStageSubStep(selectWork);
                        return;
                    case 2:
                        switch (common->getMcUtilCtrl()->_result) {
                        case 0xC:
                        _system_->_isResetEnable = true;
                        setStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = true;
                            setStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                    }
                    break;
                case 2:
                    switch (common->stepWriteSaveData(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, dataSel->_svDataSelPoint, 3)) {
                    case 0:
                        break;
                    case 1:
                        nextStageStep(selectWork);
                        return;
                    case 2:
                        switch (common->getMcUtilCtrl()->_result) {
                        case 0xC:
                        _system_->_isResetEnable = true;
                        setStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = true;
                            setStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                    }
                    break;
                }
                break;
            case 0x3:
                if ((selectWork->_sysStat3 == 0) && ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1)) {
                    selectWork->_sysStat3 = 1;
                }
                switch (selectWork->_sysStat2) {
                case 0:
                    _system_->_isResetEnable = true;
                    setState(selSlot, 2);
                    nextStageSubStep(selectWork);
                    return;
                case 1:
                    if (selSlot->close() == 1) {
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case 2:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case 3:
                    if (dataSel->openSlotSaveArea(0) == 1) {
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case 4:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case 5:
                    if (dataSel->showAccessPlayers(0) == 1) {
                        if (selectWork->_sysStat3 == 0) {
                            setStage(selectWork, STAGE_UTIL_DONE);
                            selectWork->_utilReturn = 0;
                            return;
                        }
                        nextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case 0x4:
                switch (selectWork->_sysStat3) {
                case 0:
                    mesWin->requestPrompt(TextId(ram, 0x50B));
                    NextStageTick(selectWork);
                    return;
                case 1:
                    if (mesWin->getIsCtrl() == 0) {
                        setStageStep(selectWork, 0x64);
                        return;
                    }
                    break;
                }
                break;
            case 0x64:
                switch (selectWork->_sysStat2) {
                case 0:
                    mesWin->cancel();
                    nextStageSubStep(selectWork);
                    dataSel->clearStatesFrom(0);
                    return;
                case 1:
                    if (dataSel->closeAll(0) == 1) {
                        setStage(selectWork, STAGE_UTIL_DONE);
                        selectWork->_utilReturn = 2;
                        return;
                    }
                    break;
                }
                break;
            }
            break;
        }
        case STAGE_CARD_ACCESS: {
            beNDMWLoadSavePlWork *cardWork = common->getFlagWork()->get(ram->getRamNo());
            switch (cardWork->_sysStat1) {
            case 0:
                switch (common->stepCheckMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    setStageStep(cardWork, 5);
                    return;
                case 2:
                    switch (common->getMcUtilCtrl()->_result) {
                    case 2:
                        setStageStep(cardWork, 5);
                        return;
                    case 4:
                    case 3:
                        setStageStep(cardWork, 1);
                        return;
                    case 7:
                        setStageStep(cardWork, 3);
                        return;
                    case 12:
                        setStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    default:
                        setStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    }
                    break;
                }
                break;
            case 1:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                noticeText = -1;
                questionText = -1;
                switch (common->_kindHard) {
                case 0:
                    noticeText = TextId(ram, 0x1000);
                    questionText = TextId(ram, 0x1002);
                    break;
                case 1:
                    noticeText = TextId(ram, 0x2000);
                    questionText = TextId(ram, 0x2002);
                    break;
                case 2:
                    noticeText = TextId(ram, 0x3000);
                    questionText = TextId(ram, 0x3002);
                    break;
                }
                switch (common->stepNoticeQuestion(ram->getRamNo(), mesWin, noticeText, questionText, 0, 3)) {
                case 0:
                    break;
                case 1:
                    setStageStep(cardWork, 2);
                    return;
                case 2:
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 2:
                switch (cardWork->_sysStat2) {
                case 0:
                    _system_->_isResetEnable = false;
                    nextStageSubStep(cardWork);
                    return;
                case 1: {
                    int result = common->stepCreateSaveFile(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        setStageStep(cardWork, 5);
                        break;
                    case 2:
                        switch ((common->getMcUtilCtrl()->_result) - 3) {
                        case 4:
                            setStageStep(cardWork, 3);
                            break;
                        case 6:
                        case 7:
                            setStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 1;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 5:
                        case 8:
                        case 9:
                        default:
                            setStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 1;
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = true;
                        return;
                    }
                    break;
                }
                }
                break;
            case 3:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                noticeText = -1;
                questionText = -1;
                switch (common->_kindHard) {
                case 0:
                    noticeText = TextId(ram, 0x1005);
                    questionText = TextId(ram, 0x1007);
                    break;
                case 1:
                    noticeText = TextId(ram, 0x2005);
                    questionText = TextId(ram, 0x2007);
                    break;
                case 2:
                    noticeText = TextId(ram, 0x3005);
                    questionText = TextId(ram, 0x3007);
                    break;
                }
                switch (common->stepNoticeQuestion(ram->getRamNo(), mesWin, noticeText, questionText, 1, 3)) {
                case 0:
                    break;
                case 1:
                    setStageStep(cardWork, 4);
                    return;
                case 2:
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 4:
                switch (cardWork->_sysStat2) {
                case 0:
                    mesWin->requestMessage(HardTextId(ram, common->_kindHard, 0x08));
                    _system_->_isResetEnable = false;
                    nextStageSubStep(cardWork);
                    return;
                case 1: {
                    int result = common->stepFormatMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        setStageStep(cardWork, 1);
                        break;
                    case 2:
                        switch ((common->getMcUtilCtrl()->_result) - 3) {
                        case 9:
                            setStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 2;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                        default:
                            cardWork->_utilReturn = 2;
                            setStage(cardWork, STAGE_UTIL_ERROR);
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = true;
                        return;
                    }
                    break;
                }
                }
                break;
            case 5: {
                beNDMWLoadSlotPlayer *slotPlayer = 0;
                for (int slot = 0; slot < common->getSlotSaveData()->getCount(); slot++) {
                    beNDMWLoadSlotPlayer *candidate = common->_slotSaveData->get(slot);
                    if (candidate->_connectNO == selSlot->_mcSelPoint) {
                        slotPlayer = common->_slotSaveData->get(slot);
                        break;
                    }
                }
                if (slotPlayer == 0) {
                    if (common->getMcUtilCtrl()->_isUseUtil != 0) {
                        nextStageStep(cardWork);
                        return;
                    }
                } else {
                    slotPlayer->_accessPlList->append(ram->getRamNo());
                    cardWork->_haveSaveData = slotPlayer;
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                }
                break;
            }
            case 6:
                switch (common->stepReadMedia(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                case 2:
                    switch ((common->getMcUtilCtrl()->_result) - 3) {
                    case 4:
                        setStageStep(cardWork, 3);
                        return;
                    case 6:
                    case 7:
                        setStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    case 5:
                        nextStageStep(cardWork);
                        return;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 8:
                    case 9:
                    default:
                        setStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    }
                    break;
                }
                break;
            case 7:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                switch (cardWork->_sysStat2) {
                case 0:
                    mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x2B));
                    nextStageSubStep(cardWork);
                    return;
                case 1:
                    if (mesWin->getIsCtrl() == 0) {
                        nextStageSubStep(cardWork);
                        return;
                    }
                    break;
                case 2:
                    mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x2C));
                    nextStageSubStep(cardWork);
                    return;
                case 3:
                    if (mesWin->getIsCtrl() == 0) {
                        nextStageSubStep(cardWork);
                        return;
                    }
                    break;
                case 4:
                    mesWin->requestQuestion(HardTextId(ram, common->_kindHard, 0x2D), 0);
                    nextStageSubStep(cardWork);
                    return;
                case 5:
                    if (mesWin->getIsCtrl() == 0) {
                        switch (mesWin->getCurPoint()) {
                        case 0:
                            nextStageSubStep(cardWork);
                            return;
                        case 1:
                            cardWork->_utilReturn = 1;
                            setStage(cardWork, STAGE_UTIL_DONE);
                            return;
                        }
                    }
                    break;
                case 6: {
                    {
                    igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                    igSmartPointer<beNDMWLoadSlotPlayer> newSlotPlayer = beNDMWLoadSlotPlayer::_instantiateRefFromPool(pool);
                    for (int degiIndex = 0; degiIndex < 4; degiIndex++) {
                        {
                        igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                        igSmartPointer<beNDMWDegiData> degiData = beNDMWDegiData::_instantiateRefFromPool(pool);
                        newSlotPlayer->_saveDataList->append(degiData);
                        }
                    }
                    for (int degiIndex = 0; degiIndex < 4; degiIndex++) {
                        newSlotPlayer->_saveDataList->get(degiIndex)->_isUse = 0;
                    }
                    newSlotPlayer->_connectNO = selSlot->_mcSelPoint;
                    newSlotPlayer->_accessPlList->append(ram->getRamNo());
                    common->_slotSaveData->append(newSlotPlayer);
                    cardWork->_haveSaveData = newSlotPlayer;
                    }
                    cardWork->_utilReturn = 0;
                    setStage(cardWork, STAGE_UTIL_DONE);
                    return;
                }
                }
                break;
            }
            break;
        }
        case STAGE_UTIL_ERROR: {
            /* matching construct: without the cast 14 words differ */
            beNDMWLoadSavePlWork *errorWork = (beNDMWLoadSavePlWork *)common->getFlagWork()->get(ram->getRamNo());
            if (common->_kindHard == 2) {
                selSlot->updateSelection(0, 0);
            }
            switch (errorWork->_sysStat1) {
            case 0:
            switch (errorWork->_sysStat2) {
            case 0: {
                beNDMWMcUtilCtrl *mcUtil = common->getMcUtilCtrl();
                if (mcUtil->_isFormatRun == 1) {
                    if (mcUtil->_result == 0xC) {
                        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                    } else {
                        selSlot->refreshSlotMarks(-1);
                    }
                    mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x0E));
                } else if (mcUtil->_slot->get(selSlot->_mcSelPoint)->_isConnect == true) {
                    int cardResult = common->getMcUtilCtrl()->_result;
                    if (common->_kindHard != 2) {
                        if (cardResult == 0xC) {
                            selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                        } else {
                            selSlot->refreshSlotMarks(-1);
                        }
                    }
                    switch (cardResult - 3) {
                    case 4:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x12));
                        break;
                    case 6:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x14));
                        break;
                    case 7:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x15));
                        break;
                    case 2:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x10));
                        break;
                    case 3:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x11));
                        break;
                    case 5:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x13));
                        break;
                    case 9:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x16));
                        break;
                    case 1:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x0F));
                        break;
                    case 0:
                    case 8:
                    default:
                        mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x0E));
                        break;
                    }
                } else {
                    if (common->_kindHard != 2) {
                        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                    }
                    mesWin->requestPrompt(HardTextId(ram, common->_kindHard, 0x16));
                }
                nextStageSubStep(errorWork);
                return;
            }
            case 1:
                if (mesWin->getIsCtrl() == 0) {
                    errorWork->_utilReturn = 1;
                    setStage(errorWork, STAGE_UTIL_DONE);
                    return;
                }
                break;
            }
            break;
            }
            break;
        }
        case STAGE_UTIL_DONE:
            for (int index = 0; index < 4; index++) {
                setStage(common->getFlagWork()->get(index), STAGE_RESUME);
            }
            return;
        case STAGE_RESUME:
            mesWin->endSystemMessage();
            setStage(common->getFlagWork()->get(ram->getRamNo()), 0);
            common->getFlagWork()->get(ram->getRamNo())->_isCtrl = 1;
            break;
        }
    }
}

igMetaObject *beNDMWSaveIntf::getInfoMeta()
{
    return beNDMWSaveIntfInfo::getClassMeta();
}

void beNDMWSaveIntf::onAddRam(beBaseInfoRam *ram) {
    _messenger->registerReceiverFromInfo(ram, "SAVEINTF_ALL");
    _messenger->registerReceiver(ram, "SAVEINTF", 0, ram->_ramNo);
}

bool beNDMWSaveIntf::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    unsigned int command = _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    if (command == GENERATE) {
        if (ram->_dataList == 0) {
            igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
            ram->_dataList = list;
            beSystem *system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
            _system_ = system;
            {
                igSmartPointer<beNDMWSaveIntfCtrlData> ctrlData = beNDMWSaveIntfCtrlData::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(ctrlData);
                ctrlData->_isRun = true;
                if (ram->_ramNo == 0) {
                    ctrlData->_isRdy = false;
                    ctrlData->_isEntry = true;
                    ctrlData->_isCtrl = true;
                } else {
                    ctrlData->_isRdy = false;
                    ctrlData->_isEntry = false;
                    ctrlData->_isCtrl = true;
                }
            }
            _messenger->sendNamed("SAVECTRL", 0, 0, "GETCOMMON");
            ram->_dataList->append((beBaseInfoData *)_messenger->getObject(0));
            {
                igSmartPointer<beNDMWLoadIntf2TextOrder> textOrder = beNDMWLoadIntf2TextOrder::_instantiateRefFromPool(userPool(this));
                textOrder->_messenger = _messenger;
                textOrder->_lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
                ram->_dataList->append(textOrder);
            }
            {
                igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> model = beNDMWLoadIntf2ComMdlCtrl::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(model);
                model->_messenger = _messenger;
                int player = ram->_ramNo;
                beNDMWLoadIntf2ComMdlCtrl *modelCtrl = model;
                float y;
                float z = g_saveModelPlacement[player].z;
                y = g_saveModelPlacement[player].y;
                float x = g_saveModelPlacement[player].x;
                modelCtrl->_pos.set(x, y, z);
            }
            {
                igSmartPointer<beNDMWLoadIntf2MesWin> window = beNDMWLoadIntf2MesWin::_instantiateRefFromPool(userPool(this));
                window->_ramNo = ram->_ramNo;
                window->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                window->_padManager = padManager;
                ram->_dataList->append(window);
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                window->_textOrder = textOrder;
            }
            {
                igSmartPointer<beNDMWLoadIntf2SelSlot> slots = beNDMWLoadIntf2SelSlot::_instantiateRefFromPool(userPool(this));
                slots->_ramNo = ram->_ramNo;
                slots->_messenger = _messenger;
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                slots->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                slots->_comMdlCtrl = comMdlCtrl;
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                slots->_textOrder = textOrder;
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                slots->_commonIntf = commonIntf;
                ram->_dataList->append(slots);
            }
            {
                igSmartPointer<beNDMWLoadIntf2DegiStateCtrl> stateCtrl = beNDMWLoadIntf2DegiStateCtrl::_instantiateRefFromPool(userPool(this));
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> upperState = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrderObj = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    upperState.p->init(ram->_ramNo, commonIntf, textOrderObj, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), _messenger, 0);
                    stateCtrl->_statDataList->append(upperState);
                }
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> lowerState = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrderObj = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    lowerState.p->init(ram->_ramNo, commonIntf, textOrderObj, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), _messenger, 1);
                    stateCtrl->_statDataList->append(lowerState);
                }
                ram->_dataList->append(stateCtrl);
            }
            {
                igSmartPointer<beNDMWLoadIntf2DataSelIntf> dataSel = beNDMWLoadIntf2DataSelIntf::_instantiateRefFromPool(userPool(this));
                bePadManager *padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
                dataSel->_padManager = padManager;
                beNDMWLoadIntf2ComMdlCtrl *comMdlCtrl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
                dataSel->_comMdlCtrl = comMdlCtrl;
                beNDMWLoadIntf2TextOrder *textOrder = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                dataSel->_textOrder = textOrder;
                beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                dataSel->_commonIntf = commonIntf;
                beNDMWLoadIntf2MesWin *mesWin = (beNDMWLoadIntf2MesWin *)ram->getData("MESWIN");
                dataSel->_mesWin = mesWin;
                beNDMWLoadIntf2DegiStateCtrl *statDisp = (beNDMWLoadIntf2DegiStateCtrl *)ram->getData("DEGISTATECTRL");
                dataSel->_statDisp = statDisp;
                ram->_dataList->append(dataSel);
            }
        }
        return true;
    }
    if (ram->_dataList == 0) {
        return true;
    }
    beNDMWSaveIntfCtrlData *ctrl = (beNDMWSaveIntfCtrlData *)ram->getData("CTRL");
    switch (command) {
    case LINKCOMMON:
        ram->_dataList->append((beBaseInfoData *)_messenger->getObject(0));
        return true;
    case ISENTRY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isEntry == true) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return true;
    case ISRDY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isRdy == true) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return true;
    case ONCTRL:
        ctrl->_isCtrl = true;
        return true;
    case OFFCTRL:
        ctrl->_isCtrl = false;
        return true;
    case SETSELECT_DATA:
        {
            beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
            if (common->_flagWork->get(ram->_ramNo)->_isRdy != true) {
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(ram->_ramNo);
                _messenger->dispatchSelected("GAMEREMOVE");
            }
        }
        return true;
    default:
        return false;
    }
}
}
}
