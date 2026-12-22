#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/ndmw/beNDMWLogo.h"
#include "dw4/game/ndmw/beNDMWLogoCtrlData.h"
#include "dw4/game/ndmw/beNDMWLogoInfo.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/saveResult.h"
#include "dw4/game/ndmw/windowMessages.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

/* CTRL._st0: the boot-time memory-card check, the dialogue about a card it cannot use, the logo. */
enum LogoState { LogoStateCardCheck = 0, LogoStateCardError = 1, LogoStateRunLogo = 2, LogoStateDone = 3 };
/* CTRL._st1 under LogoStateCardCheck. */
enum CardCheckStep { CardCheckOpen = 0, CardCheckUse = 1, CardCheckFreeSize = 2, CardCheckClose = 100 };
/* CTRL._st2 under CardCheckOpen. */
enum OpenStep { OpenWindow = 0, OpenMakeUtil = 1, OpenGenerateUtil = 2, OpenWaitReady = 3 };
/* CTRL._st2 under CardCheckUse and CardCheckFreeSize, which take one slot after the other. Both ask about a slot in step 1, so
 * that nextSlot serves both. */
enum SlotStep { SlotsBegin = 0, SlotAsk = 1 };
enum CardUseStep { CardUseFindSave = 2, CardUseNextSlot = 3 };
enum FreeSizeStep { FreeSizeNextSlot = 2 };
/* The slots there are to check: the console's two, or with a multitap 1-A, 2, 1-B, 1-C and 1-D. */
enum { CONSOLE_SLOTS = 2, MULTITAP_SLOTS = 5 };
/* CTRL._st1 under LogoStateCardError. The question's first answer (_select 0) goes on to the logo;
 * the other shows one more message and checks the cards again. */
enum CardErrorStep {
    CardErrorOpen = 0,
    CardErrorExplain = 1,
    CardErrorAcknowledge = 2,
    CardErrorAsk = 3,
    CardErrorCloseAsk = 4,
    CardErrorDecide = 5,
    CardErrorRetryOpen = 6,
    CardErrorRetryExplain = 7,
    CardErrorRetryAcknowledge = 8,
    CardErrorRetryClose = 9,
    CardErrorSkip = 10
};
/* The numbers of txt_Tar.lua this screen uses, with their American texts. */
enum LogoMessage {
    LOGO_MSG_NO_CARD = 91000,       /* There are no memory cards (PS2) inserted. ... Do you wish to continue without saving? */
    LOGO_MSG_NO_CARD_CHOICE = 91001, /* Yes, continue. / No. Insert a another memory card (PS2). */
    LOGO_MSG_CARD_FULL = 91010,     /* Insufficient free space on memory card (PS2). ... Do you wish to continue? */
    LOGO_MSG_CARD_FULL_CHOICE = 91011,
    LOGO_MSG_CARD_UNUSABLE = 91020, /* This memory card (PS2) is corrupted. ... Do you wish to continue? */
    LOGO_MSG_CARD_UNUSABLE_CHOICE = 91021,
    LOGO_MSG_INSERT_CARD = 91100,   /* Insert a memory card (PS2) and press the button. */
    LOGO_MSG_CHECKING = 91200,      /* Checking memory card (PS2). Do not remove the memory card (PS2) ... */
    LOGO_MSG_SLOT_1 = 91300,        /* MEMORY CARD slot 1, and so on */
    LOGO_MSG_SLOT_2,
    LOGO_MSG_SLOT_1A,
    LOGO_MSG_SLOT_1B,
    LOGO_MSG_SLOT_1C,
    LOGO_MSG_SLOT_1D,
    LOGO_MSG_MULTITAP_SLOT_2
};
/* Bits of a slot's card result. */
enum CardFlag { CardUnusable = 0x04, CardFull = 0x08, CardPresent = 0x80 };

/* The step read afresh: `_st1 = CurrentStep(ctrl) + 1` reloads the value the switch tested. */
static inline int CurrentStep(const beNDMWLogoCtrlData *ctrl) {
    return ctrl->_st1;
}

