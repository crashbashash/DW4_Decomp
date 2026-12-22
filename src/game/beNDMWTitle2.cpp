#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igNamedObject.h"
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
/* Direction bits of the pad's left-stick words (_lTrg, _lRpt). */
enum PadStickDirection { DirUp = 0x01, DirRight = 0x02, DirDown = 0x04, DirLeft = 0x08 };
/* Button bits of the pad's pressed (_trigger) and repeat (_repeat) words. */
enum PadButton {
    ButtonStart = 0x0008,
    ButtonUp = 0x0010,
    ButtonRight = 0x0020,
    ButtonDown = 0x0040,
    ButtonLeft = 0x0080,
    ButtonCircle = 0x2000,
    ButtonCross = 0x4000
};
/* Options window rows, "OPTION"._ctrlPos. Row 0 edits _comConf, row 1 _lightConf and row 2 the
 * country (only with _selLang != 0); row 3 confirms. */
enum OptionRow { OptionRowCamera = 0, OptionRowLight = 1, OptionRowCountry = 2, OptionRowOk = 3 };
/* The Options window's text ids (messenger text order): the header, the two camera and light settings,
 * and the country header with its choices by _dispCountryConf. */
enum OptionText {
    TextOptionHeader = 0xF0001, TextCamera0, TextCamera1, TextLight0, TextLight1, TextCountryHeader,
    TextCountry0, TextCountry1, TextCountry2, TextCountry3, TextCountry5, TextCountry4, TextCountry6
};
/* Bind the messenger and load the Options settings. Once the title settings are valid, the saved
 * camera and light modes are read back from the GAMERAM GETCOMMON property group; otherwise the defaults are camera 0 and light 1. The language selector always
 * starts at 0. */

void beNDMWTitle2Option::initSettings(beMessenger *messenger) {

    _messenger = messenger;
    if (g_commonSettingsValid == 1) {
        _messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *commonSettings = (beDataObjList *)_messenger->getObject(0);
        _comConf = commonSettings->searchInt("CAMERAMODE")->_data;
        _lightConf = commonSettings->searchInt("LIGHTMODE")->_data;
        _selLang = 0;
        return;
    }
    _comConf = 0;
    _lightConf = 1;
    _selLang = 0;
}

/* The title-menu controller. updateRam is the per-frame update: a four-level state machine
 * (CTRL._st0.._st3) that drives the logo, the Press START wait, the Game Start / Option menu, the
 * Options window and the hand-off to beNDMWLoadCtrl2.
 * matching construct: the first two state steps are read through getSt1() and getSt2(); written as
 * `_st1++` they differ in 6 words and `_st2++` in 1610. */

void beNDMWTitle2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    }
    if (_mcUtilCtrl != 0) {
        _mcUtilCtrl = 0;
    }
}

