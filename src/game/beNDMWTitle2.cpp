#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWTitle2CtrlData.h"
#include "dw4/game/ndmw/beNDMWTitle2Info.h"
#include "dw4/game/ndmw/beNDMWTitle2Option.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/padBits.h"
#include "dw4/game/ndmw/loadMessages.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/country.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/game/stateSteps.h"

namespace Gap {
namespace Bec {

extern "C" { bool g_commonSettingsValid; }

/* Outer state, CTRL._st0. */
enum TitleState {
    TitleStateWaitRun = 0,
    TitleStateLogo = 1,
    TitleStateMenu = 2,
    TitleStateOptions = 4,
    TitleStateFadeOut = 7,
    TitleStateLoadHandoff = 8
};
/* The steps of each state, _st1, and of the steps that have more than two of their own, _st2 and _st3. Most of the small switches that are left
 * with 0 and 1 do the same: 0 starts a model's motion, 1 waits for its end. While the options are edited 0 reads the pad, and 1 also writes the
 * texts anew; at the way on to beNDMWLoadCtrl2 0 sends the message and 1 does nothing more. */
enum LogoStep { LOGO_BEGIN = 0, LOGO_SHOW = 1, LOGO_PRESS_START = 2 };
enum PressStartStep { PRESS_START_OPEN = 0, PRESS_START_WAIT = 1, PRESS_START_PRESSED = 2 };
enum TimeoutStep { TIMEOUT_FADE_OUT = 1000, TIMEOUT_WAIT = 1001, TIMEOUT_LEAVE = 1002, TIMEOUT_LEFT = 1003 }; /* nobody presses Start: back to the publishers' logos */
enum MenuStep { MENU_OPEN = 0, MENU_CHOOSE = 1 };
enum ChooseStep { CHOOSE_BEGIN = 0, CHOOSE_WAIT = 1, CHOOSE_MOVED = 2, CHOOSE_CANCELLED = 3 };
enum OptionsStep { OPTIONS_OPEN = 0, OPTIONS_EDIT = 1, OPTIONS_CLOSE = 2, OPTIONS_BACK = 3, OPTIONS_NEW_LANGUAGE = 50 };
enum RestartStep { RESTART_FADE_OUT = 0, RESTART_WAIT = 1, RESTART_LEAVE = 2, RESTART_LEFT = 3 }; /* the title loads again in the new language */
/* CTRL._gameMenuCnt, the row under the cursor, and _gameMenuNext, where the row's motion leads. */
enum GameMenuRow { ROW_GAME_START = 0, ROW_OPTION = 1 };
enum GameMenuNext { NEXT_STAY = 0, NEXT_GAME = 1, NEXT_OPTIONS = 2, NEXT_LOGO = 3 };
/* Options window rows, "OPTION"._ctrlPos. Row 0 edits _comConf, row 1 _lightConf and row 2 the
 * country (only with _selLang != LANGUAGES_NONE); row 3 confirms. */
enum OptionRow { OptionRowCamera = 0, OptionRowLight = 1, OptionRowCountry = 2, OptionRowOk = 3 };
/* Which languages the option window offers (_selLang). No version uses the last. */
enum OptionLanguages { LANGUAGES_NONE, LANGUAGES_EUROPEAN, LANGUAGES_ALL };
/* The camera and the light have two settings each, 0 and 1. */
enum { LAST_SETTING = 1 };
/* Takes the camera and light settings the GAMERAM record holds, or the country's own when nothing is saved yet: the
 * light starts at 0 in Japan and at 1 elsewhere. _selLang says which languages the option window offers. */
void beNDMWTitle2Option::initSettings(beMessenger *messenger) {

    _messenger = messenger;
    if (g_commonSettingsValid == 1) {
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *commonSettings = (beDataObjList *)_messenger->getObject(0);
        _comConf = commonSettings->searchInt("CAMERAMODE")->_data;
        _lightConf = commonSettings->searchInt("LIGHTMODE")->_data;
        switch (g_country) {
        case COUNTRY_JAPAN:
            _selLang = LANGUAGES_NONE;
            break;
        case COUNTRY_USA:
            _selLang = LANGUAGES_NONE;
            break;
        case COUNTRY_ENGLAND:
        case COUNTRY_FRANCE:
        case COUNTRY_ITALY:
        case COUNTRY_GERMANY:
        case COUNTRY_SPAIN:
        default:
            _selLang = LANGUAGES_EUROPEAN;
            break;
        }
    } else {
        _comConf = 0;
        switch (g_country) {
        case COUNTRY_JAPAN:
            _lightConf = 0;
            _selLang = LANGUAGES_NONE;
            break;
        case COUNTRY_USA:
            _lightConf = 1;
            _selLang = LANGUAGES_NONE;
            break;
        case COUNTRY_ENGLAND:
        case COUNTRY_FRANCE:
        case COUNTRY_ITALY:
        case COUNTRY_GERMANY:
        case COUNTRY_SPAIN:
        default:
            _lightConf = 1;
            _selLang = LANGUAGES_EUROPEAN;
            break;
        }
    }
}

/* The language line of the option window. */
static inline void publishLanguage(beNDMWLoadIntf2TextOrder *text, int country) {
    switch (country) {
#if VERSION < VERSION_EUR
    default:
        text->publishIdLines(LOAD_MSG_OPTION_JAPAN, 0);
        break;
    case COUNTRY_USA:
        text->publishIdLines(LOAD_MSG_OPTION_USA, 0);
        break;
#else
    default:
#endif
    case COUNTRY_ENGLAND:
        text->publishIdLines(LOAD_MSG_OPTION_ENGLISH, 0);
        break;
    case COUNTRY_FRANCE:
        text->publishIdLines(LOAD_MSG_OPTION_FRENCH, 0);
        break;
    case COUNTRY_ITALY:
        text->publishIdLines(LOAD_MSG_OPTION_ITALIAN, 0);
        break;
    case COUNTRY_GERMANY:
        text->publishIdLines(LOAD_MSG_OPTION_GERMAN, 0);
        break;
    case COUNTRY_SPAIN:
        text->publishIdLines(LOAD_MSG_OPTION_SPANISH, 0);
        break;
    }
}

/* The stick on the option window: up and down move between its rows, left and right change the row's setting. No version
 * has French texts, so the European one steps over France. */
static inline void optionUp(beNDMWTitle2Option *option, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWTitle2CtrlData *ctrl) {
    int row = option->_ctrlPos;
    switch (option->_selLang) {
    case LANGUAGES_NONE:
        if (row == OptionRowOk) {
            row = OptionRowLight;
            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
            nextSubStep(ctrl);
        } else if (row != 0) {
            row = 0;
            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
            nextSubStep(ctrl);
        }
        break;
    case LANGUAGES_EUROPEAN:
    case LANGUAGES_ALL:
        row -= 1;
        if (row < 0) {
            row = 0;
        } else {
            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
            nextSubStep(ctrl);
        }
        break;
    }
    option->_ctrlPos = row;
}

static inline void optionDown(beNDMWTitle2Option *option, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWTitle2CtrlData *ctrl) {
    int row = option->_ctrlPos;
    switch (option->_selLang) {
    case LANGUAGES_NONE:
        if (row + 1 == OptionRowCountry) {
            row = OptionRowOk;
            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
            nextSubStep(ctrl);
            break;
        }
        /* fall through */
    case LANGUAGES_EUROPEAN:
    case LANGUAGES_ALL:
        row += 1;
        if (row > OptionRowOk) {
            row = OptionRowOk;
        } else {
            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
            nextSubStep(ctrl);
        }
        break;
    }
    option->_ctrlPos = row;
}

static inline void optionRight(beNDMWTitle2Option *option, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWTitle2CtrlData *ctrl) {
    switch (option->_ctrlPos) {
    case OptionRowCamera: {
        models->play(0, "j_optioncursor12", "SQ_LINERT00", 1);
        int nextCamera = option->_dispComConf + 1;
        if (nextCamera > LAST_SETTING) {
            nextCamera = 0;
        }
        option->_dispComConf = nextCamera;
        nextSubStep(ctrl);
        break;
    }
    case OptionRowLight: {
        models->play(0, "j_optioncursor12", "SQ_LINERT01", 1);
        int nextLight = option->_dispLightConf + 1;
        if (nextLight > LAST_SETTING) {
            nextLight = 0;
        }
        option->_dispLightConf = nextLight;
        nextSubStep(ctrl);
        break;
    }
    case OptionRowCountry:
        models->play(0, "j_optioncursor12", "SQ_LINERT02", 1);
        switch (option->_selLang) {
        case LANGUAGES_EUROPEAN: {
            int nextCountry = option->_dispCountryConf + 1;
            if (nextCountry > COUNTRY_SPAIN) {
                nextCountry = COUNTRY_ENGLAND;
            }
            if (VERSION >= VERSION_EUR && nextCountry == COUNTRY_FRANCE) nextCountry = COUNTRY_ITALY;
            option->_dispCountryConf = nextCountry;
            break;
        }
        case LANGUAGES_ALL: {
            int nextCountry = option->_dispCountryConf + 1;
            if (nextCountry > COUNTRY_SPAIN) {
                nextCountry = COUNTRY_JAPAN;
            }
            if (VERSION >= VERSION_EUR && nextCountry == COUNTRY_FRANCE) nextCountry = COUNTRY_ITALY;
            option->_dispCountryConf = nextCountry;
            break;
        }
        }
        nextSubStep(ctrl);
        break;
    case OptionRowOk:
        break;
    }
}

static inline void optionLeft(beNDMWTitle2Option *option, beNDMWLoadIntf2ComMdlCtrl *models, beNDMWTitle2CtrlData *ctrl) {
    switch (option->_ctrlPos) {
    case OptionRowCamera: {
        models->play(0, "j_optioncursor12", "SQ_LINELF00", 1);
        int previousCamera = option->_dispComConf - 1;
        if (previousCamera < 0) {
            previousCamera = LAST_SETTING;
        }
        option->_dispComConf = previousCamera;
        nextSubStep(ctrl);
        break;
    }
    case OptionRowLight: {
        models->play(0, "j_optioncursor12", "SQ_LINELF01", 1);
        int previousLight = option->_dispLightConf - 1;
        if (previousLight < 0) {
            previousLight = LAST_SETTING;
        }
        option->_dispLightConf = previousLight;
        nextSubStep(ctrl);
        break;
    }
    case OptionRowCountry:
        models->play(0, "j_optioncursor12", "SQ_LINELF02", 1);
        switch (option->_selLang) {
        case LANGUAGES_EUROPEAN: {
            int previousCountry = option->_dispCountryConf - 1;
            if (previousCountry < COUNTRY_ENGLAND) {
                previousCountry = COUNTRY_SPAIN;
            }
            if (VERSION >= VERSION_EUR && previousCountry == COUNTRY_FRANCE) previousCountry = COUNTRY_ENGLAND;
            option->_dispCountryConf = previousCountry;
            break;
        }
        case LANGUAGES_ALL: {
            int previousCountry = option->_dispCountryConf - 1;
            if (previousCountry < COUNTRY_JAPAN) {
                previousCountry = COUNTRY_SPAIN;
            }
            if (VERSION >= VERSION_EUR && previousCountry == COUNTRY_FRANCE) previousCountry = COUNTRY_ENGLAND;
            option->_dispCountryConf = previousCountry;
            break;
        }
        }
        nextSubStep(ctrl);
        break;
    case OptionRowOk:
        break;
    }
}

/* The title: the logo, "Press Start", the menu with Game Start and Option, the options, and the way on to beNDMWLoadCtrl2.
 * matching construct: the first two state steps are read through getSt1() and getSt2(); written as
 * `_st1++` they differ in 6 words and `_st2++` in 1610. */

/* Finds the pads and lets go of a memory-card utility that is left from an earlier title. */
void beNDMWTitle2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
    if (_mcUtilCtrl != 0) {
        _mcUtilCtrl = 0;
    }
}

/* Runs the title for one frame; the first call makes its records. Only player 1's pad counts. */
void beNDMWTitle2::updateRam(beBaseInfoRam *infoRam) {
    if (infoRam->_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> list = beBaseInfoDataList::_instantiateRefFromPool(userPool(this));
        infoRam->_dataList = list;
        igSmartPointer<beNDMWTitle2CtrlData> newCtrl = beNDMWTitle2CtrlData::_instantiateRefFromPool(userPool(this));
        infoRam->_dataList->append(newCtrl);
        {
            igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> newModels = beNDMWLoadIntf2ComMdlCtrl::_instantiateRefFromPool(userPool(this));
            infoRam->_dataList->append(newModels);
            newModels->_messenger = _messenger;
        }
        {
            igSmartPointer<beNDMWTitle2Option> newOption = beNDMWTitle2Option::_instantiateRefFromPool(userPool(this));
            newOption->initSettings(_messenger);
            infoRam->_dataList->append(newOption);
        }
        {
            igSmartPointer<beNDMWLoadIntf2TextOrder> newText = beNDMWLoadIntf2TextOrder::_instantiateRefFromPool(userPool(this));
            newText->_messenger = _messenger;
            newText->_lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
            infoRam->_dataList->append(newText);
        }
    }
    beNDMWTitle2CtrlData *ctrl = (beNDMWTitle2CtrlData *)infoRam->getData("CTRL");
    beNDMWLoadIntf2ComMdlCtrl *models = (beNDMWLoadIntf2ComMdlCtrl *)infoRam->getData("COMMDLCTRL");
    beNDMWLoadIntf2TextOrder *text = (beNDMWLoadIntf2TextOrder *)infoRam->getData("TEXTORDER");
    models->poll();
    bePadData *pad = _padManager->getPadForPlayer(0);
    int pressed = pad->_trigger;
    int stickDirs = pad->_lTrg | pad->_lRpt;
    int repeat = pad->_repeat;
    bool left = (stickDirs & STICK_LEFT) || ((pressed | repeat) & PAD_LEFT);
    bool right = (stickDirs & STICK_RIGHT) || ((pressed | repeat) & PAD_RIGHT);
    bool up = (stickDirs & STICK_UP) || ((pressed | repeat) & PAD_UP);
    bool down = (stickDirs & STICK_DOWN) || ((pressed | repeat) & PAD_DOWN);
    switch (ctrl->_st0) {
    case TitleStateWaitRun: /* Wait for TITLE2 RUN. */
        if (infoRam->_st0 == 1) {
            setState(ctrl, TitleStateLogo);
        }
        break;
    case TitleStateLogo: /* Logo, Press START and the attract-loop handoff. */
        switch (ctrl->_st1) {
        case LOGO_BEGIN:
            setStep(ctrl, ctrl->getSt1() + 1);
            break;
        case LOGO_SHOW:
            switch (ctrl->_st2) {
            case 0:
                if (models->isRunning(0, "j_startlogo") != 1) {
                    models->start(0, "j_startlogo", "SQ_OPEN", 1);
                }
                nextSubStep(ctrl);
                break;
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case LOGO_PRESS_START:
            switch (ctrl->_st2) {
            case PRESS_START_OPEN:
                switch (ctrl->_st3) {
                case 0:
                    models->start(0, "j_startmenu01", "SQ_OPEN", 1);
                    ctrl->_st3++;
                    break;
                case 1:
                    if (models->isOpenQueueEmpty() == 1) {
                        nextSubStep(ctrl);
                    }
                    break;
                }
                break;
            case PRESS_START_WAIT:
                switch (ctrl->_st3) {
                case 0:
                    if (pressed & PAD_START) {
                        setSubStep(ctrl, ctrl->getSt2() + 1);
                        break;
                    }
                    _messenger->selectReceivers("MODELCTRL",
                                                "j_startmenu01", 0);
                    _messenger->appendString("SQ_LINESL00");
                    _messenger->dispatchSelected("ISSEQNAME");
                    if (_messenger->getBool(0) != 1) {
                        ctrl->_st3 = TIMEOUT_FADE_OUT; /* the window has closed by itself: nobody pressed Start */
                    }
                    break;
                case TIMEOUT_FADE_OUT:
                    ctrl->_st3 = TIMEOUT_WAIT;
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                          "GENERATE");
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                          "SQ_BLOUT30");
                    break;
                case TIMEOUT_WAIT:
                    _messenger->sendNamed("MODELCTRL", "j_startmenu01", 0,
                                          "ISRUN");
                    if (_messenger->getBool(0) == 0) {
                        ctrl->_st3 = TIMEOUT_LEAVE;
                    }
                    break;
                case TIMEOUT_LEAVE:
                    _messenger->selectGroup("STAGECTL");
                    _messenger->appendString("stagIS09");
                    _messenger->dispatchSelected("NEXTSTAGE");
                    ctrl->_st3 = TIMEOUT_LEFT;
                    break;
                case TIMEOUT_LEFT:
                    break;
                }
                break;
            case PRESS_START_PRESSED:
                switch (ctrl->_st3) {
                case 0:
                    models->close(0, "j_startmenu01", "SQ_LINEON00", 1);
                    ctrl->_st3++;
                    break;
                case 1:
                    if (models->isCloseQueueEmpty() == 1) {
                        setState(ctrl, TitleStateMenu);
                    }
                    break;
                }
                break;
            }
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case TitleStateMenu: /* Game Start / Option menu. */
        switch (ctrl->_st1) {
        case MENU_OPEN:
            switch (ctrl->_st2) {
            case 0:
                models->start(0, "j_startmenu02", "SQ_OPEN", 1);
                nextSubStep(ctrl);
                break;
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case MENU_CHOOSE:
            switch (ctrl->_st2) {
            case CHOOSE_BEGIN:
                ctrl->_gameMenuCnt = ROW_GAME_START;
                ctrl->_gameMenuNext = NEXT_STAY;
                nextSubStep(ctrl);
                break;
            case CHOOSE_WAIT:
                if (up) {
                    if (ctrl->_gameMenuCnt == ROW_OPTION) {
                        ctrl->_gameMenuCnt = ROW_GAME_START;
                        models->play(0, "j_startmenu02", "SQ_LINEUP00", 1);
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (down) {
                    if (ctrl->_gameMenuCnt == ROW_GAME_START) {
                        ctrl->_gameMenuCnt = ROW_OPTION;
                        models->play(0, "j_startmenu02", "SQ_LINEDW01", 1);
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (pressed & PAD_CROSS) {
                    if (ctrl->_gameMenuCnt == ROW_GAME_START) {
                        models->play(0, "j_startmenu02", "SQ_LINEON00", 1);
                        ctrl->_gameMenuNext = NEXT_GAME;
                    } else {
                        models->play(0, "j_startmenu02", "SQ_LINEON01", 1);
                        ctrl->_gameMenuNext = NEXT_OPTIONS;
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (pressed & PAD_CIRCLE) {
                    models->close(0, "j_startmenu02", "SQ_CANCEL", 1);
                    setSubStep(ctrl, CHOOSE_CANCELLED);
                }
                break;
            case CHOOSE_MOVED:
                switch (ctrl->_st3) {
                case 0:
                    if (models->isOpenQueueEmpty() == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case NEXT_STAY:
                            setSubStep(ctrl, CHOOSE_WAIT);
                            break;
                        case NEXT_GAME:
                        case NEXT_OPTIONS:
                            models->close(0, "j_startlogo", "SQ_CLOSE", 1);
                            ctrl->_st3++;
                            break;
                        case NEXT_LOGO:
                            setState(ctrl, TitleStateLogo);
                            break;
                        }
                    }
                    break;
                case 1:
                    if (models->isCloseQueueEmpty() == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case NEXT_GAME:
                            setState(ctrl, TitleStateFadeOut);
                            break;
                        case NEXT_OPTIONS:
                            setState(ctrl, TitleStateOptions);
                            break;
                        }
                    }
                    break;
                }
                break;
            case CHOOSE_CANCELLED:
                if (models->isCloseQueueEmpty() == 1) {
                    setState(ctrl, TitleStateLogo);
                }
                break;
            }
            break;
        }
        break;
    case TitleStateOptions: /* Options and saved-setting publication. */ {
        beNDMWTitle2Option *option = (beNDMWTitle2Option *)infoRam->getData("OPTION");
        switch (ctrl->_st1) {
        case OPTIONS_OPEN:
            switch (ctrl->_st2) {
            case 0: {
                if (option->_comConf == 0) {
                    option->_dispComConf = 0;
                } else {
                    option->_dispComConf = 1;
                }
                if (option->_lightConf == 0) {
                    option->_dispLightConf = 0;
                } else {
                    option->_dispLightConf = 1;
                }
                int country = g_country;
                option->_oldCountry = country;
                switch (country) {
                default:
                case COUNTRY_JAPAN: option->_dispCountryConf = COUNTRY_JAPAN; break;
                case COUNTRY_USA: option->_dispCountryConf = COUNTRY_USA; break;
                case COUNTRY_ENGLAND: option->_dispCountryConf = COUNTRY_ENGLAND; break;
                case COUNTRY_FRANCE:
                case COUNTRY_ITALY: option->_dispCountryConf = COUNTRY_ITALY; break;
                case COUNTRY_GERMANY: option->_dispCountryConf = COUNTRY_GERMANY; break;
                case COUNTRY_SPAIN: option->_dispCountryConf = COUNTRY_SPAIN; break;
                }
                switch (option->_selLang) {
                case LANGUAGES_NONE:
                    models->start(0, "j_optionwin02", "SQ_BOPEN", 1);
                    break;
                case LANGUAGES_EUROPEAN:
                case LANGUAGES_ALL:
                    models->start(0, "j_optionwin02", "SQ_AOPEN", 1);
                    break;
                }
                models->start(0, "j_optioncursor11", "SQ_OPEN", 1);
                models->start(0, "j_optioncursor12", "SQ_OPEN", 1);
                option->_ctrlPos = 0;
                option->_isOK = false;
                nextSubStep(ctrl);
                break;
            }
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    text->publishIdLines(LOAD_MSG_OPTION_LABELS, 0);
                    if (option->_selLang != LANGUAGES_NONE) {
                        text->publishIdLines(LOAD_MSG_OPTION_LANGUAGE_LABEL, 0);
                        publishLanguage(text, option->_dispCountryConf);
                    }
                    if (option->_dispComConf == 0) {
                        text->publishIdLines(LOAD_MSG_OPTION_CAMERA_NEAR, 0);
                    } else {
                        text->publishIdLines(LOAD_MSG_OPTION_CAMERA_FAR, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        text->publishIdLines(LOAD_MSG_OPTION_LIGHT_SOFT, 0);
                    } else {
                        text->publishIdLines(LOAD_MSG_OPTION_LIGHT_HARD, 0);
                    }
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case OPTIONS_EDIT:
            switch (ctrl->_st2) {
            case 0:
#if VERSION >= VERSION_EUR
                if (left) {
                    optionLeft(option, models, ctrl);
                } else if (right) {
                    optionRight(option, models, ctrl);
                } else if (up) {
                    optionUp(option, models, ctrl);
                } else if (down) {
                    optionDown(option, models, ctrl);
#else
                if (up) {
                    optionUp(option, models, ctrl);
                } else if (down) {
                    optionDown(option, models, ctrl);
                } else if (right) {
                    optionRight(option, models, ctrl);
                } else if (left) {
                    optionLeft(option, models, ctrl);
#endif
                } else {
                    if (pressed & PAD_CROSS) {
                        switch (option->_ctrlPos) {
                        case OptionRowOk:
                            option->_isOK = true;
                            nextStep(ctrl);
                            break;
                        }
                        break;
                    }
                    if (pressed & PAD_CIRCLE) {
                        option->_isOK = true;
                        nextStep(ctrl);
                        break;
                    }
                }
                break;
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        models->play(0, "j_optioncursor11", "SQ_LINESL00", 0);
                        break;
                    case OptionRowLight:
                        models->play(0, "j_optioncursor11", "SQ_LINESL01", 0);
                        break;
                    case OptionRowCountry:
                        models->play(0, "j_optioncursor11", "SQ_LINESL02", 0);
                        break;
                    case OptionRowOk:
                        models->play(0, "j_optioncursor11", "SQ_LINESL03", 0);
                        break;
                    }
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        if (models->isRunning(0, "j_optioncursor12") == 1) {
                            models->play(0, "j_optioncursor12", "SQ_LINESL00", 0);
                        } else {
                            models->start(0, "j_optioncursor12", "SQ_LINESL00", 0);
                        }
                        break;
                    case OptionRowLight:
                        if (models->isRunning(0, "j_optioncursor12") == 1) {
                            models->play(0, "j_optioncursor12", "SQ_LINESL01", 0);
                        } else {
                            models->start(0, "j_optioncursor12", "SQ_LINESL01", 0);
                        }
                        break;
                    case OptionRowCountry:
                        if (models->isRunning(0, "j_optioncursor12") == 1) {
                            models->play(0, "j_optioncursor12", "SQ_LINESL02", 0);
                        } else {
                            models->start(0, "j_optioncursor12", "SQ_LINESL02", 0);
                        }
                        break;
                    case OptionRowOk:
                        if (models->isRunning(0, "j_optioncursor12") == 1) {
                            models->close(0, "j_optioncursor12", "SQ_CLOSE", 0);
                        }
                        break;
                    }
                    if (option->_selLang != LANGUAGES_NONE) {
                        text->publishIdLines(LOAD_MSG_OPTION_LANGUAGE_LABEL, 0);
                        publishLanguage(text, option->_dispCountryConf);
                    }
                    if (option->_dispComConf == 0) {
                        text->publishIdLines(LOAD_MSG_OPTION_CAMERA_NEAR, 0);
                    } else {
                        text->publishIdLines(LOAD_MSG_OPTION_CAMERA_FAR, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        text->publishIdLines(LOAD_MSG_OPTION_LIGHT_SOFT, 0);
                    } else {
                        text->publishIdLines(LOAD_MSG_OPTION_LIGHT_HARD, 0);
                    }
                    setSubStep(ctrl, 0);
                }
                break;
            }
            break;
        case OPTIONS_CLOSE:
            switch (ctrl->_st2) {
            case 0:
                switch (option->_ctrlPos) {
                case OptionRowCamera:
                    models->close(0, "j_optioncursor11", "SQ_LINEON00", 1);
                    break;
                case OptionRowLight:
                    models->close(0, "j_optioncursor11", "SQ_LINEON01", 1);
                    break;
                case OptionRowCountry:
                    models->close(0, "j_optioncursor11", "SQ_LINEON02", 1);
                    break;
                case OptionRowOk:
                    models->close(0, "j_optioncursor11", "SQ_LINEON03", 1);
                    break;
                }
                switch (option->_ctrlPos) {
                case OptionRowCamera:
                    models->close(0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                case OptionRowLight:
                    models->close(0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                case OptionRowCountry:
                    models->close(0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                }
                text->clearIdLines(LOAD_MSG_OPTION_LABELS);
                if (option->_selLang != LANGUAGES_NONE) {
                    text->clearIdLines(LOAD_MSG_OPTION_LANGUAGE_LABEL);
                    text->clearIdLines(LOAD_MSG_OPTION_SPANISH);
                }
                text->clearIdLines(LOAD_MSG_OPTION_CAMERA_NEAR);
                text->clearIdLines(LOAD_MSG_OPTION_LIGHT_HARD);
                nextSubStep(ctrl);
                break;
            case 1:
                if (models->isCloseQueueEmpty() == 1) {
                    nextSubStep(ctrl);
                }
                break;
            case 2:
                models->close(0, "j_optionwin02", "SQ_CLOSE", 1);
                nextSubStep(ctrl);
                break;
            case 3:
                if (models->isCloseQueueEmpty() == 1) {
                    if (option->_isOK == true) {
                        option->_comConf = option->_dispComConf;
                        option->_lightConf = option->_dispLightConf;
#if VERSION >= VERSION_EUR
                        switch (option->_dispCountryConf) {
                        default:
                        case COUNTRY_ENGLAND: g_country = COUNTRY_ENGLAND; break;
                        case COUNTRY_FRANCE:
                        case COUNTRY_ITALY: g_country = COUNTRY_ITALY; break;
                        case COUNTRY_GERMANY: g_country = COUNTRY_GERMANY; break;
                        case COUNTRY_SPAIN: g_country = COUNTRY_SPAIN; break;
                        }
#endif
                    }
                    if (g_country != option->_oldCountry) {
                        setStep(ctrl, OPTIONS_NEW_LANGUAGE);
                        break;
                    }
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case OPTIONS_BACK:
            switch (ctrl->_st2) {
            case 0:
                models->start(0, "j_startlogo", "SQ_OPEN", 1);
                nextSubStep(ctrl);
                break;
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    setState(ctrl, TitleStateMenu);
                }
                break;
            }
            break;
        case OPTIONS_NEW_LANGUAGE:
            switch (ctrl->_st2) {
            case RESTART_FADE_OUT:
                setSubStep(ctrl, RESTART_WAIT);
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                      "GENERATE");
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                      "SQ_BLOUT30");
                break;
            case RESTART_WAIT:
                _messenger->sendNamed("MODELCTRL", "j_startmenu01", 0,
                                      "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    setSubStep(ctrl, RESTART_LEAVE);
                }
                break;
            case RESTART_LEAVE: {
                _messenger->sendGroup("GAMERAM", "GETCOMMON");
                beDataObjList *commonSettings = (beDataObjList *)_messenger->getObject(0);
                int savedCameraMode = option->_comConf;
                int savedLightMode = option->_lightConf;
                /* Write the saved settings back into the GAMERAM common-settings records. */
                commonSettings->searchInt("CAMERAMODE")->_data = savedCameraMode;
                commonSettings->searchInt("LIGHTMODE")->_data = savedLightMode;
                g_commonSettingsValid = 1;
                _messenger->sendNamed("SOUND", 0, -1, "BGMSTOP");
                _messenger->sendNamed("SOUND", 0, -1, "ENVSTOP");
                _messenger->sendNamed("SOUND", 0, -1, "SESTOP");
                _messenger->selectGroup("STAGECTL");
                _messenger->appendString("stagIS08");
                _messenger->dispatchSelected("NEXTSTAGE");
                setSubStep(ctrl, RESTART_LEFT);
                break;
            }
            case RESTART_LEFT:
                break;
            }
            break;
        }
        break;
    }
    case TitleStateFadeOut: /* Fade out for Game Start. */
        switch (ctrl->_st1) {
        case 0:
            models->start(0, "i_fadewn01", "SQ_WTOUT60", 1);
            models->close(0, "j_startback", "SQ_CLOSE", 1);
            nextStep(ctrl);
            break;
        case 1:
            if (models->isCloseQueueEmpty() == 1) {
                setState(ctrl, TitleStateLoadHandoff);
            }
            break;
        }
        break;
    case TitleStateLoadHandoff: /* LOADCTRL2 GENERATE_TITLE handoff. */
        switch (ctrl->_st1) {
        case 0: {
            beNDMWTitle2Option *option = (beNDMWTitle2Option *)infoRam->getData("OPTION");
            int cameraMode = option->_comConf;
            int lightMode = option->_lightConf;
            _messenger->selectReceivers("LOADCTRL2", 0, 0);
            _messenger->appendInt(cameraMode);
            _messenger->appendInt(lightMode);
            _messenger->dispatchSelected("GENERATE_TITLE");
            nextStep(ctrl);
            break;
        }
        case 1:
            break;
        }
        break;
    /* Jump-table entries 3, 5, 6 and 9 are inert. */
    case 3:
    case 5:
    case 6:
    case 9:
    default:
        break;
    }
}

igMetaObject *beNDMWTitle2::getInfoMeta()
{
    return beNDMWTitle2Info::getClassMeta();
}

/* Registers the title as the receiver TITLE2. */
void beNDMWTitle2::onAddRam(beBaseInfoRam *info)
{
    _messenger->registerReceiverFromInfo(info, "TITLE2");
}

bool beNDMWTitle2::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {

    if (ram->_dataList == 0) {
        return true;
    }
    int command = _messenger->resolveEnumValue(getMessageMetaEnum(), message->_message);
    switch (command) {
    case RUN:
        setState(ram, 1);
        break;
    case GAMESTART:
        g_commonSettingsValid = 1;
        break;
    }
    return true;
}
}
}
