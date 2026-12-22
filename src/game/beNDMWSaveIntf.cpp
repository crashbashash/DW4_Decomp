#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DataSelIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiStateCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MesWin.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2SelSlot.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWSaveIntf.h"
#include "dw4/game/ndmw/beNDMWSaveIntfCtrlData.h"
#include "dw4/game/ndmw/beNDMWSaveIntfInfo.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/saveResult.h"
#include "dw4/game/padBits.h"
#include "dw4/game/ndmw/loadMessages.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"
#include "dw4/support/version.h"

using namespace Gap::Bec;

/* Where each player's save window stands: a quarter of the screen. */
struct ModelPlacement { float x, y, z; };
extern "C" {
ModelPlacement g_saveModelPlacement[4] = {
    {-315.0f, 240.0f, 0.0f}, {-5.0f, 240.0f, 0.0f}, {-315.0f, 20.0f, 0.0f}, {-5.0f, 20.0f, 0.0f}
};
}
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
/* The steps below run through the levels _st1, _st2 and _st3 (_sysStat1 to _sysStat3 in the stages that use the card). Most
 * of them start something, a window or a message, and wait in the next frame's phase until it has come to rest. */
enum { PHASE_START, PHASE_WAIT };
/* A message that is read on with a button, and the question behind it. */
enum { ASK_SAY, ASK_SAID, ASK_QUESTION, ASK_ANSWER };
enum { OPEN_LOAD_PLAYER = 2 };
enum { SAVE_ASK_SHOW, SAVE_ASK_ANSWER, SAVE_ASK_REFUSED };
enum { CARDS_OPEN, CARDS_CHOOSE, CARDS_CLOSE };
enum { CHOOSE_INPUT, CHOOSE_ACCESS };
enum { AREAS_INIT, AREAS_OPEN };
enum { AREA_CHOOSE, AREA_SAVE, AREA_SAVED };
enum { CHOOSE_CANCELLED = 2, CHOOSE_WAIT_CLOSED = 3 };
enum { SAVED_ANOTHER_AREA = 4, SAVED_LEAVE = 5 };
enum { CONTINUE_ASK_LOBBY, CONTINUE_END_GAME };
enum { END_GAME_LEAVE = 4, END_GAME_BACK = 5 };
enum { PLAYERS_READY, PLAYERS_WAIT, PLAYERS_GO_BACK, PLAYERS_PRESS_START };
enum { WAIT_FOR_PLAYERS, WAIT_FOR_START };
enum { WAIT_SHOW_TEXT, WAIT_COUNT };
enum { CLOSING_START, CLOSING_WAIT, CLOSING_WAIT_STATUS, CLOSING_DONE };
enum { ASKING, ASKED_CLOSE_STATUS, ASKED_DECIDE, ASKED_GO_BACK };
enum { WRITE_OPEN_SLOTS, WRITE_CHECK_CARD, WRITE_DATA };
enum { OPEN_CARD_GONE = 2 };
enum { CLOSE_SLOTS, CLOSE_WAIT_SLOTS, CLOSE_OPEN_AREAS, CLOSE_WAIT_AREAS, CLOSE_SHOW_PLAYERS, CLOSE_WAIT_PLAYERS };
enum {
    REPLACE_SAY_CORRUPTED, REPLACE_CORRUPTED_READ, REPLACE_SAY_ASK, REPLACE_ASK_READ, REPLACE_QUESTION, REPLACE_ANSWER,
    REPLACE_WITH_EMPTY
};
/* The card's step functions keep their own step in _sysStat3. */
enum { CARD_STEP_LEVEL = 3 };
/* _st1 of SAVE_SELECT_DATA when the card was pulled out, and its _st2 that closes the slot screen after a failure. */
enum { SAVE_DATA_CARD_GONE = 100, SAVE_DATA_CLOSE_SLOTS = 50 };
/* beNDMWLoadSavePlWork::_sysStat1 in STAGE_SAVE_DATA: the steps of saving into the chosen area. */
enum SaveDataStep { SAVING_SHOW_AREA, SAVING_ASK, SAVING_WRITE, SAVING_CLOSE, SAVING_CARD_GONE, SAVING_ABORT = 100 };
/* Goes on to the next count of the innermost level: _st3 of the screen, _sysStat3 of the player's memory-card work. */
static inline void NextTick(beNDMWSaveIntfCtrlData *c) { c->_st3++; }
static inline void NextStageTick(beNDMWLoadSavePlWork *w) { w->_sysStat3++; }

/* A card error goes to STAGE_CARD_ERROR, which shows its message. The European version remembers whether the card was
 * being written, and then says that it cannot be used for saving; for an error after formatting it says that the card has
 * been formatted, where the others say that writing failed.
 * matching construct: macros in the older versions; as inline functions they change what updateRam inlines */
#if VERSION >= VERSION_EUR
static bool errorWhileSaving;
#define cardError(work, saving) { errorWhileSaving = saving; setStage(work, STAGE_CARD_ERROR); }
enum { AFTER_FORMAT_MESSAGE = CARD_MSG_FORMATTED };

static inline int errorMessage(const beBaseInfoRam *host, const int &hardware, int message) {
    int id = -1;
    if (errorWhileSaving == true) {
        switch (hardware) {
        case HARDWARE_PS2: id = (host->_ramNo << 16) | (CARD_MSG_PS2 + CARD_MSG_CANNOT_SAVE); break;
        case HARDWARE_GAMECUBE: id = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + CARD_MSG_CANNOT_SAVE); break;
        case HARDWARE_XBOX: id = (host->_ramNo << 16) | (CARD_MSG_XBOX + CARD_MSG_CANNOT_SAVE); break;
        }
    } else {
        switch (hardware) {
        case HARDWARE_PS2: id = (host->_ramNo << 16) | (CARD_MSG_PS2 + message); break;
        case HARDWARE_GAMECUBE: id = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + message); break;
        case HARDWARE_XBOX: id = (host->_ramNo << 16) | (CARD_MSG_XBOX + message); break;
        }
    }
    return id;
}
#else
#define cardError(work, saving) setStage(work, STAGE_CARD_ERROR)
#define errorMessage cardMessage
enum { AFTER_FORMAT_MESSAGE = CARD_MSG_WRITE_FAILED };
#endif

