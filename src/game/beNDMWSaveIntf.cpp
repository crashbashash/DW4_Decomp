#include "dw4/support/reflected.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"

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
static inline void EnterState(beNDMWSaveIntfCtrlData *c, int state) { c->_st0 = state; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
static inline void NextStep(beNDMWSaveIntfCtrlData *c) { c->_st1 = c->_st1 + 1; c->_st3 = 0; c->_st2 = 0; }
static inline void SetStep(beNDMWSaveIntfCtrlData *c, int step) { c->_st1 = step; c->_st3 = 0; c->_st2 = 0; }
static inline void NextSubstep(beNDMWSaveIntfCtrlData *c) { c->_st2 = c->_st2 + 1; c->_st3 = 0; }
static inline void SetSubstep(beNDMWSaveIntfCtrlData *c, int substep) { c->_st2 = substep; c->_st3 = 0; }
static inline void NextTick(beNDMWSaveIntfCtrlData *c) { c->_st3 = c->_st3 + 1; }
static inline void EnterSlotState(beNDMWLoadIntf2SelSlot *c, int state) { c->_st0 = state; c->_st3 = 0; c->_st2 = 0; c->_st1 = 0; }
static inline void EnterStage(beNDMWLoadSavePlWork *w, int stage) { w->_sysStat0 = stage; w->_sysStat3 = 0; w->_sysStat2 = 0; w->_sysStat1 = 0; }
static inline void NextStageStep(beNDMWLoadSavePlWork *w) { w->_sysStat1 = w->_sysStat1 + 1; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void SetStageStep(beNDMWLoadSavePlWork *w, int step) { w->_sysStat1 = step; w->_sysStat3 = 0; w->_sysStat2 = 0; }
static inline void NextStageSubstep(beNDMWLoadSavePlWork *w) { w->_sysStat2 = w->_sysStat2 + 1; w->_sysStat3 = 0; }
static inline void SetStageSubstep(beNDMWLoadSavePlWork *w, int substep) { w->_sysStat2 = substep; w->_sysStat3 = 0; }
static inline void NextStageTick(beNDMWLoadSavePlWork *w) { w->_sysStat3 = w->_sysStat3 + 1; }
static inline int TextId(const beBaseInfoRam *host, int token) { return (host->_ramNo << 0x10) | token; }
static inline int PlayerTextId(int player, int token) { return (player << 0x10) | token; }

namespace Gap {
namespace Bec {

void beNDMWSaveIntf::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

void beNDMWSaveIntf::updateRam(beBaseInfoRam *ram) {
    beNDMWSaveIntfCtrlData *ctrl;
    beNDMWLoadIntf2ComMdlCtrl *comMdl;
    beNDMWLoadIntf2MesWin *mesWin;
    beNDMWLoadIntf2SelSlot *selSlot;
    beNDMWLoadCtrl2CommonIntf *common;
    beNDMWLoadIntf2DegiStateCtrl *degiStates;
    beNDMWLoadIntf2DataSelIntf *dataSel;
    int padTrigger;
    bool countdownDone;
    int remaining;
    int player;
    bool otherEntry;
    int index;
    int ramNo;
    int degiNo;
    beNDMWLoadSavePlWork *work;
    int result;
    void *playerData;
    int degiIndex;
    int textId;
    int noticeText;
    int questionText;
    int slot;
    beNDMWMcUtilCtrl *mcUtil;
    beNDMWLoadSavePlWork *errorWork;
    int cardResult;
    beNDMWLoadSavePlWork *selectWork;
    beNDMWLoadSavePlWork *cardWork;
    beNDMWLoadSavePlWork *waitWork;
    beNDMWLoadSlotPlayer *slotPlayer;

    if (ram->_dataList != 0) {
        ctrl = (beNDMWSaveIntfCtrlData *)ram->getData("CTRL");
        comMdl = (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL");
        mesWin = (beNDMWLoadIntf2MesWin *)ram->getData("MESWIN");
        selSlot = (beNDMWLoadIntf2SelSlot *)ram->getData("SELSLOT");
        common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
        degiStates = (beNDMWLoadIntf2DegiStateCtrl *)ram->getData("DEGISTATECTRL");
        dataSel = (beNDMWLoadIntf2DataSelIntf *)ram->getData("DATASELINTF");
        comMdl->poll();
        mesWin->update();
        padTrigger = 0;
        if (common->getFlagWork()->get(ram->getRamNo())->_isCtrl == 1) {
            padTrigger = _padManager->getPadForPlayer(ram->getRamNo())->_trigger;
        }
        switch (common->getFlagWork()->get(ram->getRamNo())->_sysStat0) {
        case STAGE_WAIT_UTIL:
            countdownDone = 0;
            switch ((common->getFlagWork()->get(ram->getRamNo())->_sysStat1)) {
            case 0:
                mesWin->requestSystemMessage(TextId(ram, 0x51C));
                SetStageStep(common->getFlagWork()->get(ram->getRamNo()), 1);
                break;
            case 1:
                waitWork = common->getFlagWork()->get(ram->getRamNo());
                remaining = waitWork->_sysCount0 - 1;
                waitWork->_sysCount0 = remaining;
                if (remaining <= 0) {
                    common->getFlagWork()->get(ram->getRamNo())->_sysCount0 = 0;
                    countdownDone = 1;
                }
                break;
            }
            if (countdownDone != 1) {
            case STAGE_DIALOGUE:
                switch (ctrl->_st0) {
                case SAVE_OPEN:
                    switch (ctrl->_st1) {
                    default: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselbase", "SQ_OPEN", comMdl->_pos, 1);
                        NextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            NextStep(ctrl);
                            return;
                        }
                        break;
                    case 2:
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(ram->getRamNo());
                        _messenger->dispatchSelected("GETPLAYER");
                        playerData = _messenger->getObject(0);
                        if (*(unsigned char *)((char *)(((beDataObjList *)playerData)->searchBool("ISUSE")) + 12) == 1) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->dispatchSelected("CURRENT2BASE");
                            (common->getGameUseData()->get(ram->getRamNo()))->loadFromProperties((int)playerData);
                            EnterState(ctrl, SAVE_OPEN_WINDOW);
                            common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
                            common->getFlagWork()->get(ram->getRamNo())->_isEntry = 1;
                            return;
                        }
                        if (ram->getRamNo() == 0) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->appendString(g_playerModelRow[0].model);
                            _messenger->appendString("\202\305\202\316\202\301\202\255\202\361");
                            _messenger->dispatchSelected("GAMESTART");
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->dispatchSelected("GETPLAYER");
                            playerData = _messenger->getObject(0);
                            (common->getGameUseData()->get(ram->getRamNo()))->loadFromProperties((int)playerData);
                            return;
                        }
                        common->getFlagWork()->get(ram->getRamNo())->_isEntry = 0;
                        EnterState(ctrl, SAVE_DONE);
                        return;
                        break;
                    }
                    break;
                case SAVE_OPEN_WINDOW:
                    switch (ctrl->_st1) {
                    case 0: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselmesswin", "SQ_OPEN", comMdl->_pos, 1);
                        mesWin->requestOpen();
                        NextStep(ctrl);
                        return;
                    }
                    case 1:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            mesWin->requestMesErase();
                            EnterState(ctrl, SAVE_ASK);
                            return;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK:
                    switch (ctrl->_st1) {
                    default:
                        mesWin->requestQuestion(TextId(ram, 0x502), 0);
                        NextStep(ctrl);
                        return;
                    case 1:
                        if (mesWin->getIsCtrl() == 0) {
                            switch (mesWin->getCurPoint()) {
                            case 0:
                                EnterState(ctrl, SAVE_SELECT_CARD);
                                return;
                            case 1:
                                NextStep(ctrl);
                                return;
                            }
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            degiNo = ram->getRamNo();
                            (degiStates->_statDataList->get(0))->requestOpen(1, degiNo);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if ((degiStates->_statDataList->get(0))->update() == 1) {
                                if (ram->getRamNo() == 0) {
                                    player = 1;
                                    otherEntry = 0;
                                    do {
                                        if (common->getFlagWork()->get(player)->_isEntry == 1) {
                                            otherEntry = 1;
                        break;
                                        }
                                        player += 1;
                                    } while (player < 4);
                                    if ((otherEntry & 0xFF) == 1) {
                                        EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                        return;
                                    }
                                    EnterState(ctrl, SAVE_ASK_CONTINUE);
                                    return;
                                }
                                EnterState(ctrl, SAVE_ASK_CONTINUE);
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
                            EnterSlotState(selSlot, 0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (selSlot->open(-1) == 1) {
                                textId = -1;
                                switch (common->_kindHard) {
                                case 0:
                                    textId = TextId(ram, 0x1024);
                                    break;
                                case 1:
                                    textId = TextId(ram, 0x2024);
                                    break;
                                case 2:
                                    textId = TextId(ram, 0x3024);
                                    break;
                                }
                                mesWin->requestMessage(textId);
                                EnterSlotState(selSlot, 1);
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (selSlot->updateSelection(common->getFlagWork()->get(ram->getRamNo())->_isCtrl, 1) == 1) {
                                if (selSlot->_isReOpenReq == 1) {
                                    NextStep(ctrl);
                                    return;
                                }
                                if (selSlot->_isCansel == 1) {
                                    NextStep(ctrl);
                                    return;
                                }
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 1:
                            switch (ctrl->_st3) {
                            case 0:
                                textId = -1;
                                switch (common->_kindHard) {
                                case 0:
                                    textId = TextId(ram, 0x1004);
                                    break;
                                case 1:
                                    textId = TextId(ram, 0x2004);
                                    break;
                                case 2:
                                    textId = TextId(ram, 0x3004);
                                    break;
                                }
                                mesWin->requestMessage(textId);
                                common->startUtilFor(ram->getRamNo(), STAGE_CARD_ACCESS);
                                NextTick(ctrl);
                                return;
                            case 1:
                                switch (common->getFlagWork()->get(ram->getRamNo())->_utilReturn) {
                                case 0:
                                    NextStep(ctrl);
                                    return;
                                case 1:
                                case 2:
                                    textId = -1;
                                    switch (common->_kindHard) {
                                    case 0:
                                        textId = TextId(ram, 0x1024);
                                        break;
                                    case 1:
                                        textId = TextId(ram, 0x2024);
                                        break;
                                    case 2:
                                        textId = TextId(ram, 0x3024);
                                        break;
                                    }
                                    mesWin->requestMessage(textId);
                                    selSlot->publishCursor();
                                    SetStep(ctrl, 1);
                                    return;
                                case 4:
                                    textId = -1;
                                    switch (common->_kindHard) {
                                    case 0:
                                        textId = TextId(ram, 0x1024);
                                        break;
                                    case 1:
                                        textId = TextId(ram, 0x2024);
                                        break;
                                    case 2:
                                        textId = TextId(ram, 0x3024);
                                        break;
                                    }
                                    mesWin->requestMessage(textId);
                                    selSlot->publishCursor();
                                    SetStep(ctrl, 1);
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
                            EnterSlotState(selSlot, 2);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (selSlot->close() == 1) {
                                if (selSlot->_isReOpenReq == 1) {
                                    EnterState(ctrl, SAVE_SELECT_CARD);
                                    return;
                                }
                                if (selSlot->_isCansel == 1) {
                                    EnterState(ctrl, SAVE_ASK);
                                    return;
                                }
                                EnterState(ctrl, SAVE_PREPARE_DATA);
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
                        NextStep(ctrl);
                        return;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            dataSel->clearStatesFrom(0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (dataSel->openSaveArea(0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_DATA);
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
                        if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == 1) {
                            SetStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        case 0:
                            dataSel->clearStatesFrom(0);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (dataSel->updateSelection(0) == 1) {
                                if (dataSel->_isCancel != 0) {
                                    NextSubstep(ctrl);
                                    return;
                                }
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            dataSel->clearStatesFrom(0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (dataSel->closeAll(0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x1:
                        switch (ctrl->_st2) {
                        case 0x0:
                            common->startUtilFor(ram->getRamNo(), STAGE_SAVE_DATA);
                            NextSubstep(ctrl);
                            return;
                        case 0x1:
                            switch (common->getFlagWork()->get(ram->getRamNo())->_utilReturn) {
                            case 0:
                                ctrl->_isOneSave = 1;
                                NextStep(ctrl);
                                return;
                            case 1:
                                SetSubstep(ctrl, 0x32);
                                return;
                            case 3:
                                selSlot->_isSelect = 0;
                                SetStep(ctrl, 0);
                                return;
                            case 2:
                                SetSubstep(ctrl, 0x32);
                                return;
                            }
                            break;
                        case 0x32:
                            EnterSlotState(selSlot, 2);
                            NextSubstep(ctrl);
                            return;
                        case 0x33:
                            if (selSlot->close() == 1) {
                                SetStep(ctrl, 0x64);
                                return;
                            }
                            break;
                        }
                        break;
                    case 0x2:
                        if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == 1) {
                            SetStep(ctrl, 0x64);
                            return;
                        }
                        switch (ctrl->_st2) {
                        default:
                        case 0:
                            mesWin->requestPrompt(TextId(ram, 0x50B));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x50D), 0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    SetSubstep(ctrl, 5);
                                    return;
                                case 1:
                                    SetSubstep(ctrl, 4);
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
                                    EnterState(ctrl, SAVE_SELECT_DATA);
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
                                        player = 1;
                                        otherEntry = 0;
                                        do {
                                            if (common->getFlagWork()->get(player)->_isEntry == 1) {
                                                otherEntry = 1;
                                                break;
                                            }
                                            player += 1;
                                        } while (player < 4);
                                        if ((otherEntry & 0xFF) == 1) {
                                            EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                            return;
                                        }
                                        EnterState(ctrl, SAVE_ASK_CONTINUE);
                                        return;
                                    }
                                    EnterState(ctrl, SAVE_ASK_CONTINUE);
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
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (dataSel->closeAll(0) == 1) {
                                EnterState(ctrl, SAVE_SELECT_CARD);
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
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x510), 0);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    EnterState(ctrl, SAVE_WAIT_PLAYERS);
                                    return;
                                case 1:
                                    NextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        }
                    break;
                    case 1:
                        switch (ctrl->_st2) {
                        case 0:
                            if (ctrl->_isOneSave == 1) {
                                SetSubstep(ctrl, 4);
                                return;
                            }
                            mesWin->requestPrompt(TextId(ram, 0x527));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (mesWin->getIsCtrl() == 0) {
                                NextSubstep(ctrl);
                                return;
                            }
                            break;
                        case 2:
                            mesWin->requestQuestion(TextId(ram, 0x529), 1);
                            NextSubstep(ctrl);
                            return;
                        case 3:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    SetSubstep(ctrl, 4);
                                    return;
                                case 1:
                                    SetSubstep(ctrl, 5);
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
                                    EnterState(ctrl, SAVE_DONE);
                                    common->getFlagWork()->get(ram->getRamNo())->_isEntry = 0;
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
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
                                    EnterState(ctrl, SAVE_ASK);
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
                    case 0:
                        common->getFlagWork()->get(ram->getRamNo())->_isRdy = 1;
                        ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                mesWin->requestMessage(TextId(ram, 0x51D));
                                SetStep(ctrl, 3);
                                return;
                            }
                            mesWin->requestMessage(TextId(ram, 0x530));
                            NextStep(ctrl);
                            return;
                        }
                        mesWin->requestMessage(PlayerTextId(ramNo, 0x530));
                        NextStep(ctrl);
                        return;
                    case 1:
                        switch (ctrl->_st3) {
                        case 0:
                            if (ram->getRamNo() == 0) {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    SetStep(ctrl, 3);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
                                    NextStep(ctrl);
                                    return;
                                }
                            } else {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    mesWin->requestMessage(TextId(ram, 0x51F));
                                    NextTick(ctrl);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
                                    NextStep(ctrl);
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
                                common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
                                NextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case 2:
                        switch (ctrl->_st2) {
                        case 0:
                            (degiStates->_statDataList->get(0))->requestClose(2);
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if ((degiStates->_statDataList->get(0))->update() == 1) {
                                EnterState(ctrl, SAVE_ASK);
                                return;
                            }
                            break;
                        }
                        break;
                    case 3:
                        switch (ctrl->_st2) {
                        case 0:
                            mesWin->requestMessage(TextId(ram, 0x51D));
                            NextSubstep(ctrl);
                            return;
                        case 1:
                            if (padTrigger & PAD_CIRCLE) {
                                common->getFlagWork()->get(ram->getRamNo())->_isRdy = 0;
                                SetStep(ctrl, 2);
                                return;
                            }
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                if (padTrigger & PAD_START) {
                                    common->_intfStat = 3;
                        BlockPads(common->getFlagWork());
                                    NextSubstep(ctrl);
                                    return;
                                }
                            } else {
                                mesWin->requestMessage(TextId(ram, 0x530));
                                SetStep(ctrl, 1);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_DONE:
                    switch (ctrl->_st1) {
                    case 0:
                        ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            mesWin->requestMessage(PlayerTextId(ramNo, 0x51F));
                            common->_intfStat = 3;
                        BlockPads(common->getFlagWork());
                        }
                        NextStep(ctrl);
                        return;
                    case 1:
                        break;
                    }
                    break;
                }
            }
            break;
        case STAGE_CLOSE:
            switch (common->getFlagWork()->get(ram->getRamNo())->_sysStat1) {
            case 0:
                switch (ctrl->_st0) {
                case SAVE_DONE:
                default:
                    SetStageStep(common->getFlagWork()->get(ram->getRamNo()), 1);
                    break;
                case SAVE_WAIT_PLAYERS:
                    comMdl->close(ram->getRamNo(), "j_chrselmesswin", "SQ_CLOSE", 1);
                    mesWin->requestClose();
                    (degiStates->_statDataList->get(0))->requestConfirmClose();
                    SetStageStep(common->getFlagWork()->get(ram->getRamNo()), 2);
                    break;
                }
                comMdl->close(ram->getRamNo(), "j_chrselbase", "SQ_CLOSE", 1);
                return;
            case 1:
                if (comMdl->isCloseQueueEmpty() == 1) {
                    common->getFlagWork()->get(ram->getRamNo())->_isClose = 1;
                    SetStageStep(common->getFlagWork()->get(ram->getRamNo()), 3);
                    return;
                }
                break;
            case 2:
                if (((degiStates->_statDataList->get(0))->update() == 1) && (comMdl->isCloseQueueEmpty() == 1)) {
                    common->getFlagWork()->get(ram->getRamNo())->_isClose = 1;
                    SetStageStep(common->getFlagWork()->get(ram->getRamNo()), 3);
                    return;
                }
                break;
            case 3:
                break;
            }
            break;
        case STAGE_SAVE_DATA:
            selectWork = common->getFlagWork()->get(ram->getRamNo());
            switch (selectWork->_sysStat1) {
            case 0x0:
                switch (selectWork->_sysStat2) {
                case 0:
                    dataSel->clearStatesFrom(0);
                    NextStageSubstep(selectWork);
                    return;
                case 1:
                    if (dataSel->showSelectedStatus(0) == 1) {
                        NextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case 0x1:
                switch (selectWork->_sysStat2) {
                default:
                    if (common->getFlagWork()->get(ram->getRamNo())->_isCutConnect == 1) {
                        SetStageStep(selectWork, 0x64);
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
                        if (selectWork->_haveSaveData->_saveDataList->get(dataSel->_svDataSelPoint)->_isUse == 1) {
                            mesWin->requestQuestion(TextId(ram, 0x50A), 0);
                        } else {
                            mesWin->requestQuestion(TextId(ram, 0x507), 0);
                        }
                        NextStageTick(selectWork);
                        return;
                    case 3:
                        if (mesWin->getIsCtrl() == 0) {
                            NextStageSubstep(selectWork);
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
                                NextStageSubstep(selectWork);
                                return;
                            }
                        } else if (dataSel->restoreSaveArea(0) == 1) {
                            NextStageSubstep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case 2:
                    switch (mesWin->getCurPoint()) {
                    case 0:
                        NextStageStep(selectWork);
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100B);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200B);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300B);
                            break;
                        }
                        mesWin->requestMessage(textId);
                        return;
                    case 1:
                        NextStageSubstep(selectWork);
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
                            EnterStage(selectWork, STAGE_UTIL_DONE);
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
                        _system_->_isResetEnable = 0;
                        selSlot->reset();
                        EnterSlotState(selSlot, 0);
                        NextStageTick(selectWork);
                        return;
                    case 1:
                        if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                            NextStageTick(selectWork);
                            return;
                        }
                        if (selSlot->open(-1) == 1) {
                            NextStageSubstep(selectWork);
                            return;
                        }
                        break;
                    case 2:
                        if (selSlot->open(-1) == 1) {
                            common->getMcUtilCtrl()->_result = 0xC;
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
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
                        NextStageSubstep(selectWork);
                        return;
                    case 2:
                        switch (common->getMcUtilCtrl()->_result) {
                        case 0xC:
                        _system_->_isResetEnable = 1;
                        EnterStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
                            return;
                        }
                    }
                    break;
                case 2:
                    switch (common->stepWriteSaveData(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, dataSel->_svDataSelPoint, 3)) {
                    case 0:
                        break;
                    case 1:
                        NextStageStep(selectWork);
                        return;
                    case 2:
                        switch (common->getMcUtilCtrl()->_result) {
                        case 0xC:
                        _system_->_isResetEnable = 1;
                        EnterStage(selectWork, STAGE_UTIL_ERROR);
                        return;
                        default:
                            _system_->_isResetEnable = 1;
                            EnterStage(selectWork, STAGE_UTIL_ERROR);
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
                    _system_->_isResetEnable = 1;
                    EnterSlotState(selSlot, 2);
                    NextStageSubstep(selectWork);
                    return;
                case 1:
                    if (selSlot->close() == 1) {
                        NextStageSubstep(selectWork);
                        return;
                    }
                    break;
                case 2:
                    dataSel->clearStatesFrom(0);
                    NextStageSubstep(selectWork);
                    return;
                case 3:
                    if (dataSel->openSlotSaveArea(0) == 1) {
                        NextStageSubstep(selectWork);
                        return;
                    }
                    break;
                case 4:
                    dataSel->clearStatesFrom(0);
                    NextStageSubstep(selectWork);
                    return;
                case 5:
                    if (dataSel->showAccessPlayers(0) == 1) {
                        if (selectWork->_sysStat3 == 0) {
                            EnterStage(selectWork, STAGE_UTIL_DONE);
                            selectWork->_utilReturn = 0;
                            return;
                        }
                        NextStageStep(selectWork);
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
                        SetStageStep(selectWork, 0x64);
                        return;
                    }
                    break;
                }
                break;
            case 0x64:
                switch (selectWork->_sysStat2) {
                case 0:
                    mesWin->cancel();
                    NextStageSubstep(selectWork);
                    dataSel->clearStatesFrom(0);
                    return;
                case 1:
                    if (dataSel->closeAll(0) == 1) {
                        EnterStage(selectWork, STAGE_UTIL_DONE);
                        selectWork->_utilReturn = 2;
                        return;
                    }
                    break;
                }
                break;
            }
            break;
        case STAGE_CARD_ACCESS:
            cardWork = common->getFlagWork()->get(ram->getRamNo());
            switch (cardWork->_sysStat1) {
            case 0:
                switch (common->stepCheckMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    SetStageStep(cardWork, 5);
                    return;
                case 2:
                    switch (common->getMcUtilCtrl()->_result) {
                    case 2:
                        SetStageStep(cardWork, 5);
                        return;
                    case 4:
                    case 3:
                        SetStageStep(cardWork, 1);
                        return;
                    case 7:
                        SetStageStep(cardWork, 3);
                        return;
                    case 12:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    default:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        return;
                    }
                    break;
                }
                break;
            case 1:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    EnterStage(cardWork, STAGE_UTIL_DONE);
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
                    SetStageStep(cardWork, 2);
                    return;
                case 2:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 2:
                switch (cardWork->_sysStat2) {
                case 0:
                    _system_->_isResetEnable = 0;
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    result = common->stepCreateSaveFile(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        SetStageStep(cardWork, 5);
                        break;
                    case 2:
                        switch ((common->getMcUtilCtrl()->_result) - 3) {
                        case 4:
                            SetStageStep(cardWork, 3);
                            break;
                        case 6:
                        case 7:
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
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
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            cardWork->_utilReturn = 1;
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = 1;
                        return;
                    }
                    break;
                }
                break;
            case 3:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    EnterStage(cardWork, STAGE_UTIL_DONE);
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
                    SetStageStep(cardWork, 4);
                    return;
                case 2:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 1;
                    return;
                }
                break;
            case 4:
                switch (cardWork->_sysStat2) {
                case 0:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x1008);
                        break;
                    case 1:
                        textId = TextId(ram, 0x2008);
                        break;
                    case 2:
                        textId = TextId(ram, 0x3008);
                        break;
                    }
                    mesWin->requestMessage(textId);
                    _system_->_isResetEnable = 0;
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    result = common->stepFormatMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3);
                    switch (result) {
                    case 0:
                        break;
                    case 1:
                        SetStageStep(cardWork, 1);
                        break;
                    case 2:
                        switch ((common->getMcUtilCtrl()->_result) - 3) {
                        case 9:
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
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
                            EnterStage(cardWork, STAGE_UTIL_ERROR);
                            break;
                        }
                        break;
                    }
                    if (result != 0) {
                        _system_->_isResetEnable = 1;
                        return;
                    }
                    break;
                }
                break;
            case 5:
                slotPlayer = 0;
                for (slot = 0; slot < common->getSlotSaveData()->getCount(); slot++) {
                    beNDMWLoadSlotPlayer *candidate = common->_slotSaveData->get(slot);
                    if (candidate->_connectNO == selSlot->_mcSelPoint) {
                        slotPlayer = common->_slotSaveData->get(slot);
                        break;
                    }
                }
                if (slotPlayer == 0) {
                    if (common->getMcUtilCtrl()->_isUseUtil != 0) {
                        NextStageStep(cardWork);
                        return;
                    }
                } else {
                    slotPlayer->_accessPlList->append(ram->getRamNo());
                    cardWork->_haveSaveData = slotPlayer;
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                }
                break;
            case 6:
                switch (common->stepReadMedia(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, 3)) {
                case 0:
                    break;
                case 1:
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 0;
                    return;
                case 2:
                    switch ((common->getMcUtilCtrl()->_result) - 3) {
                    case 4:
                        SetStageStep(cardWork, 3);
                        return;
                    case 6:
                    case 7:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    case 5:
                        NextStageStep(cardWork);
                        return;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 8:
                    case 9:
                    default:
                        EnterStage(cardWork, STAGE_UTIL_ERROR);
                        cardWork->_utilReturn = 1;
                        return;
                    }
                    break;
                }
                break;
            case 7:
                if ((common->getMcUtilCtrl()->_slot)->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    cardWork->_utilReturn = 2;
                    return;
                }
                switch (cardWork->_sysStat2) {
                case 0:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102B);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202B);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302B);
                        break;
                    }
                    mesWin->requestPrompt(textId);
                    NextStageSubstep(cardWork);
                    return;
                case 1:
                    if (mesWin->getIsCtrl() == 0) {
                        NextStageSubstep(cardWork);
                        return;
                    }
                    break;
                case 2:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102C);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202C);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302C);
                        break;
                    }
                    mesWin->requestPrompt(textId);
                    NextStageSubstep(cardWork);
                    return;
                case 3:
                    if (mesWin->getIsCtrl() == 0) {
                        NextStageSubstep(cardWork);
                        return;
                    }
                    break;
                case 4:
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x102D);
                        break;
                    case 1:
                        textId = TextId(ram, 0x202D);
                        break;
                    case 2:
                        textId = TextId(ram, 0x302D);
                        break;
                    }
                    mesWin->requestQuestion(textId, 0);
                    NextStageSubstep(cardWork);
                    return;
                case 5:
                    if (mesWin->getIsCtrl() == 0) {
                        switch (mesWin->getCurPoint()) {
                        case 0:
                            NextStageSubstep(cardWork);
                            return;
                        case 1:
                            cardWork->_utilReturn = 1;
                            EnterStage(cardWork, STAGE_UTIL_DONE);
                            return;
                        }
                    }
                    break;
                case 6:
                    {
                    igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                    igSmartPointer<beNDMWLoadSlotPlayer> newSlotPlayer = beNDMWLoadSlotPlayer::_instantiateRefFromPool(pool);
                    degiIndex = 0;
                    do {
                        {
                        igMemoryPool *pool = choosePool(kIGMemoryPoolHandleUser1, getMemoryPool());
                        igSmartPointer<beNDMWDegiData> degiData = beNDMWDegiData::_instantiateRefFromPool(pool);
                        newSlotPlayer->_saveDataList->append(degiData);
                        }
                        degiIndex += 1;
                    } while (degiIndex < 4);
                    degiIndex = 0;
                    do {
                        newSlotPlayer->_saveDataList->get(degiIndex)->_isUse = 0;
                        degiIndex += 1;
                    } while (degiIndex < 4);
                    newSlotPlayer->_connectNO = selSlot->_mcSelPoint;
                    newSlotPlayer->_accessPlList->append(ram->getRamNo());
                    common->_slotSaveData->append(newSlotPlayer);
                    cardWork->_haveSaveData = newSlotPlayer;
                    }
                    cardWork->_utilReturn = 0;
                    EnterStage(cardWork, STAGE_UTIL_DONE);
                    return;
                }
                break;
            }
            break;
        case STAGE_UTIL_ERROR:
            errorWork = (beNDMWLoadSavePlWork *)common->getFlagWork()->get(ram->getRamNo());
            if (common->_kindHard == 2) {
                selSlot->updateSelection(0, 0);
            }
            switch (errorWork->_sysStat1) {
            case 0:
            switch (errorWork->_sysStat2) {
            case 0:
                mcUtil = common->getMcUtilCtrl();
                if (mcUtil->_isFormatRun == 1) {
                    if (mcUtil->_result == 0xC) {
                        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                    } else {
                        selSlot->refreshSlotMarks(-1);
                    }
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x100E);
                        break;
                    case 1:
                        textId = TextId(ram, 0x200E);
                        break;
                    case 2:
                        textId = TextId(ram, 0x300E);
                        break;
                    }
                    mesWin->requestPrompt(textId);
                } else if (mcUtil->_slot->get(selSlot->_mcSelPoint)->_isConnect == 1) {
                    cardResult = common->getMcUtilCtrl()->_result;
                    if (common->_kindHard != 2) {
                        if (cardResult == 0xC) {
                            selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                        } else {
                            selSlot->refreshSlotMarks(-1);
                        }
                    }
                    switch (cardResult - 3) {
                    case 4:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1012);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2012);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3012);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 6:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1014);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2014);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3014);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 7:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1015);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2015);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3015);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 2:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1010);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2010);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3010);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 3:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1011);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2011);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3011);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 5:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1013);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2013);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3013);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 9:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x1016);
                            break;
                        case 1:
                            textId = TextId(ram, 0x2016);
                            break;
                        case 2:
                            textId = TextId(ram, 0x3016);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 1:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100F);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200F);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300F);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    case 0:
                    case 8:
                    default:
                        textId = -1;
                        switch (common->_kindHard) {
                        case 0:
                            textId = TextId(ram, 0x100E);
                            break;
                        case 1:
                            textId = TextId(ram, 0x200E);
                            break;
                        case 2:
                            textId = TextId(ram, 0x300E);
                            break;
                        }
                        mesWin->requestPrompt(textId);
                        break;
                    }
                } else {
                    if (common->_kindHard != 2) {
                        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                    }
                    textId = -1;
                    switch (common->_kindHard) {
                    case 0:
                        textId = TextId(ram, 0x1016);
                        break;
                    case 1:
                        textId = TextId(ram, 0x2016);
                        break;
                    case 2:
                        textId = TextId(ram, 0x3016);
                        break;
                    }
                    mesWin->requestPrompt(textId);
                }
                NextStageSubstep(errorWork);
                return;
            case 1:
                if (mesWin->getIsCtrl() == 0) {
                    errorWork->_utilReturn = 1;
                    EnterStage(errorWork, STAGE_UTIL_DONE);
                    return;
                }
                break;
            }
            break;
            }
            break;
        case STAGE_UTIL_DONE:
            index = 0;
            do {
                EnterStage(common->getFlagWork()->get(index), STAGE_RESUME);
                index += 1;
            } while (index < 4);
            return;
        case STAGE_RESUME:
            mesWin->endSystemMessage();
            EnterStage(common->getFlagWork()->get(ram->getRamNo()), 0);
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
                ctrlData->_isRun = 1;
                if (ram->_ramNo == 0) {
                    ctrlData->_isRdy = 0;
                    ctrlData->_isEntry = 1;
                    ctrlData->_isCtrl = 1;
                } else {
                    ctrlData->_isRdy = 0;
                    ctrlData->_isEntry = 0;
                    ctrlData->_isCtrl = 1;
                }
            }
            _messenger->sendNamed("SAVECTRL", 0, 0, "GETCOMMON");
            ram->_dataList->append((beBaseInfoData *)_messenger->getObject(0));
            {
                igSmartPointer<beNDMWLoadIntf2TextOrder> textOrder = beNDMWLoadIntf2TextOrder::_instantiateRefFromPool(userPool(this));
                textOrder->_messenger = _messenger;
                beNDMWLoadIntf2TextOrder *order = textOrder;
                order->_lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
                ram->_dataList->append(textOrder);
            }
            {
                igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> model = beNDMWLoadIntf2ComMdlCtrl::_instantiateRefFromPool(userPool(this));
                ram->_dataList->append(model);
                model->_messenger = _messenger;
                int player = ram->_ramNo;
                beNDMWLoadIntf2ComMdlCtrl *modelCtrl = model;
                float x, y, z;
                z = g_saveModelPlacement[player].z;
                y = g_saveModelPlacement[player].y;
                x = g_saveModelPlacement[player].x;
                modelCtrl->_pos[0] = x;
                modelCtrl->_pos[1] = y;
                modelCtrl->_pos[2] = z;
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
                    upperState.p->init(ram->_ramNo, commonIntf, textOrderObj, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), (beMessenger *)*(int *)&_messenger, 0);
                    stateCtrl->_statDataList->append(upperState);
                }
                {
                    igSmartPointer<beNDMWLoadIntf2DegiState> lowerState = beNDMWLoadIntf2DegiState::_instantiateRefFromPool(userPool(this));
                    beNDMWLoadCtrl2CommonIntf *commonIntf = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
                    beNDMWLoadIntf2TextOrder *textOrderObj = (beNDMWLoadIntf2TextOrder *)ram->getData("TEXTORDER");
                    lowerState.p->init(ram->_ramNo, commonIntf, textOrderObj, (beNDMWLoadIntf2ComMdlCtrl *)ram->getData("COMMDLCTRL"), (beMessenger *)*(int *)&_messenger, 1);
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
        return 1;
    }
    if (ram->_dataList == 0) {
        return 1;
    }
    beNDMWSaveIntfCtrlData *ctrl = (beNDMWSaveIntfCtrlData *)ram->getData("CTRL");
    switch (command) {
    case LINKCOMMON:
        ram->_dataList->append((beBaseInfoData *)(_messenger->getObject(0)));
        return 1;
    case ISENTRY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isEntry == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case ISRDY:
        if (_messenger->getIntCount() == 0) {
            _messenger->appendInt(0);
        }
        if (ctrl->_isRdy == 1) {
            _messenger->setInt(0, _messenger->getInt(0) + 1);
        }
        return 1;
    case ONCTRL:
        ctrl->_isCtrl = 1;
        return 1;
    case OFFCTRL:
        ctrl->_isCtrl = 0;
        return 1;
    case SETSELECT_DATA:
        {
            beNDMWLoadCtrl2CommonIntf *common = (beNDMWLoadCtrl2CommonIntf *)ram->getData("COMMONINTF");
            if (common->_flagWork->get(ram->_ramNo)->_isRdy != 1) {
                _messenger->selectGroup("GAMERAM");
                _messenger->appendInt(ram->_ramNo);
                _messenger->dispatchSelected("GAMEREMOVE");
            }
        }
        return 1;
    default:
        return 0;
    }
}
}
}