/* Moves on to the next slot and asks about it, or goes to `doneStep` after the last one. */
static inline void nextSlot(beNDMWLogo *self, beNDMWLogoCtrlData *ctrl, int doneStep) {
    self->_connect++;
    if (self->_isMtap == 1) {
        if (self->_connect >= MULTITAP_SLOTS) {
            setStep(ctrl, doneStep);
        } else {
            setSubStep(ctrl, SlotAsk);
        }
    } else if (self->_connect >= CONSOLE_SLOTS) {
        setStep(ctrl, doneStep);
    } else {
        setSubStep(ctrl, SlotAsk);
    }
}

/* Picks the error to report: the first full card, else the first unusable one, else none (-1), which is told as "no card".
 * The slot of the card goes to _errTarget, which nothing reads. */
static inline void findCardError(beNDMWLogo *self) {
    bool found = false;
    self->_errTarget = 2;
    self->_errType = -1;
    for (int kind = 0; kind < 2 /* full, unusable */ && found == false; kind++) {
        for (int slot = 0; slot < MULTITAP_SLOTS && found == false; slot++) {
            switch (kind) {
            case 0:
                if (self->_cardResult[slot] & CardFull) {
                    self->_errType = CardFull;
                    found = true;
                    self->_errTarget = slot;
                }
                break;
            case 1:
                if (self->_cardResult[slot] & CardUnusable) {
                    self->_errType = CardUnusable;
                    found = true;
                    self->_errTarget = slot;
                }
                break;
            }
        }
    }
}

/* Writes the name of a slot into the window, when there is a multitap. */
static inline void showMultitapSlot(beNDMWLogo *self, int slot) {
    switch (slot) {
    case 0: self->runMessageScript(LOGO_MSG_SLOT_1A); break;
    case 1: self->runMessageScript(LOGO_MSG_MULTITAP_SLOT_2); break;
    case 2: self->runMessageScript(LOGO_MSG_SLOT_1B); break;
    case 3: self->runMessageScript(LOGO_MSG_SLOT_1C); break;
    case 4: self->runMessageScript(LOGO_MSG_SLOT_1D); break;
    }
}

/* The same without a multitap. */
static inline void showSlot(beNDMWLogo *self, int slot) {
    switch (slot) {
    case 0: self->runMessageScript(LOGO_MSG_SLOT_1); break;
    case 1: self->runMessageScript(LOGO_MSG_SLOT_2); break;
    }
}

/* Writes the names of the slots whose card has the fault `flag` into the window. */
static inline void showFlaggedSlots(beNDMWLogo *self, int flag) {
    if (self->_isMtap == 1) {
        for (int i = 0; i < MULTITAP_SLOTS; i++) {
            if (self->_cardResult[i] & flag) {
                showMultitapSlot(self, i);
            }
        }
    } else {
        for (int i = 0; i < CONSOLE_SLOTS; i++) {
            if (self->_cardResult[i] & flag) {
                showSlot(self, i);
            }
        }
    }
}

/* Writes the names of all slots into the window: none of them has a card. */
static inline void showAllSlots(beNDMWLogo *self) {
    if (self->_isMtap == 1) {
        for (int i = 0; i < MULTITAP_SLOTS; i++) {
            showMultitapSlot(self, i);
        }
    } else {
        for (int i = 0; i < CONSOLE_SLOTS; i++) {
            showSlot(self, i);
        }
    }
}

void beNDMWLogo::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
    if (_system_ == 0) {
        _system_ = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    }
}

/* Per-frame update. Each slot's card is checked for use, then for a save (FILEFIND); a second pass
 * asks the usable cards for room (GETFREESIZE). A save or room for one sets _isUseSave and goes on
 * to logo.lua; otherwise the first full or unusable card is reported and the player chooses to go
 * on without saving or to check again. */