namespace Gap {
namespace Bec {

void beNDMWSaveIntf::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
}

/* The two messages of a question about the memory card, for the console the game runs on. */
static inline void CardQuestion(const beBaseInfoRam *host, int hardware, int notice, int question, int &noticeText,
                                int &questionText) {
    noticeText = -1;
    questionText = -1;
    switch (hardware) {
    case HARDWARE_PS2:
        noticeText = (host->_ramNo << 16) | (CARD_MSG_PS2 + notice);
        questionText = (host->_ramNo << 16) | (CARD_MSG_PS2 + question);
        break;
    case HARDWARE_GAMECUBE:
        noticeText = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + notice);
        questionText = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + question);
        break;
    case HARDWARE_XBOX:
        noticeText = (host->_ramNo << 16) | (CARD_MSG_XBOX + notice);
        questionText = (host->_ramNo << 16) | (CARD_MSG_XBOX + question);
        break;
    }
}

/* Shows the marks of the slots with a card, except for the one whose card was pulled out. */
static inline void ShowSlotMarks(beNDMWLoadIntf2SelSlot *selSlot, int cardResult) {
    if (cardResult == APIRES_CONNECT_NOT) {
        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
    } else {
        selSlot->refreshSlotMarks(-1);
    }
}

/* Closes the player's message window. */
static inline void CloseMessageWindow(beNDMWLoadIntf2ComMdlCtrl *comMdl, beNDMWLoadIntf2MesWin *mesWin, int player) {
    comMdl->close(player, "j_chrselmesswin", "SQ_CLOSE", 1);
    mesWin->requestClose();
}

/* Writing failed: the game may be reset again, and the player hears why. */
static inline void FailWriting(beSystem *system, beNDMWLoadSavePlWork *work) {
    system->_isResetEnable = true;
#if VERSION >= VERSION_EUR
    errorWhileSaving = true;
#endif
    work->_sysStat0 = STAGE_CARD_ERROR;
    work->_sysStat1 = work->_sysStat2 = work->_sysStat3 = 0;
}

/* Asks for a slot again. */
static inline void AskForSlot(beNDMWLoadIntf2MesWin *mesWin, beNDMWLoadIntf2SelSlot *selSlot, int message) {
    mesWin->requestMessage(message);
    selSlot->publishCursor();
}