/* per-frame title-menu update. Lazily builds the CTRL / COMMDLCTRL / "OPTION" / TEXTORDER objects in
 * the info record's property list, then runs the CTRL._st0.._st3 state machine. */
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
    bool left = (stickDirs & DirLeft) || ((pressed | repeat) & ButtonLeft);
    bool right = (stickDirs & DirRight) || ((pressed | repeat) & ButtonRight);
    bool up = (stickDirs & DirUp) || ((pressed | repeat) & ButtonUp);
    bool down = (stickDirs & DirDown) || ((pressed | repeat) & ButtonDown);
    switch (ctrl->_st0) {
    case TitleStateWaitRun: /* Wait for TITLE2 RUN. */
        if (infoRam->_st0 == 1) {
            setState(ctrl, TitleStateLogo);
        }
        break;
    case TitleStateLogo: /* Logo, Press START and the attract-loop handoff. */
        switch (ctrl->_st1) {
        case 0:
            setStep(ctrl, ctrl->getSt1() + 1);
            break;
        case 1:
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
        case 2:
            switch (ctrl->_st2) {
            case 0:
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
            case 1:
                switch (ctrl->_st3) {
                case 0x0:
                    if (pressed & ButtonStart) {
                        setSubStep(ctrl, ctrl->getSt2() + 1);
                        break;
                    }
                    _messenger->selectReceivers("MODELCTRL",
                                                "j_startmenu01", 0);
                    _messenger->appendString("SQ_LINESL00");
                    _messenger->dispatchSelected("ISSEQNAME");
                    if (_messenger->getBool(0) != 1) {
                        ctrl->_st3 = 0x3E8;
                    }
                    break;
                case 0x3E8:
                    ctrl->_st3 = 0x3E9;
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                          "GENERATE");
                    _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                          "SQ_BLOUT30");
                    break;
                case 0x3E9:
                    _messenger->sendNamed("MODELCTRL", "j_startmenu01", 0,
                                          "ISRUN");
                    if (_messenger->getBool(0) == 0) {
                        ctrl->_st3 = 0x3EA;
                    }
                    break;
                case 0x3EA:
                    _messenger->selectGroup("STAGECTL");
                    _messenger->appendString("stagIS09");
                    _messenger->dispatchSelected("NEXTSTAGE");
                    ctrl->_st3 = 0x3EB;
                    break;
                case 0x3EB:
                    break;
                }
                break;
            case 2:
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
        case 0:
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
        case 1:
            switch (ctrl->_st2) {
            case 0:
                ctrl->_gameMenuCnt = 0;
                ctrl->_gameMenuNext = 0;
                nextSubStep(ctrl);
                break;
            case 1:
                if (up) {
                    if (ctrl->_gameMenuCnt == 1) {
                        ctrl->_gameMenuCnt = 0;
                        models->play(0, "j_startmenu02", "SQ_LINEUP00", 1);
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (down) {
                    if (ctrl->_gameMenuCnt == 0) {
                        ctrl->_gameMenuCnt = 1;
                        models->play(0, "j_startmenu02", "SQ_LINEDW01", 1);
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (pressed & ButtonCross) {
                    if (ctrl->_gameMenuCnt == 0) {
                        models->play(0, "j_startmenu02", "SQ_LINEON00", 1);
                        ctrl->_gameMenuNext = 1;
                    } else {
                        models->play(0, "j_startmenu02", "SQ_LINEON01", 1);
                        ctrl->_gameMenuNext = 2;
                    }
                    nextSubStep(ctrl);
                    break;
                }
                if (pressed & ButtonCircle) {
                    models->close(0, "j_startmenu02", "SQ_CANCEL", 1);
                    setSubStep(ctrl, 3);
                }
                break;
            case 2:
                switch (ctrl->_st3) {
                case 0:
                    if (models->isOpenQueueEmpty() == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case 0:
                            setSubStep(ctrl, 1);
                            break;
                        case 1:
                        case 2:
                            models->close(0, "j_startlogo", "SQ_CLOSE", 1);
                            ctrl->_st3++;
                            break;
                        case 3:
                            setState(ctrl, TitleStateLogo);
                            break;
                        }
                    }
                    break;
                case 1:
                    if (models->isCloseQueueEmpty() == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case 1:
                            setState(ctrl, TitleStateFadeOut);
                            break;
                        case 2:
                            setState(ctrl, TitleStateOptions);
                            break;
                        }
                    }
                    break;
                }
                break;
            case 3:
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
        case 0:
            switch (ctrl->_st2) {
            case 0:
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
                option->_oldCountry = 1;
                option->_dispCountryConf = 1;
                switch (option->_selLang) {
                case 0:
                    models->start(0, "j_optionwin02", "SQ_BOPEN", 1);
                    break;
                case 1:
                case 2:
                    models->start(0, "j_optionwin02", "SQ_AOPEN", 1);
                    break;
                }
                models->start(0, "j_optioncursor11", "SQ_OPEN", 1);
                models->start(0, "j_optioncursor12", "SQ_OPEN", 1);
                option->_ctrlPos = 0;
                option->_isOK = false;
                nextSubStep(ctrl);
                break;
            case 1:
                if (models->isOpenQueueEmpty() == 1) {
                    text->publishIdLines(TextOptionHeader, 0);
                    if (option->_selLang != 0) {
                        text->publishIdLines(TextCountryHeader, 0);
                        switch (option->_dispCountryConf) {
                        default:
                            text->publishIdLines(TextCountry0, 0);
                            break;
                        case 1:
                            text->publishIdLines(TextCountry1, 0);
                            break;
                        case 2:
                            text->publishIdLines(TextCountry2, 0);
                            break;
                        case 3:
                            text->publishIdLines(TextCountry3, 0);
                            break;
                        case 4:
                            text->publishIdLines(TextCountry4, 0);
                            break;
                        case 5:
                            text->publishIdLines(TextCountry5, 0);
                            break;
                        case 6:
                            text->publishIdLines(TextCountry6, 0);
                            break;
                        }
                    }
                    if (option->_dispComConf == 0) {
                        text->publishIdLines(TextCamera0, 0);
                    } else {
                        text->publishIdLines(TextCamera1, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        text->publishIdLines(TextLight0, 0);
                    } else {
                        text->publishIdLines(TextLight1, 0);
                    }
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case 1:
            switch (ctrl->_st2) {
            case 0:
                if (up) {
                    int row = option->_ctrlPos;
                    switch (option->_selLang) {
                    case 0:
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
                    case 1:
                    case 2:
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
                    break;
                }
                if (down) {
                    int row = option->_ctrlPos;
                    switch (option->_selLang) {
                    case 0:
                        if (row + 1 == OptionRowCountry) {
                            row = OptionRowOk;
                            models->play(0, "j_optioncursor11", "SQ_MOVE", 1);
                            nextSubStep(ctrl);
                            break;
                        }
                        /* fall through */
                    case 1:
                    case 2:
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
                    break;
                }
                if (right) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera: {
                        models->play(0, "j_optioncursor12", "SQ_LINERT00", 1);
                        int nextComConf = option->_dispComConf + 1;
                        if (nextComConf > 1) {
                            nextComConf = 0;
                        }
                        option->_dispComConf = nextComConf;
                        nextSubStep(ctrl);
                        break;
                    }
                    case OptionRowLight: {
                        models->play(0, "j_optioncursor12", "SQ_LINERT01", 1);
                        int nextLightConf = option->_dispLightConf + 1;
                        if (nextLightConf > 1) {
                            nextLightConf = 0;
                        }
                        option->_dispLightConf = nextLightConf;
                        nextSubStep(ctrl);
                        break;
                    }
                    case OptionRowCountry:
                        models->play(0, "j_optioncursor12", "SQ_LINERT02", 1);
                        switch (option->_selLang) {
                        case 1: {
                            int nextCountryLang1 = option->_dispCountryConf + 1;
                            if (nextCountryLang1 > 6) {
                                nextCountryLang1 = 2;
                            }
                            option->_dispCountryConf = nextCountryLang1;
                            break;
                        }
                        case 2: {
                            int nextCountryLang2 = option->_dispCountryConf + 1;
                            if (nextCountryLang2 > 6) {
                                nextCountryLang2 = 0;
                            }
                            option->_dispCountryConf = nextCountryLang2;
                            break;
                        }
                        }
                        nextSubStep(ctrl);
                        break;
                    case OptionRowOk:
                        break;
                    }
                } else if (left) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera: {
                        models->play(0, "j_optioncursor12", "SQ_LINELF00", 1);
                        int prevComConf = option->_dispComConf - 1;
                        if (prevComConf < 0) {
                            prevComConf = 1;
                        }
                        option->_dispComConf = prevComConf;
                        nextSubStep(ctrl);
                        break;
                    }
                    case OptionRowLight: {
                        models->play(0, "j_optioncursor12", "SQ_LINELF01", 1);
                        int prevLightConf = option->_dispLightConf - 1;
                        if (prevLightConf < 0) {
                            prevLightConf = 1;
                        }
                        option->_dispLightConf = prevLightConf;
                        nextSubStep(ctrl);
                        break;
                    }
                    case OptionRowCountry:
                        models->play(0, "j_optioncursor12", "SQ_LINELF02", 1);
                        switch (option->_selLang) {
                        case 1: {
                            int prevCountryLang1 = option->_dispCountryConf - 1;
                            if (prevCountryLang1 < 2) {
                                prevCountryLang1 = 6;
                            }
                            option->_dispCountryConf = prevCountryLang1;
                            break;
                        }
                        case 2: {
                            int prevCountryLang2 = option->_dispCountryConf - 1;
                            if (prevCountryLang2 < 0) {
                                prevCountryLang2 = 6;
                            }
                            option->_dispCountryConf = prevCountryLang2;
                            break;
                        }
                        }
                        nextSubStep(ctrl);
                        break;
                    case OptionRowOk:
                        break;
                    }
                } else {
                    if (pressed & ButtonCross) {
                        switch (option->_ctrlPos) {
                        case OptionRowOk:
                            option->_isOK = true;
                            nextStep(ctrl);
                            break;
                        }
                        break;
                    }
                    if (pressed & ButtonCircle) {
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
                    if (option->_selLang != 0) {
                        text->publishIdLines(TextCountryHeader, 0);
                        switch (option->_dispCountryConf) {
                        default:
                            text->publishIdLines(TextCountry0, 0);
                            break;
                        case 1:
                            text->publishIdLines(TextCountry1, 0);
                            break;
                        case 2:
                            text->publishIdLines(TextCountry2, 0);
                            break;
                        case 3:
                            text->publishIdLines(TextCountry3, 0);
                            break;
                        case 4:
                            text->publishIdLines(TextCountry4, 0);
                            break;
                        case 5:
                            text->publishIdLines(TextCountry5, 0);
                            break;
                        case 6:
                            text->publishIdLines(TextCountry6, 0);
                            break;
                        }
                    }
                    if (option->_dispComConf == 0) {
                        text->publishIdLines(TextCamera0, 0);
                    } else {
                        text->publishIdLines(TextCamera1, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        text->publishIdLines(TextLight0, 0);
                    } else {
                        text->publishIdLines(TextLight1, 0);
                    }
                    setSubStep(ctrl, 0);
                }
                break;
            }
            break;
        case 2:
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
                text->publishLineListOnly(TextOptionHeader);
                if (option->_selLang != 0) {
                    text->publishLineListOnly(TextCountryHeader);
                    text->publishLineListOnly(TextCountry6);
                }
                text->publishLineListOnly(TextCamera0);
                text->publishLineListOnly(TextLight1);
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
                    }
                    if (option->_oldCountry != 1) {
                        setStep(ctrl, 0x32);
                        break;
                    }
                    nextStep(ctrl);
                }
                break;
            }
            break;
        case 3:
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
        case 50:
            switch (ctrl->_st2) {
            case 0:
                setSubStep(ctrl, 1);
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                      "GENERATE");
                _messenger->sendNamed("MODELCTRL", "i_fadewn01", 0,
                                      "SQ_BLOUT30");
                break;
            case 1:
                _messenger->sendNamed("MODELCTRL", "j_startmenu01", 0,
                                      "ISRUN");
                if (_messenger->getBool(0) == 0) {
                    setSubStep(ctrl, 2);
                }
                break;
            case 2: {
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
                setSubStep(ctrl, 3);
                break;
            }
            case 3:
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

/* Slot 29: register the controller as the TITLE2 message receiver. */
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