void beNDMWLogo::updateRam(beBaseInfoRam *infoRam) {
    beNDMWMcUtilCtrl *util;

    if (infoRam->_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> createdList = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
        infoRam->_dataList = createdList;
        igSmartPointer<beNDMWLogoCtrlData> createdCtrl = beNDMWLogoCtrlData::_instantiateRefFromPool(userPool(this));
        infoRam->_dataList->append(createdCtrl);
    }
    beNDMWLogoCtrlData *ctrl = (beNDMWLogoCtrlData *)infoRam->getData("CTRL");
    _padManager->getPadForPlayer(0);
    switch (ctrl->_st0) {
    case LogoStateCardCheck:
        switch (ctrl->_st1) {
        case CardCheckOpen:
            switch (ctrl->_st2) {
            case OpenWindow:
                switch (ctrl->_st3) {
                case 0:
                    _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "GENERATE");
                    _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_OPEN");
                    ctrl->_st3++;
                    break;
                case 1:
                    if (isPlaying(this, "i_messwn", "SQ_OPEN") == false) {
                        runMessageScript(LOGO_MSG_CHECKING);
                        nextSubStep(ctrl);
                    }
                    break;
                }
                break;
            case OpenMakeUtil:
                _mcUtilCtrl = beNDMWMcUtilCtrl::_instantiateRefFromPool(userPool(this));
                _mcUtilCtrl->init(_messenger, 0);
                nextSubStep(ctrl);
                break;
            case OpenGenerateUtil:
                _mcUtilCtrl->generate();
                nextSubStep(ctrl);
                break;
            case OpenWaitReady:
                if (_mcUtilCtrl->checkReady() == 1) {
                    setStep(ctrl, CardCheckUse);
                }
                break;
            }
            break;
        case CardCheckUse:
            _mcUtilCtrl->update();
            switch (ctrl->_st2) {
            case SlotsBegin:
                _errTarget = -1;
                _errType = 2; /* findCardError sets both before they are used */
                _connect = 0;
                _isUseSave = 0;
                _cardResult[0] = 0;
                _cardResult[1] = 0;
                _cardResult[2] = 0;
                _cardResult[3] = 0;
                _cardResult[4] = 0;
                _isMtap = _mcUtilCtrl->_isMtap;
                nextSubStep(ctrl);
                break;
            case SlotAsk:
                switch (ctrl->_st3) {
                case 0:
                    _mcUtilCtrl->request(CARD_REQUEST_CHECK, _connect);
                    _isMtap = _mcUtilCtrl->_isMtap;
                    if (!_isMtap) {
                        _cardResult[2] = 0;
                        _cardResult[3] = 0;
                        _cardResult[4] = 0;
                    }
                    ctrl->_st3++;
                    break;
                case 1:
                    util = _mcUtilCtrl;
                    if (util->_isResult == 1) {
                        switch (util->_result) {
                        case APIRES_OK:
                            _cardResult[_connect]
 |= CardPresent;
                            nextSubStep(ctrl);
                            break;
                        case APIRES_NOT_USE:
                        case APIRES_CONNECT_NOT:
                            setSubStep(ctrl, CardUseNextSlot);
                            break;
                        case APIRES_NEED_FORMAT: /* the player can format it when he saves */
                            _isUseSave = 1;
                            setStep(ctrl, CardCheckClose);
                            break;
                        default:
                            _cardResult[_connect]
 |= CardUnusable;
                            setSubStep(ctrl, CardUseNextSlot);
                            break;
                        }
                    }
                    break;
                }
                break;
            case CardUseFindSave:
                switch (ctrl->_st3) {
                case 0:
                    _mcUtilCtrl->request(CARD_REQUEST_FIND_FILE, _connect);
                    ctrl->_st3++;
                    break;
                case 1:
                    util = _mcUtilCtrl;
                    if (util->_isResult == 1) {
                        switch (util->_result) {
                        case APIRES_OK:
                            _isUseSave = 1;
                            setStep(ctrl, CardCheckClose);
                            break;
                        default:
                        case APIRES_NOT_USE:
                        case APIRES_CONNECT_NOT:
                            nextSubStep(ctrl);
                            break;
                        }
                    }
                    break;
                }
                break;
            case CardUseNextSlot:
                nextSlot(this, ctrl, CardCheckFreeSize);
                break;
            }
            break;
        case CardCheckFreeSize:
            _mcUtilCtrl->update();
            switch (ctrl->_st2) {
            case SlotsBegin:
                _connect = 0;
                nextSubStep(ctrl);
                if (!_isMtap) {
                    _cardResult[2] = 0;
                    _cardResult[3] = 0;
                    _cardResult[4] = 0;
                }
                break;
            case SlotAsk:
                if (_cardResult[_connect]
 & CardPresent) {
                    switch (ctrl->_st3) {
                    case 0:
                        _mcUtilCtrl->request(CARD_REQUEST_FREE_SIZE, _connect);
                        ctrl->_st3++;
                        break;
                    case 1:
                        util = _mcUtilCtrl;
                        if (util->_isResult == 1) {
                            switch (util->_result) {
                            case APIRES_OK:
                                _isUseSave = 1;
                                setStep(ctrl, CardCheckClose);
                                break;
                            case APIRES_NOT_USE:
                            case APIRES_CONNECT_NOT:
                                setSubStep(ctrl, FreeSizeNextSlot);
                                break;
                            default:
                                _cardResult[_connect]
 |= CardFull;
                                nextSubStep(ctrl);
                                break;
                            }
                        }
                        break;
                    }
                } else {
                    setSubStep(ctrl, FreeSizeNextSlot);
                }
                break;
            case FreeSizeNextSlot:
                nextSlot(this, ctrl, CardCheckClose);
                break;
            }
            break;
        case CardCheckClose:
            switch (ctrl->_st2) {
            case 0:
                _isMtap = _mcUtilCtrl->_isMtap;
                _mcUtilCtrl->remove();
                nextSubStep(ctrl);
                break;
            case 1:
                if (_mcUtilCtrl->isRemoved() == true) {
                    _mcUtilCtrl = 0;
                    nextSubStep(ctrl);
                }
                break;
            case 2:
                switch (ctrl->_st3) {
                case 0:
                    _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_CLOSE");
                    clearMessageText();
                    ctrl->_st3++;
                    break;
                case 1:
                    _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "ISRUN");
                    if (_messenger->getBool(0) == false) {
                        if (_isUseSave == 1) {
                            setState(ctrl, LogoStateRunLogo);
                        } else {
                            setState(ctrl, LogoStateCardError);
                        }
                    }
                    break;
                }
                break;
            }
            break;
        }
        break;
    case LogoStateCardError:
        switch (ctrl->_st1) {
        case CardErrorOpen:
            _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_OPEN");
            _messenger->sendNamed("MODELCTRL", "i_memchkwn", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "i_memchkwn", 0, "SQ_OPEN");
            findCardError(this);
            nextStep(ctrl);
            break;
        case CardErrorExplain:
            if (isPlaying(this, "i_messwn", "SQ_OPEN") == false) {
                switch (_errType) {
                case CardUnusable:
                    showFlaggedSlots(this, CardUnusable);
                    runMessageScript(LOGO_MSG_CARD_UNUSABLE);
                    break;
                case CardFull:
                    showFlaggedSlots(this, CardFull);
                    runMessageScript(LOGO_MSG_CARD_FULL);
                    break;
                default:
                    showAllSlots(this);
                    runMessageScript(LOGO_MSG_NO_CARD);
                    break;
                }
                nextStep(ctrl);
            }
            break;
        case CardErrorAcknowledge:
            switch (ctrl->_st2) {
            case 0:
                _messenger->sendNamed("SELECTCTRL", "i_messky", 0, "GENERATE");
                nextSubStep(ctrl);
                break;
            case 1:
                _messenger->sendNamed("SELECTCTRL", "i_messky", 0, "ISEND");
                if (_messenger->getBool(0) == true) {
                    clearMessageText();
                    nextSubStep(ctrl);
                }
                break;
            case 2:
                _messenger->sendNamed("MODELCTRL", "i_memchkwn", 0, "SQ_CLOSE");
                clearMessageText();
                nextSubStep(ctrl);
                break;
            case 3:
                _messenger->sendNamed("MODELCTRL", "i_memchkwn", 0, "ISRUN");
                if (_messenger->getBool(0) == false) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case CardErrorAsk:
            switch (ctrl->_st2) {
            case 0:
                _messenger->selectReceivers("SELECTCTRL", "i_messcr", 0);
                _messenger->appendInt(2); /* answers */
                _messenger->appendString("NOCANCEL");
                _messenger->dispatchSelected("GENERATE");
                if (_errType == CardUnusable) {
                    runMessageScript(LOGO_MSG_CARD_UNUSABLE_CHOICE);
                } else if (_errType == CardFull) {
                    runMessageScript(LOGO_MSG_CARD_FULL_CHOICE);
                } else {
                    runMessageScript(LOGO_MSG_NO_CARD_CHOICE);
                }
                nextSubStep(ctrl);
                break;
            case 1:
                _messenger->sendNamed("SELECTCTRL", "i_messcr", 0, "ISEND");
                if (_messenger->getBool(0) == true) {
                    nextSubStep(ctrl);
                }
                break;
            case 2:
                _messenger->sendNamed("SELECTCTRL", "i_messcr", 0, "GETSELECT");
                _select = _messenger->getInt(0);
                nextStep(ctrl);
                break;
            }
            break;
        case CardErrorCloseAsk:
            switch (ctrl->_st2) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_CLOSE");
                clearMessageText();
                nextSubStep(ctrl);
                break;
            case 1:
                _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "ISRUN");
                if (_messenger->getBool(0) == false) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case CardErrorDecide:
            if (_select == 0) {
                setStep(ctrl, CardErrorSkip);
            } else {
                setStep(ctrl, CurrentStep(ctrl) + 1);
            }
            break;
        case CardErrorRetryOpen:
            _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "GENERATE");
            _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_OPEN");
            nextStep(ctrl);
            break;
        case CardErrorRetryExplain:
            if (isPlaying(this, "i_messwn", "SQ_OPEN") == false) {
                runMessageScript(LOGO_MSG_INSERT_CARD);
                nextStep(ctrl);
            }
            break;
        case CardErrorRetryAcknowledge:
            switch (ctrl->_st2) {
            case 0:
                _messenger->selectReceivers("SELECTCTRL", "i_messky", 0);
                _messenger->appendString("NOCANCEL");
                _messenger->dispatchSelected("GENERATE");
                nextSubStep(ctrl);
                break;
            case 1:
                _messenger->sendNamed("SELECTCTRL", "i_messky", 0, "ISEND");
                if (_messenger->getBool(0) == true) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case CardErrorRetryClose:
            switch (ctrl->_st2) {
            case 0:
                _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "SQ_CLOSE");
                clearMessageText();
                nextSubStep(ctrl);
                break;
            case 1:
                _messenger->sendNamed("MODELCTRL", "i_messwn", 0, "ISRUN");
                if (_messenger->getBool(0) == false) {
                    setState(ctrl, LogoStateCardCheck);
                }
                break;
            }
            break;
        case CardErrorSkip:
            setState(ctrl, LogoStateRunLogo);
            break;
        }
        break;
    case LogoStateRunLogo:
        g_mdlEntity = 0;
        ((beLua *)_insight->getManagerByType(beLua::getClassMeta()))->runNamedChunk("logo.lua", 0);
        setState(ctrl, LogoStateDone);
        break;
    case LogoStateDone:
        break;
    }
}