/* One player's quarter of the save screen. The player's work record says which stage he is in: his own screens
 * (STAGE_SCREENS, the states SAVE_*), the use of the memory card, which only one player has at a time (STAGE_SAVE_CARD readies
 * the card, STAGE_SAVE_DATA writes into an area, STAGE_CARD_ERROR says what went wrong), or waiting for the one who has it
 * (STAGE_WAIT). The card's stages leave their outcome in _utilReturn and end in STAGE_CARD_DONE, which lets all players go on.
 * The first player ends the whole screen, when all others have saved or left.
 * matching construct: the steps cannot be inline functions. The function is past the compiler's limit for inlining, so only
 * the calls that stand in it are expanded, none inside an expanded body. Tried on 22 December 2026, words that differ:
 * - a step as an inline function with setState, a getter or a list's get(i) in its body: 3,600 to 3,830;
 * - with a body of plain fields and real calls: none, until the function falls below the limit; then 3,785. One step of forty
 *   lines can go that way, or the five pieces above;
 * - the step functions as macros and an accessor for every field: four of nineteen steps can go, 130 lines;
 * - endCardStage(work, result) for the ten places that end the card's stage: 3,785 with the pieces above, none without them;
 * - the messages to GAMERAM as inline functions: 50 to 3,585. */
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
        if (common->getFlagWork()->get(ram->getRamNo())->getIsCtrl() == true) {
            padTrigger = _padManager->getPadForPlayer(ram->getRamNo())->_trigger;
        }
        bool countdownDone;
        switch (common->getFlagWork()->get(ram->getRamNo())->getSysStat0()) {
        case STAGE_WAIT: {
            countdownDone = false;
            switch (common->getFlagWork()->get(ram->getRamNo())->getSysStat1()) {
            case WAIT_SHOW_TEXT:
                mesWin->requestSystemMessage(playerMessage(ram->getRamNo(), LOAD_MSG_PLEASE_WAIT));
                setStageStep(common->getFlagWork()->get(ram->getRamNo()), WAIT_COUNT);
                break;
            case WAIT_COUNT: {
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
            case STAGE_SCREENS:
                switch (ctrl->_st0) {
                case SAVE_OPEN:
                    /* opens the quarter and copies the player's data; who does not play is done at once. The first player gets a test
                    * character when there is none, which only a debug start can bring about */
                    switch (ctrl->_st1) {
                    default: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselbase", "SQ_OPEN", comMdl->_pos, 1);
                        nextStep(ctrl);
                        return;
                    }
                    case PHASE_WAIT:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            nextStep(ctrl);
                            return;
                        }
                        break;
                    case OPEN_LOAD_PLAYER: {
                        _messenger->selectGroup("GAMERAM");
                        _messenger->appendInt(ram->getRamNo());
                        _messenger->dispatchSelected("GETPLAYER");
                        beDataObjList *playerData = (beDataObjList *)_messenger->getObject(0);
                        if (playerData->searchBool("ISUSE")->_data == true) {
                            _messenger->selectGroup("GAMERAM");
                            _messenger->appendInt(ram->getRamNo());
                            _messenger->dispatchSelected("CURRENT2BASE");
                            common->getGameUseData()->get(ram->getRamNo())->loadFromProperties(playerData);
                            setState(ctrl, SAVE_OPEN_WINDOW);
                            common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                            common->getFlagWork()->get(ram->getRamNo())->setIsEntry(true);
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
                            common->getGameUseData()->get(ram->getRamNo())->loadFromProperties(playerData);
                            return;
                        }
                        common->getFlagWork()->get(ram->getRamNo())->setIsEntry(false);
                        setState(ctrl, SAVE_DONE);
                        return;
                        break;
                    }
                    }
                    break;
                case SAVE_OPEN_WINDOW:
                    switch (ctrl->_st1) {
                    case PHASE_START: {
                        comMdl->startAt(ram->getRamNo(), "j_chrselmesswin", "SQ_OPEN", comMdl->_pos, 1);
                        mesWin->requestOpen();
                        nextStep(ctrl);
                        return;
                    }
                    case PHASE_WAIT:
                        if (comMdl->isOpenQueueEmpty() == 1) {
                            mesWin->requestMesErase();
                            setState(ctrl, SAVE_ASK);
                            return;
                        }
                        break;
                    }
                    break;
                case SAVE_ASK:
                    /* does the player want to save? "Do not save" shows his status and goes on to the question about the lobby */
                    switch (ctrl->_st1) {
                    default:
                        mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_SAVE_CHOICE), 0);
                        nextStep(ctrl);
                        return;
                    case SAVE_ASK_ANSWER:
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
                    case SAVE_ASK_REFUSED:
                        switch (ctrl->_st2) {
                        case PHASE_START: {
                            int degiNo = ram->getRamNo();
                            degiStates->_statDataList->get(0)->requestOpen(1, degiNo);
                            nextSubStep(ctrl);
                            return;
                        }
                        case PHASE_WAIT:
                            if (degiStates->_statDataList->get(0)->update() == 1) {
                                if (ram->getRamNo() == 0) {
                                    otherEntry = false;
                                    for (int player = 1; player < 4; player++) {
                                        if (common->getFlagWork()->get(player)->getIsEntry() == 1) {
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
                    /* which card; the chosen one is then readied in STAGE_SAVE_CARD */
                    switch (ctrl->_st1) {
                    case CARDS_OPEN:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            common->removeAccessPlayer(ram->getRamNo());
                            selSlot->init();
                            setState(selSlot, SELSLOT_OPEN);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
                            if (selSlot->open(-1) == 1) {
                                mesWin->requestMessage(cardMessage(ram, common->_kindHard, CARD_MSG_SELECT_TO_SAVE));
                                setState(selSlot, SELSLOT_SELECT);
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case CARDS_CHOOSE:
                        switch (ctrl->_st2) {
                        case CHOOSE_INPUT:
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
                        case CHOOSE_ACCESS:
                            switch (ctrl->_st3) {
                            case PHASE_START:
                                mesWin->requestMessage(cardMessage(ram, common->_kindHard, CARD_MSG_ACCESSING));
                                common->startUtilFor(ram->getRamNo(), STAGE_SAVE_CARD);
                                NextTick(ctrl);
                                return;
                            case PHASE_WAIT:
                                switch (common->getFlagWork()->get(ram->getRamNo())->getUtilReturn()) {
                                case UTIL_OK:
                                    nextStep(ctrl);
                                    return;
                                case UTIL_GIVEN_UP:
                                case UTIL_CARD_GONE:
                                    AskForSlot(mesWin, selSlot, cardMessage(ram, common->_kindHard, CARD_MSG_SELECT_TO_SAVE));
                                    setStep(ctrl, CARDS_CHOOSE);
                                    return;
                                case UTIL_FORMATTED:
                                    AskForSlot(mesWin, selSlot, cardMessage(ram, common->_kindHard, CARD_MSG_SELECT_TO_SAVE));
                                    setStep(ctrl, CARDS_CHOOSE);
                                    return;
                                }
                                break;
                            }
                            break;
                        }
                        break;
                    case CARDS_CLOSE:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            setState(selSlot, SELSLOT_CLOSE);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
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
                    /* shows the card's four areas */
                    switch (ctrl->_st1) {
                    case AREAS_INIT:
                        dataSel->init(ram->getRamNo(), 1);
                        nextStep(ctrl);
                        return;
                    case AREAS_OPEN:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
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
                    /* which area; the data is written in STAGE_SAVE_DATA. Then one more area, or on to the question about the lobby */
                    switch (ctrl->_st1) {
                    case AREA_CHOOSE:
                        if (common->getFlagWork()->get(ram->getRamNo())->getIsCutConnect() == true) {
                            setStep(ctrl, SAVE_DATA_CARD_GONE);
                            return;
                        }
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
                            if (dataSel->updateSelection(0) == 1) {
                                if (dataSel->_isCancel) {
                                    nextSubStep(ctrl);
                                    return;
                                }
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        case CHOOSE_CANCELLED:
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case CHOOSE_WAIT_CLOSED:
                            if (dataSel->closeAll(0) == 1) {
                                setState(ctrl, SAVE_SELECT_CARD);
                                return;
                            }
                            break;
                        }
                        break;
                    case AREA_SAVE:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            common->startUtilFor(ram->getRamNo(), STAGE_SAVE_DATA);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
                            switch (common->getFlagWork()->get(ram->getRamNo())->getUtilReturn()) {
                            case UTIL_OK:
                                ctrl->_isOneSave = true;
                                nextStep(ctrl);
                                return;
                            case UTIL_GIVEN_UP:
                                setSubStep(ctrl, SAVE_DATA_CLOSE_SLOTS);
                                return;
                            case UTIL_OTHER_AREA:
                                selSlot->_isSelect = false;
                                setStep(ctrl, AREA_CHOOSE);
                                return;
                            case UTIL_CARD_GONE:
                                setSubStep(ctrl, SAVE_DATA_CLOSE_SLOTS);
                                return;
                            }
                            break;
                        case SAVE_DATA_CLOSE_SLOTS:
                            setState(selSlot, SELSLOT_CLOSE);
                            nextSubStep(ctrl);
                            return;
                        case SAVE_DATA_CLOSE_SLOTS + 1:
                            if (selSlot->close() == 1) {
                                setStep(ctrl, SAVE_DATA_CARD_GONE);
                                return;
                            }
                            break;
                        }
                        break;
                    case AREA_SAVED:
                        if (common->getFlagWork()->get(ram->getRamNo())->getIsCutConnect() == true) {
                            setStep(ctrl, SAVE_DATA_CARD_GONE);
                            return;
                        }
                        switch (ctrl->_st2) {
                        default:
                        case ASK_SAY:
                            mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_SAVED));
                            nextSubStep(ctrl);
                            return;
                        case ASK_SAID:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case ASK_QUESTION:
                            mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_SAVED_CHOICE), 0);
                            nextSubStep(ctrl);
                            return;
                        case ASK_ANSWER:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    setSubStep(ctrl, SAVED_LEAVE);
                                    return;
                                case 1:
                                    setSubStep(ctrl, SAVED_ANOTHER_AREA);
                                    return;
                                }
                            }
                            break;
                        case SAVED_ANOTHER_AREA:
                            switch (ctrl->_st3) {
                            case PHASE_START:
                                dataSel->clearStatesFrom(0);
                                NextTick(ctrl);
                                return;
                            case PHASE_WAIT:
                                if (dataSel->openAreaCursor(0) == 1) {
                                    setState(ctrl, SAVE_SELECT_DATA);
                                    return;
                                }
                                break;
                            }
                            break;
                        case SAVED_LEAVE:
                            switch (ctrl->_st3) {
                            case PHASE_START:
                                common->removeAccessPlayer(ram->getRamNo());
                                dataSel->clearStatesFrom(0);
                                NextTick(ctrl);
                                return;
                            case PHASE_WAIT:
                                if (dataSel->closeSaveArea(0) == 1) {
                                    if (ram->getRamNo() == 0) {
                                        otherEntry = false;
                                        for (int player = 1; player < 4; player++) {
                                            if (common->getFlagWork()->get(player)->getIsEntry() == 1) {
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
                    case SAVE_DATA_CARD_GONE:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            mesWin->cancel();
                            dataSel->clearStatesFrom(0);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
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
                    /* back to the lobby, or an end for this player; who has not saved is asked whether his data may go */
                    switch (ctrl->_st1) {
                    case CONTINUE_ASK_LOBBY:
                    default:
                        switch (ctrl->_st2) {
                        case ASK_SAY:
                            mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_ASK_LOBBY));
                            nextSubStep(ctrl);
                            return;
                        case ASK_SAID:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case ASK_QUESTION:
                            mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_LOBBY_CHOICE), 0);
                            nextSubStep(ctrl);
                            return;
                        case ASK_ANSWER:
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
                    case CONTINUE_END_GAME:
                        switch (ctrl->_st2) {
                        case ASK_SAY:
                            if (ctrl->_isOneSave == true) {
                                setSubStep(ctrl, END_GAME_LEAVE);
                                return;
                            }
                            mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_ASK_DELETE_DATA));
                            nextSubStep(ctrl);
                            return;
                        case ASK_SAID:
                            if (mesWin->getIsCtrl() == 0) {
                                nextSubStep(ctrl);
                                return;
                            }
                            break;
                        case ASK_QUESTION:
                            mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_DELETE_DATA_CHOICE), 1);
                            nextSubStep(ctrl);
                            return;
                        case ASK_ANSWER:
                            if (mesWin->getIsCtrl() == 0) {
                                switch (mesWin->getCurPoint()) {
                                case 0:
                                    setSubStep(ctrl, END_GAME_LEAVE);
                                    return;
                                case 1:
                                    setSubStep(ctrl, END_GAME_BACK);
                                    return;
                                }
                            }
                            break;
                        case END_GAME_LEAVE:
                            switch (ctrl->_st3) {
                            case PHASE_START:
                                degiStates->_statDataList->get(0)->requestClose(CLOSE_CONFIRMED);
                                CloseMessageWindow(comMdl, mesWin, ram->getRamNo());
                                NextTick(ctrl);
                                return;
                            case PHASE_WAIT:
                                if (degiStates->_statDataList->get(0)->update() == 1 && comMdl->isCloseQueueEmpty() == 1) {
                                    setState(ctrl, SAVE_DONE);
                                    common->getFlagWork()->get(ram->getRamNo())->setIsEntry(false);
                                    common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                                    return;
                                }
                                break;
                            }
                            break;
                        case END_GAME_BACK:
                            switch (ctrl->_st3) {
                            case PHASE_START:
                                degiStates->_statDataList->get(0)->requestClose(CLOSE_PLAIN);
                                NextTick(ctrl);
                                return;
                            case PHASE_WAIT:
                                if (degiStates->_statDataList->get(0)->update() == 1) {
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
                    /* ready for the lobby: the first player presses Start when all are. Circle goes back */
                    switch (ctrl->_st1) {
                    case PLAYERS_READY: {
                        common->getFlagWork()->get(ram->getRamNo())->setIsRdy(true);
                        int ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_PRESS_START));
                                setStep(ctrl, PLAYERS_PRESS_START);
                                return;
                            }
                            mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_WAIT_FOR_PLAYERS));
                            nextStep(ctrl);
                            return;
                        }
                        mesWin->requestMessage(playerMessage(ramNo, LOAD_MSG_WAIT_FOR_PLAYERS));
                        nextStep(ctrl);
                        return;
                    }
                    case PLAYERS_WAIT:
                        switch (ctrl->_st3) {
                        case WAIT_FOR_PLAYERS:
                            if (ram->getRamNo() == 0) {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    setStep(ctrl, PLAYERS_PRESS_START);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                                    nextStep(ctrl);
                                    return;
                                }
                            } else {
                                if (AllEntriesReady(common->getFlagWork()) == 1) {
                                    mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_WAIT_FOR_START));
                                    NextTick(ctrl);
                                    return;
                                }
                                if (padTrigger & PAD_CIRCLE) {
                                    common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                                    nextStep(ctrl);
                                    return;
                                }
                            }
                            break;
                        case WAIT_FOR_START:
                            if (AllEntriesReady(common->getFlagWork()) == 0) {
                                mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_WAIT_FOR_PLAYERS));
                                ctrl->_st3 = 0;
                                return;
                            }
                            if (padTrigger & PAD_CIRCLE) {
                                common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                                nextStep(ctrl);
                                return;
                            }
                            break;
                        }
                        break;
                    case PLAYERS_GO_BACK:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            degiStates->_statDataList->get(0)->requestClose(CLOSE_CANCELLED);
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
                            if (degiStates->_statDataList->get(0)->update() == 1) {
                                setState(ctrl, SAVE_ASK);
                                return;
                            }
                            break;
                        }
                        break;
                    case PLAYERS_PRESS_START:
                        switch (ctrl->_st2) {
                        case PHASE_START:
                            mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_PRESS_START));
                            nextSubStep(ctrl);
                            return;
                        case PHASE_WAIT:
                            if (padTrigger & PAD_CIRCLE) {
                                common->getFlagWork()->get(ram->getRamNo())->setIsRdy(false);
                                setStep(ctrl, PLAYERS_GO_BACK);
                                return;
                            }
                            if (AllEntriesReady(common->getFlagWork()) == 1) {
                                if (padTrigger & PAD_START) {
                                    common->_intfStat = INTF_ENDED;
                                    BlockPads(common->getFlagWork());
                                    nextSubStep(ctrl);
                                    return;
                                }
                            } else {
                                mesWin->requestMessage(playerMessage(ram->getRamNo(), LOAD_MSG_WAIT_FOR_PLAYERS));
                                setStep(ctrl, PLAYERS_WAIT);
                                return;
                            }
                            break;
                        }
                        break;
                    }
                    break;
                case SAVE_DONE:
                    /* this player has left; if he is the first, the screen ends */
                    switch (ctrl->_st1) {
                    case PHASE_START: {
                        int ramNo = ram->getRamNo();
                        if (ramNo == 0) {
                            mesWin->requestMessage(playerMessage(ramNo, LOAD_MSG_WAIT_FOR_START));
                            common->_intfStat = INTF_ENDED;
                            BlockPads(common->getFlagWork());
                        }
                        nextStep(ctrl);
                        return;
                    }
                    case PHASE_WAIT:
                        break;
                    }
                    break;
                }
            }
            break;
        }
        case STAGE_CLOSE:
            switch (common->getFlagWork()->get(ram->getRamNo())->getSysStat1()) {
            case CLOSING_START:
                switch (ctrl->_st0) {
                case SAVE_DONE:
                default:
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), CLOSING_WAIT);
                    break;
                case SAVE_WAIT_PLAYERS:
                    CloseMessageWindow(comMdl, mesWin, ram->getRamNo());
                    degiStates->_statDataList->get(0)->requestConfirmClose();
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), CLOSING_WAIT_STATUS);
                    break;
                }
                comMdl->close(ram->getRamNo(), "j_chrselbase", "SQ_CLOSE", 1);
                return;
            case CLOSING_WAIT:
                if (comMdl->isCloseQueueEmpty() == 1) {
                    common->getFlagWork()->get(ram->getRamNo())->setIsClose(true);
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), CLOSING_DONE);
                    return;
                }
                break;
            case CLOSING_WAIT_STATUS:
                if (degiStates->_statDataList->get(0)->update() == 1 && comMdl->isCloseQueueEmpty() == 1) {
                    common->getFlagWork()->get(ram->getRamNo())->setIsClose(true);
                    setStageStep(common->getFlagWork()->get(ram->getRamNo()), CLOSING_DONE);
                    return;
                }
                break;
            case CLOSING_DONE:
                break;
            }
            break;
        case STAGE_SAVE_DATA: {
            beNDMWLoadSavePlWork *selectWork = common->getFlagWork()->get(ram->getRamNo());
            switch (selectWork->getSysStat1()) {
            case SAVING_SHOW_AREA:
                switch (selectWork->getSysStat2()) {
                case PHASE_START:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case PHASE_WAIT:
                    if (dataSel->showSelectedStatus(0) == 1) {
                        nextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case SAVING_ASK:
                /* asks whether to save into the area, or over what it holds */
                switch (selectWork->getSysStat2()) {
                default:
                    if (common->getFlagWork()->get(ram->getRamNo())->getIsCutConnect() == true) {
                        setStageStep(selectWork, SAVING_ABORT);
                        return;
                    }
                    switch (selectWork->_sysStat3) {
                    case ASK_SAY:
                        if (!selectWork->_haveSaveData->_saveDataList->get(dataSel->getSvDataSelPoint())->_isUse) {
                            mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_ASK_SAVE_HERE));
                        } else {
                            mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_ASK_OVERWRITE));
                        }
                        NextStageTick(selectWork);
                        return;
                    case ASK_SAID:
                        if (mesWin->getIsCtrl() == 0) {
                            NextStageTick(selectWork);
                            return;
                        }
                        break;
                    case ASK_QUESTION:
                        /* A bug of the original: only the American texts fit. The Japanese and the European ones have the two
                         * answers exchanged, so there "Save." stands under the question for an area with a Digimon. */
                        if (selectWork->_haveSaveData->_saveDataList->get(dataSel->getSvDataSelPoint())->_isUse == true) {
                            mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_OVERWRITE_CHOICE), 0);
                        } else {
                            mesWin->requestQuestion(playerMessage(ram->getRamNo(), LOAD_MSG_SAVE_HERE_CHOICE), 0);
                        }
                        NextStageTick(selectWork);
                        return;
                    case ASK_ANSWER:
                        if (mesWin->getIsCtrl() == 0) {
                            nextStageSubStep(selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case ASKED_CLOSE_STATUS:
                    switch (selectWork->_sysStat3) {
                    case PHASE_START:
                        dataSel->clearStatesFrom(0);
                        NextStageTick(selectWork);
                        return;
                    case PHASE_WAIT:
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
                case ASKED_DECIDE:
                    switch (mesWin->getCurPoint()) {
                    case 0:
                        nextStageStep(selectWork);
                        mesWin->requestMessage(cardMessage(ram, common->_kindHard, CARD_MSG_SAVING));
                        return;
                    case 1:
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case ASKED_GO_BACK:
                    switch (selectWork->_sysStat3) {
                    case PHASE_START:
                        dataSel->clearStatesFrom(0);
                        NextStageTick(selectWork);
                        return;
                    case PHASE_WAIT:
                        if (dataSel->openAreaCursor(0) == 1) {
                            setStage(selectWork, STAGE_CARD_DONE);
                            selectWork->_utilReturn = UTIL_OTHER_AREA;
                            return;
                        }
                        break;
                    }
                    break;
                }
                break;
            case SAVING_WRITE:
                /* the slots open again to show the card; it is checked, then written */
                switch (selectWork->getSysStat2()) {
                case WRITE_OPEN_SLOTS:
                    switch (selectWork->_sysStat3) {
                    case PHASE_START:
                        _system_->_isResetEnable = false;
                        selSlot->reset();
                        setState(selSlot, SELSLOT_OPEN);
                        NextStageTick(selectWork);
                        return;
                    case PHASE_WAIT:
                        if (common->getMcUtilCtrl()->_slot->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                            NextStageTick(selectWork);
                            return;
                        }
                        if (selSlot->open(-1) == 1) {
                            nextStageSubStep(selectWork);
                            return;
                        }
                        break;
                    case OPEN_CARD_GONE:
                        if (selSlot->open(-1) == 1) {
                            common->getMcUtilCtrl()->_result = APIRES_CONNECT_NOT;
                            FailWriting(_system_, selectWork);
                            return;
                        }
                        break;
                    }
                    break;
                case WRITE_CHECK_CARD:
                    switch (common->stepCheckMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, CARD_STEP_LEVEL)) {
                    case STEP_RUNNING:
                        break;
                    case STEP_DONE:
                        nextStageSubStep(selectWork);
                        return;
                    case STEP_FAILED:
                        switch (common->getMcUtilCtrl()->getResult()) {
                        case APIRES_CONNECT_NOT:
                            FailWriting(_system_, selectWork);
                            return;
                        default:
                            FailWriting(_system_, selectWork);
                            return;
                        }
                    }
                    break;
                case WRITE_DATA:
                    switch (common->stepWriteSaveData(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, dataSel->getSvDataSelPoint(), CARD_STEP_LEVEL)) {
                    case STEP_RUNNING:
                        break;
                    case STEP_DONE:
                        nextStageStep(selectWork);
                        return;
                    case STEP_FAILED:
                        switch (common->getMcUtilCtrl()->getResult()) {
                        case APIRES_CONNECT_NOT:
                            FailWriting(_system_, selectWork);
                            return;
                        default:
                            FailWriting(_system_, selectWork);
                            return;
                        }
                    }
                    break;
                }
                break;
            case SAVING_CLOSE:
                /* back to the areas, with the new data shown; _sysStat3 keeps whether the card was pulled out meanwhile */
                if (selectWork->_sysStat3 == 0 && common->getMcUtilCtrl()->_slot->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    selectWork->_sysStat3 = 1;
                }
                switch (selectWork->getSysStat2()) {
                case CLOSE_SLOTS:
                    _system_->_isResetEnable = true;
                    setState(selSlot, SELSLOT_CLOSE);
                    nextStageSubStep(selectWork);
                    return;
                case CLOSE_WAIT_SLOTS:
                    if (selSlot->close() == 1) {
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case CLOSE_OPEN_AREAS:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case CLOSE_WAIT_AREAS:
                    if (dataSel->openSlotSaveArea(0) == 1) {
                        nextStageSubStep(selectWork);
                        return;
                    }
                    break;
                case CLOSE_SHOW_PLAYERS:
                    dataSel->clearStatesFrom(0);
                    nextStageSubStep(selectWork);
                    return;
                case CLOSE_WAIT_PLAYERS:
                    if (dataSel->showAccessPlayers(0) == 1) {
                        if (selectWork->_sysStat3 == 0) {
                            setStage(selectWork, STAGE_CARD_DONE);
                            selectWork->_utilReturn = UTIL_OK;
                            return;
                        }
                        nextStageStep(selectWork);
                        return;
                    }
                    break;
                }
                break;
            case SAVING_CARD_GONE:
                /* the data was still saved */
                switch (selectWork->_sysStat3) {
                case ASK_SAY:
                    mesWin->requestPrompt(playerMessage(ram->getRamNo(), LOAD_MSG_SAVED));
                    NextStageTick(selectWork);
                    return;
                case ASK_SAID:
                    if (mesWin->getIsCtrl() == 0) {
                        setStageStep(selectWork, SAVING_ABORT);
                        return;
                    }
                    break;
                }
                break;
            case SAVING_ABORT:
                /* the card is gone: closes everything of it */
                switch (selectWork->getSysStat2()) {
                case PHASE_START:
                    mesWin->cancel();
                    nextStageSubStep(selectWork);
                    dataSel->clearStatesFrom(0);
                    return;
                case PHASE_WAIT:
                    if (dataSel->closeAll(0) == 1) {
                        setStage(selectWork, STAGE_CARD_DONE);
                        selectWork->_utilReturn = UTIL_CARD_GONE;
                        return;
                    }
                    break;
                }
                break;
            }
            break;
        }
        case STAGE_SAVE_CARD: {
            beNDMWLoadSavePlWork *cardWork = common->getFlagWork()->get(ram->getRamNo());
            switch (cardWork->getSysStat1()) {
            case CARD_STEP_CHECK:
                /* can the card be used? */
                switch (common->stepCheckMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, CARD_STEP_LEVEL)) {
                case STEP_RUNNING:
                    break;
                case STEP_DONE:
                    setStageStep(cardWork, CARD_STEP_ATTACH);
                    return;
                case STEP_FAILED:
                    switch (common->getMcUtilCtrl()->getResult()) {
                    case APIRES_OK:
                        setStageStep(cardWork, CARD_STEP_ATTACH);
                        return;
                    case APIRES_NO_DATA:
                    case APIRES_NG:
                        setStageStep(cardWork, CARD_STEP_ASK_CREATE);
                        return;
                    case APIRES_NEED_FORMAT:
                        setStageStep(cardWork, CARD_STEP_ASK_FORMAT);
                        return;
                    case APIRES_CONNECT_NOT:
                        cardError(cardWork, false);
                        return;
                    default:
                        cardError(cardWork, false);
                        return;
                    }
                    break;
                }
                break;
            case CARD_STEP_ASK_CREATE:
                if (common->getMcUtilCtrl()->_slot->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_CARD_GONE;
                    return;
                }
                CardQuestion(ram, common->_kindHard, CARD_MSG_ASK_CREATE, CARD_MSG_CREATE_CHOICE, noticeText, questionText);
                switch (common->stepNoticeQuestion(ram->getRamNo(), mesWin, noticeText, questionText, 0, CARD_STEP_LEVEL)) {
                case STEP_RUNNING:
                    break;
                case STEP_DONE:
                    setStageStep(cardWork, CARD_STEP_CREATE);
                    return;
                case STEP_FAILED:
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_GIVEN_UP;
                    return;
                }
                break;
            case CARD_STEP_CREATE:
                switch (cardWork->getSysStat2()) {
                case PHASE_START:
                    _system_->_isResetEnable = false;
                    nextStageSubStep(cardWork);
                    return;
                case PHASE_WAIT: {
                    int result = common->stepCreateSaveFile(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, CARD_STEP_LEVEL);
                    switch (result) {
                    case STEP_RUNNING:
                        break;
                    case STEP_DONE:
                        setStageStep(cardWork, CARD_STEP_ATTACH);
                        break;
                    case STEP_FAILED:
                        switch (common->getMcUtilCtrl()->getResult()) {
                        case APIRES_NEED_FORMAT:
                            setStageStep(cardWork, CARD_STEP_ASK_FORMAT);
                            break;
                        case APIRES_ENP_MEM:
                        case APIRES_ENP_FILE:
                            cardError(cardWork, true);
                            cardWork->_utilReturn = UTIL_GIVEN_UP;
                            break;
                        case APIRES_NG:
                        case APIRES_NO_DATA:
                        case APIRES_NOT_USE:
                        case APIRES_NOT_RDY:
                        case APIRES_BREAK_SDT:
                        case APIRES_ANOTHER:
                        case APIRES_CONNECT_NOT:
                        default:
                            cardError(cardWork, true);
                            cardWork->_utilReturn = UTIL_GIVEN_UP;
                            break;
                        }
                        break;
                    }
                    if (result != STEP_RUNNING) {
                        _system_->_isResetEnable = true;
                        return;
                    }
                    break;
                }
                }
                break;
            case CARD_STEP_ASK_FORMAT:
                if (common->getMcUtilCtrl()->_slot->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_CARD_GONE;
                    return;
                }
                CardQuestion(ram, common->_kindHard, CARD_MSG_ASK_FORMAT, CARD_MSG_FORMAT_CHOICE, noticeText, questionText);
                switch (common->stepNoticeQuestion(ram->getRamNo(), mesWin, noticeText, questionText, 1, CARD_STEP_LEVEL)) {
                case STEP_RUNNING:
                    break;
                case STEP_DONE:
                    setStageStep(cardWork, CARD_STEP_FORMAT);
                    return;
                case STEP_FAILED:
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_GIVEN_UP;
                    return;
                }
                break;
            case CARD_STEP_FORMAT:
                switch (cardWork->getSysStat2()) {
                case PHASE_START:
                    mesWin->requestMessage(cardMessage(ram, common->_kindHard, CARD_MSG_FORMATTING));
                    _system_->_isResetEnable = false;
                    nextStageSubStep(cardWork);
                    return;
                case PHASE_WAIT: {
                    int result = common->stepFormatMemoryCard(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, CARD_STEP_LEVEL);
                    switch (result) {
                    case STEP_RUNNING:
                        break;
                    case STEP_DONE:
                        setStageStep(cardWork, CARD_STEP_ASK_CREATE);
                        break;
                    case STEP_FAILED:
                        switch (common->getMcUtilCtrl()->getResult()) {
                        case APIRES_CONNECT_NOT:
                            cardError(cardWork, false);
                            cardWork->_utilReturn = UTIL_CARD_GONE;
                            break;
                        case APIRES_NG:
                        case APIRES_NO_DATA:
                        case APIRES_NOT_USE:
                        case APIRES_NOT_RDY:
                        case APIRES_NEED_FORMAT:
                        case APIRES_BREAK_SDT:
                        case APIRES_ENP_MEM:
                        case APIRES_ENP_FILE:
                        case APIRES_ANOTHER:
                        default:
                            cardWork->_utilReturn = UTIL_CARD_GONE;
                            cardError(cardWork, false);
                            break;
                        }
                        break;
                    }
                    if (result != STEP_RUNNING) {
                        _system_->_isResetEnable = true;
                        return;
                    }
                    break;
                }
                }
                break;
            case CARD_STEP_ATTACH: {
                /* another player may have read this card already: they share one copy of its data */
                beNDMWLoadSlotPlayer *slotPlayer = 0;
                for (int slot = 0; slot < common->getSlotSaveData()->getCount(); slot++) {
                    beNDMWLoadSlotPlayer *candidate = common->getSlotSaveData()->get(slot);
                    if (candidate->_connectNO == selSlot->_mcSelPoint) {
                        slotPlayer = common->getSlotSaveData()->get(slot);
                        break;
                    }
                }
                if (slotPlayer == 0) {
                    if (common->getMcUtilCtrl()->getIsUseUtil()) {
                        nextStageStep(cardWork);
                        return;
                    }
                } else {
                    slotPlayer->_accessPlList->append(ram->getRamNo());
                    cardWork->_haveSaveData = slotPlayer;
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_OK;
                    return;
                }
                break;
            }
            case CARD_STEP_READ:
                switch (common->stepReadMedia(ram->getRamNo(), mesWin, selSlot->_mcSelPoint, CARD_STEP_LEVEL)) {
                case STEP_RUNNING:
                    break;
                case STEP_DONE:
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_OK;
                    return;
                case STEP_FAILED:
                    switch (common->getMcUtilCtrl()->getResult()) {
                    case APIRES_NEED_FORMAT:
                        setStageStep(cardWork, CARD_STEP_ASK_FORMAT);
                        return;
                    case APIRES_ENP_MEM:
                    case APIRES_ENP_FILE:
                        cardError(cardWork, false);
                        cardWork->_utilReturn = UTIL_GIVEN_UP;
                        return;
                    case APIRES_BREAK_SDT:
                        nextStageStep(cardWork);
                        return;
                    case APIRES_NG:
                    case APIRES_NO_DATA:
                    case APIRES_NOT_USE:
                    case APIRES_NOT_RDY:
                    case APIRES_ANOTHER:
                    case APIRES_CONNECT_NOT:
                    default:
                        cardError(cardWork, false);
                        cardWork->_utilReturn = UTIL_GIVEN_UP;
                        return;
                    }
                    break;
                }
                break;
            case CARD_STEP_ASK_REPLACE:
                /* the game data is damaged: replace it by four empty areas? */
                if (common->getMcUtilCtrl()->_slot->get(selSlot->_mcSelPoint)->_isConnect != 1) {
                    mesWin->cancel();
                    setStage(cardWork, STAGE_CARD_DONE);
                    cardWork->_utilReturn = UTIL_CARD_GONE;
                    return;
                }
                switch (cardWork->getSysStat2()) {
                case REPLACE_SAY_CORRUPTED:
                    mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_FILE_CORRUPTED));
                    nextStageSubStep(cardWork);
                    return;
                case REPLACE_CORRUPTED_READ:
                    if (mesWin->getIsCtrl() == 0) {
                        nextStageSubStep(cardWork);
                        return;
                    }
                    break;
                case REPLACE_SAY_ASK:
                    mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_ASK_REPLACE_FILE));
                    nextStageSubStep(cardWork);
                    return;
                case REPLACE_ASK_READ:
                    if (mesWin->getIsCtrl() == 0) {
                        nextStageSubStep(cardWork);
                        return;
                    }
                    break;
                case REPLACE_QUESTION:
                    mesWin->requestQuestion(cardMessage(ram, common->_kindHard, CARD_MSG_REPLACE_CHOICE), 0);
                    nextStageSubStep(cardWork);
                    return;
                case REPLACE_ANSWER:
                    if (mesWin->getIsCtrl() == 0) {
                        switch (mesWin->getCurPoint()) {
                        case 0:
                            nextStageSubStep(cardWork);
                            return;
                        case 1:
                            cardWork->_utilReturn = UTIL_GIVEN_UP;
                            setStage(cardWork, STAGE_CARD_DONE);
                            return;
                        }
                    }
                    break;
                case REPLACE_WITH_EMPTY: {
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
                    common->getSlotSaveData()->append(newSlotPlayer);
                    cardWork->_haveSaveData = newSlotPlayer;
                    }
                    cardWork->_utilReturn = UTIL_OK;
                    setStage(cardWork, STAGE_CARD_DONE);
                    return;
                }
                }
                break;
            }
            break;
        }
        case STAGE_CARD_ERROR: {
            /* matching construct: without the cast 14 words differ */
            beNDMWLoadSavePlWork *errorWork = (beNDMWLoadSavePlWork *)common->getFlagWork()->get(ram->getRamNo());
            if (common->_kindHard == HARDWARE_XBOX) {
                selSlot->updateSelection(0, 0);
            }
            switch (errorWork->getSysStat1()) {
            case 0:
            switch (errorWork->getSysStat2()) {
            case PHASE_START: {
                beNDMWMcUtilCtrl *mcUtil = common->getMcUtilCtrl();
                if (mcUtil->_isFormatRun == 1) {
                    ShowSlotMarks(selSlot, mcUtil->_result);
                    mesWin->requestPrompt(cardMessage(ram, common->_kindHard, AFTER_FORMAT_MESSAGE));
                } else if (mcUtil->_slot->get(selSlot->_mcSelPoint)->_isConnect == true) {
                    int cardResult = common->getMcUtilCtrl()->getResult();
                    if (common->_kindHard != HARDWARE_XBOX) {
                        ShowSlotMarks(selSlot, cardResult);
                    }
                    switch (cardResult) {
                    case APIRES_NEED_FORMAT:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_NOT_INITIALIZED));
                        break;
                    case APIRES_ENP_MEM:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_TOO_FULL));
                        break;
                    case APIRES_ENP_FILE:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_TOO_MANY_FILES));
                        break;
                    case APIRES_NOT_USE:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_DAMAGED));
                        break;
                    case APIRES_NOT_RDY:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_NOT_READY));
                        break;
                    case APIRES_BREAK_SDT:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_DATA_DAMAGED));
                        break;
                    case APIRES_CONNECT_NOT:
                        mesWin->requestPrompt(errorMessage(ram, common->_kindHard, CARD_MSG_NOT_INSERTED));
                        break;
                    case APIRES_NO_DATA:
                        mesWin->requestPrompt(cardMessage(ram, common->_kindHard, CARD_MSG_NO_GAME_DATA));
                        break;
                    case APIRES_NG:
                    case APIRES_ANOTHER:
                    default:
                        mesWin->requestPrompt(errorMessage(ram, common->_kindHard, CARD_MSG_WRITE_FAILED));
                        break;
                    }
                } else {
                    if (common->_kindHard != HARDWARE_XBOX) {
                        selSlot->refreshSlotMarks(selSlot->_mcSelPoint);
                    }
                    mesWin->requestPrompt(errorMessage(ram, common->_kindHard, CARD_MSG_NOT_INSERTED));
                }
                nextStageSubStep(errorWork);
                return;
            }
            case PHASE_WAIT:
                if (mesWin->getIsCtrl() == 0) {
                    errorWork->_utilReturn = UTIL_GIVEN_UP;
                    setStage(errorWork, STAGE_CARD_DONE);
                    return;
                }
                break;
            }
            break;
            }
            break;
        }
        case STAGE_CARD_DONE:
            for (int index = 0; index < 4; index++) {
                setStage(common->getFlagWork()->get(index), STAGE_RESUME);
            }
            return;
        case STAGE_RESUME:
            mesWin->endSystemMessage();
            setStage(common->getFlagWork()->get(ram->getRamNo()), STAGE_SCREENS);
            common->getFlagWork()->get(ram->getRamNo())->setIsCtrl(true);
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

/* GENERATE builds one player's screen, once: his control record, the record all four share, and the parts of the screen (texts,
 * models, message window, card slots, two status windows, the choice of an area), each with the parts it needs. LINKCOMMON
 * hands over a shared record, ISENTRY and ISRDY count the players who take part and those who are ready, ONCTRL and OFFCTRL
 * switch his pad, and SETSELECT_DATA at the end takes a player out of the game who has left. */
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