/* Shows message `callNo` through txt_Tar.lua. */
void beNDMWLogo::runMessageScript(int callNo) {
    beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
    g_txtCallNo = callNo;
    g_mdlEntity = 0;
    lua->runNamedChunk("txt_Tar.lua", 0);
}

static inline void clearTextElement(beNDMWLogo *self, const char *textType, const char *textName) {
    self->_messenger->selectReceivers("TEXTCTL", 0, -1);
    self->_messenger->appendString(textType);
    self->_messenger->appendString(textName);
    self->_messenger->appendString("CLR");
    self->_messenger->dispatchSelected("SWITCH");
}

/* Clears every text element the message scripts write. */
void beNDMWLogo::clearMessageText() {
    clearTextElement(this, "TALKFONT01", "font00");
    clearTextElement(this, "TALKFONT01", "font01");
    clearTextElement(this, "TALKFONT01", "font02");
    clearTextElement(this, "TALKFONT06", "font01");
    clearTextElement(this, "TALKFONT06", "font02");
    clearTextElement(this, "TALKFONT06", "font03");
    clearTextElement(this, "TALKFONT06", "font04");
    clearTextElement(this, "TALKFONT06", "font05");
}

igMetaObject *beNDMWLogo::getInfoMeta() {
    return beNDMWLogoInfo::getClassMeta();
}

void beNDMWLogo::onAddRam(beBaseInfoRam *info) {
    _messenger->registerReceiverFromInfo(info, "LOGO");
}

/* The controller's one message is resolved and ignored. */
bool beNDMWLogo::onMessage(beBaseInfoRam *infoRam, beMessengerWork *message) {
    if (infoRam->_dataList == 0) {
        return 1;
    }
    _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    return 1;
}
}
}
