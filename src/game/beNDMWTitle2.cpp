#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWTitle2CtrlData.h"
#include "dw4/game/ndmw/beNDMWTitle2Info.h"
#include "dw4/game/ndmw/beNDMWTitle2Option.h"
#include "dw4/game/bePadManager.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"

namespace Gap {
namespace Bec {

extern "C" { unsigned char g_commonSettingsValid; }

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
/* Bind the messenger and load the Options settings. Once the title settings are valid, the saved
 * camera and light modes are read back from the GAMERAM GETCOMMON property group (property record
 * value at +12); otherwise the defaults are camera 0 and light 1. The language selector always
 * starts at 0. */
#pragma push
#pragma readonly_strings on

void beNDMWTitle2Option::initSettings(beMessenger *messenger) {
    ::igObject *commonSettings;

    _messenger = messenger;
    if (g_commonSettingsValid == 1) {
        beMessenger_SendGroup((::beMessenger *)_messenger, "GAMERAM", "GETCOMMON");
        commonSettings = beMessenger_GetObject((::beMessenger *)_messenger, 0);
        _comConf = igProperty_GetRecord((::igObject *)commonSettings, "CAMERAMODE")->_data;
        _lightConf = igProperty_GetRecord((::igObject *)commonSettings, "LIGHTMODE")->_data;
        _selLang = 0;
        return;
    }
    _comConf = 0;
    _lightConf = 1;
    _selLang = 0;
}

/* The title-menu controller. vfunc_31 is the per-frame update: a four-level state machine
 * (CTRL._st0.._st3) that drives the logo, the Press START wait, the Game Start / Option menu, the
 * Options window and the hand-off to beNDMWLoadCtrl2. The numbers 0xf0001..0xf000d passed to the
 * text-order helper are Options text ids (0xf0001 header, 0xf0002/3 camera, 0xf0004/5 light,
 * 0xf0006 country header, 0xf0007..d country).
 * Matching constructs:
 *  - Local declaration order, the bool direction flags and the const state-field re-reads
 *    (`ctrl->_stN = stN(ctrl) + 1`) fix register allocation and reload points.
 *  - The two language locals (Up and Down handlers) are kept separate; merging them changes the
 *    register colouring. */

static inline int st1(const beNDMWTitle2CtrlData *data) { return data->_st1; }

static inline int st2(const beNDMWTitle2CtrlData *data) { return data->_st2; }

void beNDMWTitle2::prepare() {
    if (_padManager == 0) {
        _padManager = (bePadManager *)_insight->getManagerByType(Gap::Bec::bePadManager::getClassMeta());
    }
    if (_mcUtilCtrl != 0) {
        _mcUtilCtrl = 0;
    }
}

/* per-frame title-menu update. Lazily builds the CTRL / COMMDLCTRL / "OPTION" / TEXTORDER objects in
 * the info record's property list, then runs the CTRL._st0.._st3 state machine. */
void beNDMWTitle2::updateRam(beBaseInfoRam *infoRam) {
    bool left;
    bool right;
    int stickDirs;
    int languageUp;
    int languageDown;
    int savedLightMode;
    int cameraMode;
    int commonSettings;
    int lightMode;
    int pressed;
    int savedCameraMode;
    int repeat;
    int rowUp;
    int rowDown;
    bool up;
    bool down;
    int nextComConf;
    int nextLightConf;
    int nextCountryLang1;
    int nextCountryLang2;
    int prevComConf;
    int prevLightConf;
    int prevCountryLang1;
    int prevCountryLang2;
    beNDMWTitle2CtrlData *ctrl;
    beNDMWLoadIntf2ComMdlCtrl *models;
    beNDMWLoadIntf2TextOrder *text;
    beNDMWTitle2Option *option;
    bePadData *pad;

    if (infoRam->_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateFromPool(poolFor(this)));
        infoRam->_dataList = list;
        igSmartPointer<beNDMWTitle2CtrlData> newCtrl(beNDMWTitle2CtrlData::_instantiateFromPool(poolFor(this)));
        infoRam->_dataList->append(newCtrl);
        {
            igSmartPointer<beNDMWLoadIntf2ComMdlCtrl> newModels(beNDMWLoadIntf2ComMdlCtrl::_instantiateFromPool(poolFor(this)));
            infoRam->_dataList->append(newModels);
            newModels->_messenger = _messenger;
        }
        {
            igSmartPointer<beNDMWTitle2Option> newOption(beNDMWTitle2Option::_instantiateFromPool(poolFor(this)));
            newOption->initSettings(_messenger);
            infoRam->_dataList->append(newOption);
        }
        {
            igSmartPointer<beNDMWLoadIntf2TextOrder> newText(beNDMWLoadIntf2TextOrder::_instantiateFromPool(poolFor(this)));
            newText->_messenger = _messenger;
            newText->_lua = (beLua *)_insight->getManagerByType(g_beLua_metaObject);
            infoRam->_dataList->append(newText);
        }
    }
    ensureDataList(infoRam);
    ctrl = (beNDMWTitle2CtrlData *)infoRam->_dataList->search((igStringMetaField *)igNamedObject::k_name, "CTRL");
    ensureDataList(infoRam);
    models = (beNDMWLoadIntf2ComMdlCtrl *)infoRam->_dataList->search((igStringMetaField *)igNamedObject::k_name, "COMMDLCTRL");
    ensureDataList(infoRam);
    text = (beNDMWLoadIntf2TextOrder *)infoRam->_dataList->search((igStringMetaField *)igNamedObject::k_name, "TEXTORDER");
    beNDMWLoadIntf2ComMdlCtrl__Poll((::beNDMWLoadIntf2ComMdlCtrl *)models);
    pad = (bePadData *)(bePadManager_GetPadForPlayer((::bePadManager *)_padManager.p, 0));
    pressed = pad->_trigger;
    left = 1;
    stickDirs = pad->_lTrg | pad->_lRpt;
    repeat = pad->_repeat;
    if (!(stickDirs & DirLeft) && !((pressed | repeat) & ButtonLeft)) {
        left = 0;
    }
    right = 1;
    if (!(stickDirs & DirRight) && !((pressed | repeat) & ButtonRight)) {
        right = 0;
    }
    up = 1;
    if (!(stickDirs & DirUp) && !((pressed | repeat) & ButtonUp)) {
        up = 0;
    }
    down = 1;
    if (!(stickDirs & DirDown) && !((pressed | repeat) & ButtonDown)) {
        down = 0;
    }
    switch (ctrl->_st0) {
    case TitleStateWaitRun: /* Wait for TITLE2 RUN. */
        if (infoRam->_st0 == 1) {
            ctrl->_st0 = TitleStateLogo;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            ctrl->_st1 = 0;
            goto done;
        }
        break;
    case TitleStateLogo: /* Logo, Press START and the attract-loop handoff. */
        switch (ctrl->_st1) {
        case 0:
            ctrl->_st1 = st1(ctrl) + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            goto done;
        case 1:
            switch (ctrl->_st2) {
            case 0:
                if (beNDMWLoadIntf2ComMdlCtrl__IsRunning((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startlogo") != 1) {
                    beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startlogo", "SQ_OPEN", 1);
                }
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    ctrl->_st1 = ctrl->_st1 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 2:
            switch (ctrl->_st2) {
            case 0:
                switch (ctrl->_st3) {
                case 0:
                    beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu01", "SQ_OPEN", 1);
                    ctrl->_st3 = ctrl->_st3 + 1;
                    goto done;
                case 1:
                    if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    }
                    break;
                }
                break;
            case 1:
                switch (ctrl->_st3) {
                case 0x0:
                    if (pressed & ButtonStart) {
                        ctrl->_st2 = st2(ctrl) + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    }
                    beMessenger_SelectReceivers((::beMessenger *)_messenger, "MODELCTRL",
                                                "j_startmenu01", 0);
                    beMessenger_AppendString((::beMessenger *)_messenger, "SQ_LINESL00");
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, "ISSEQNAME");
                    if (beMessenger_GetBool((::beMessenger *)_messenger, 0) != 1) {
                        ctrl->_st3 = 0x3E8;
                        goto done;
                    }
                    break;
                case 0x3E8:
                    ctrl->_st3 = 0x3E9;
                    beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0,
                                          "GENERATE");
                    beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0,
                                          "SQ_BLOUT30");
                    goto done;
                case 0x3E9:
                    beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_startmenu01", 0,
                                          "ISRUN");
                    if (beMessenger_GetBool((::beMessenger *)_messenger, 0) == 0) {
                        ctrl->_st3 = 0x3EA;
                        goto done;
                    }
                    break;
                case 0x3EA:
                    beMessenger_SelectGroup((::beMessenger *)_messenger, "STAGECTL");
                    beMessenger_AppendString((::beMessenger *)_messenger, "stagIS09");
                    beMessenger_DispatchSelected((::beMessenger *)_messenger, "NEXTSTAGE");
                    ctrl->_st3 = 0x3EB;
                    goto done;
                case 0x3EB:
                    goto done;
                }
                break;
            case 2:
                switch (ctrl->_st3) {
                case 0:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu01", "SQ_LINEON00", 1);
                    ctrl->_st3 = ctrl->_st3 + 1;
                    goto done;
                case 1:
                    if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                        ctrl->_st0 = TitleStateMenu;
                        ctrl->_st3 = 0;
                        ctrl->_st2 = 0;
                        ctrl->_st1 = 0;
                        goto done;
                    }
                    break;
                }
                break;
            }
            break;
        case 3:
        case 4:
            goto done;
        }
        break;
    case TitleStateMenu: /* Game Start / Option menu. */
        switch (ctrl->_st1) {
        case 0:
            switch (ctrl->_st2) {
            case 0:
                beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_OPEN", 1);
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    ctrl->_st1 = ctrl->_st1 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 1:
            switch (ctrl->_st2) {
            case 0:
                ctrl->_gameMenuCnt = 0;
                ctrl->_gameMenuNext = 0;
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (up) {
                    if (ctrl->_gameMenuCnt == 1) {
                        ctrl->_gameMenuCnt = 0;
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_LINEUP00", 1);
                    }
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    goto done;
                }
                if (down) {
                    if (ctrl->_gameMenuCnt == 0) {
                        ctrl->_gameMenuCnt = 1;
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_LINEDW01", 1);
                    }
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    goto done;
                }
                if (pressed & ButtonCross) {
                    if (ctrl->_gameMenuCnt == 0) {
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_LINEON00", 1);
                        ctrl->_gameMenuNext = 1;
                    } else {
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_LINEON01", 1);
                        ctrl->_gameMenuNext = 2;
                    }
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    goto done;
                }
                if (pressed & ButtonCircle) {
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startmenu02", "SQ_CANCEL", 1);
                    ctrl->_st2 = 3;
                    ctrl->_st3 = 0;
                    goto done;
                }
                break;
            case 2:
                switch (ctrl->_st3) {
                case 0:
                    if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case 0:
                            ctrl->_st2 = 1;
                            ctrl->_st3 = 0;
                            goto done;
                        case 1:
                        case 2:
                            beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startlogo", "SQ_CLOSE", 1);
                            ctrl->_st3 = ctrl->_st3 + 1;
                            goto done;
                        case 3:
                            ctrl->_st0 = TitleStateLogo;
                            ctrl->_st3 = 0;
                            ctrl->_st2 = 0;
                            ctrl->_st1 = 0;
                            goto done;
                        }
                    }
                    break;
                case 1:
                    if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                        switch (ctrl->_gameMenuNext) {
                        case 1:
                            ctrl->_st0 = TitleStateFadeOut;
                            ctrl->_st3 = 0;
                            ctrl->_st2 = 0;
                            ctrl->_st1 = 0;
                            goto done;
                        case 2:
                            ctrl->_st0 = TitleStateOptions;
                            ctrl->_st3 = 0;
                            ctrl->_st2 = 0;
                            ctrl->_st1 = 0;
                            goto done;
                        }
                    }
                    break;
                }
                break;
            case 3:
                if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    ctrl->_st0 = TitleStateLogo;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    ctrl->_st1 = 0;
                    goto done;
                }
                break;
            }
            break;
        }
        break;
    case TitleStateOptions: /* Options and saved-setting publication. */
        ensureDataList(infoRam);
        option = (beNDMWTitle2Option *)infoRam->_dataList->search((igStringMetaField *)igNamedObject::k_name, "OPTION");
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
                option->_dispCountryConf = 1U;
                switch (option->_selLang) {
                case 0:
                    beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optionwin02", "SQ_BOPEN", 1);
                    break;
                case 1:
                case 2:
                    beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optionwin02", "SQ_AOPEN", 1);
                    break;
                }
                beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_OPEN", 1);
                beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_OPEN", 1);
                option->_ctrlPos = 0;
                option->_isOK = 0U;
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0001, 0);
                    if (option->_selLang != 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0006, 0);
                        switch (option->_dispCountryConf) {
                        default:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0007, 0);
                            break;
                        case 1:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0008, 0);
                            break;
                        case 2:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0009, 0);
                            break;
                        case 3:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000A, 0);
                            break;
                        case 4:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000C, 0);
                            break;
                        case 5:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000B, 0);
                            break;
                        case 6:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000D, 0);
                            break;
                        }
                    }
                    if (option->_dispComConf == 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0002, 0);
                    } else {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0003, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0004, 0);
                    } else {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0005, 0);
                    }
                    ctrl->_st1 = ctrl->_st1 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 1:
            switch (ctrl->_st2) {
            case 0:
                if (up) {
                    languageUp = option->_selLang;
                    rowUp = option->_ctrlPos;
                    switch (languageUp) {
                    case 0:
                        if (rowUp == OptionRowOk) {
                            rowUp = OptionRowLight;
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_MOVE", 1);
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                        } else if (rowUp != 0) {
                            rowUp = 0;
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_MOVE", 1);
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                        }
                        break;
                    case 1:
                    case 2:
                        rowUp -= 1;
                        if (rowUp < 0) {
                            rowUp = 0;
                        } else {
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_MOVE", 1);
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                        }
                        break;
                    }
                    option->_ctrlPos = rowUp;
                    goto done;
                }
                if (down) {
                    languageDown = option->_selLang;
                    rowDown = option->_ctrlPos;
                    switch (languageDown) {
                    case 0:
                        if ((rowDown + 1) == 2) {
                            rowDown = OptionRowOk;
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_MOVE", 1);
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                            break;
                        }
                    case 1:
                    case 2:
                        rowDown += 1;
                        if (rowDown > OptionRowOk) {
                            rowDown = OptionRowOk;
                        } else {
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_MOVE", 1);
                            ctrl->_st2 = ctrl->_st2 + 1;
                            ctrl->_st3 = 0;
                        }
                        break;
                    }
                    option->_ctrlPos = rowDown;
                    goto done;
                }
                if (right) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINERT00", 1);
                        nextComConf = option->_dispComConf + 1;
                        if (nextComConf > 1) {
                            nextComConf = 0;
                        }
                        option->_dispComConf = nextComConf;
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowLight:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINERT01", 1);
                        nextLightConf = option->_dispLightConf + 1;
                        if (nextLightConf > 1) {
                            nextLightConf = 0;
                        }
                        option->_dispLightConf = nextLightConf;
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowCountry:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINERT02", 1);
                        switch (option->_selLang) {
                        case 1:
                            nextCountryLang1 = option->_dispCountryConf + 1;
                            if (nextCountryLang1 > 6) {
                                nextCountryLang1 = 2;
                            }
                            option->_dispCountryConf = (int)((unsigned int)nextCountryLang1);
                            break;
                        case 2:
                            nextCountryLang2 = option->_dispCountryConf + 1;
                            if (nextCountryLang2 > 6) {
                                nextCountryLang2 = 0;
                            }
                            option->_dispCountryConf = (int)((unsigned int)nextCountryLang2);
                            break;
                        }
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowOk:
                        goto done;
                    }
                } else if (left) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINELF00", 1);
                        prevComConf = option->_dispComConf - 1;
                        if (prevComConf < 0) {
                            prevComConf = 1;
                        }
                        option->_dispComConf = prevComConf;
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowLight:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINELF01", 1);
                        prevLightConf = option->_dispLightConf - 1;
                        if (prevLightConf < 0) {
                            prevLightConf = 1;
                        }
                        option->_dispLightConf = prevLightConf;
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowCountry:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINELF02", 1);
                        switch (option->_selLang) {
                        case 1:
                            prevCountryLang1 = option->_dispCountryConf - 1;
                            if (prevCountryLang1 < 2) {
                                prevCountryLang1 = 6;
                            }
                            option->_dispCountryConf = (int)((unsigned int)prevCountryLang1);
                            break;
                        case 2:
                            prevCountryLang2 = option->_dispCountryConf - 1;
                            if (prevCountryLang2 < 0) {
                                prevCountryLang2 = 6;
                            }
                            option->_dispCountryConf = (int)((unsigned int)prevCountryLang2);
                            break;
                        }
                        ctrl->_st2 = ctrl->_st2 + 1;
                        ctrl->_st3 = 0;
                        goto done;
                    case OptionRowOk:
                        goto done;
                    }
                } else {
                    if (pressed & ButtonCross) {
                        switch (option->_ctrlPos) {
                        case OptionRowOk:
                            option->_isOK = 1U;
                            ctrl->_st1 = ctrl->_st1 + 1;
                            ctrl->_st3 = 0;
                            ctrl->_st2 = 0;
                            goto done;
                        }
                        goto done;
                    }
                    if (pressed & ButtonCircle) {
                        option->_isOK = 1U;
                        ctrl->_st1 = ctrl->_st1 + 1;
                        ctrl->_st3 = 0;
                        ctrl->_st2 = 0;
                        goto done;
                    }
                }
                break;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINESL00", 0);
                        break;
                    case OptionRowLight:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINESL01", 0);
                        break;
                    case OptionRowCountry:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINESL02", 0);
                        break;
                    case OptionRowOk:
                        beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINESL03", 0);
                        break;
                    }
                    switch (option->_ctrlPos) {
                    case OptionRowCamera:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsRunning((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12") == 1) {
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL00", 0);
                        } else {
                            beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL00", 0);
                        }
                        break;
                    case OptionRowLight:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsRunning((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12") == 1) {
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL01", 0);
                        } else {
                            beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL01", 0);
                        }
                        break;
                    case OptionRowCountry:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsRunning((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12") == 1) {
                            beNDMWLoadIntf2ComMdlCtrl__Play((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL02", 0);
                        } else {
                            beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_LINESL02", 0);
                        }
                        break;
                    case OptionRowOk:
                        if (beNDMWLoadIntf2ComMdlCtrl__IsRunning((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12") == 1) {
                            beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_CLOSE", 0);
                        }
                        break;
                    }
                    if (option->_selLang != 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0006, 0);
                        switch (option->_dispCountryConf) {
                        default:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0007, 0);
                            break;
                        case 1:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0008, 0);
                            break;
                        case 2:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0009, 0);
                            break;
                        case 3:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000A, 0);
                            break;
                        case 4:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000C, 0);
                            break;
                        case 5:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000B, 0);
                            break;
                        case 6:
                            beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF000D, 0);
                            break;
                        }
                    }
                    if (option->_dispComConf == 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0002, 0);
                    } else {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0003, 0);
                    }
                    if (option->_dispLightConf == 0) {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0004, 0);
                    } else {
                        beNDMWLoadIntf2TextOrder_PublishIdLines((::beNDMWLoadIntf2TextOrder *)text, 0xF0005, 0);
                    }
                    ctrl->_st2 = 0;
                    ctrl->_st3 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 2:
            switch (ctrl->_st2) {
            case 0:
                switch (option->_ctrlPos) {
                case OptionRowCamera:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINEON00", 1);
                    break;
                case OptionRowLight:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINEON01", 1);
                    break;
                case OptionRowCountry:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINEON02", 1);
                    break;
                case OptionRowOk:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor11", "SQ_LINEON03", 1);
                    break;
                }
                switch (option->_ctrlPos) {
                case OptionRowCamera:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                case OptionRowLight:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                case OptionRowCountry:
                    beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optioncursor12", "SQ_CLOSE", 1);
                    break;
                }
                TextOrder_PublishLineListOnly((::beNDMWLoadIntf2TextOrder *)text, 0xF0001);
                if (option->_selLang != 0) {
                    TextOrder_PublishLineListOnly((::beNDMWLoadIntf2TextOrder *)text, 0xF0006);
                    TextOrder_PublishLineListOnly((::beNDMWLoadIntf2TextOrder *)text, 0xF000D);
                }
                TextOrder_PublishLineListOnly((::beNDMWLoadIntf2TextOrder *)text, 0xF0002);
                TextOrder_PublishLineListOnly((::beNDMWLoadIntf2TextOrder *)text, 0xF0005);
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    ctrl->_st2 = ctrl->_st2 + 1;
                    ctrl->_st3 = 0;
                    goto done;
                }
                break;
            case 2:
                beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_optionwin02", "SQ_CLOSE", 1);
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 3:
                if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    if (option->_isOK == 1) {
                        option->_comConf = (int)((int)option->_dispComConf);
                        option->_lightConf = (int)((int)option->_dispLightConf);
                    }
                    if (option->_oldCountry != 1) {
                        ctrl->_st1 = 0x32;
                        ctrl->_st3 = 0;
                        ctrl->_st2 = 0;
                        goto done;
                    }
                    ctrl->_st1 = ctrl->_st1 + 1;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 3:
            switch (ctrl->_st2) {
            case 0:
                beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startlogo", "SQ_OPEN", 1);
                ctrl->_st2 = ctrl->_st2 + 1;
                ctrl->_st3 = 0;
                goto done;
            case 1:
                if (beNDMWLoadIntf2ComMdlCtrl__IsOpenQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                    ctrl->_st0 = TitleStateMenu;
                    ctrl->_st3 = 0;
                    ctrl->_st2 = 0;
                    ctrl->_st1 = 0;
                    goto done;
                }
                break;
            }
            break;
        case 50:
            switch (ctrl->_st2) {
            case 0:
                ctrl->_st2 = 1;
                ctrl->_st3 = 0;
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0,
                                      "GENERATE");
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "i_fadewn01", 0,
                                      "SQ_BLOUT30");
                goto done;
            case 1:
                beMessenger_SendNamed((::beMessenger *)_messenger, "MODELCTRL", "j_startmenu01", 0,
                                      "ISRUN");
                if (beMessenger_GetBool((::beMessenger *)_messenger, 0) == 0) {
                    ctrl->_st2 = 2;
                    ctrl->_st3 = 0;
                    goto done;
                }
                break;
            case 2:
                beMessenger_SendGroup((::beMessenger *)_messenger, "GAMERAM", "GETCOMMON");
                commonSettings = (int)beMessenger_GetObject((::beMessenger *)_messenger, 0);
                savedCameraMode = option->_comConf;
                savedLightMode = option->_lightConf;
                /* Write the saved settings back into the GAMERAM common-settings records
                 * (value word at record +12). */
                *(int *)((char *)(igProperty_GetRecord((::igObject *)commonSettings, "CAMERAMODE")) + 12) =
                    savedCameraMode;
                *(int *)((char *)(igProperty_GetRecord((::igObject *)commonSettings, "LIGHTMODE")) + 12) =
                    savedLightMode;
                g_commonSettingsValid = 1;
                beMessenger_SendNamed((::beMessenger *)_messenger, "SOUND", 0, -1, "BGMSTOP");
                beMessenger_SendNamed((::beMessenger *)_messenger, "SOUND", 0, -1, "ENVSTOP");
                beMessenger_SendNamed((::beMessenger *)_messenger, "SOUND", 0, -1, "SESTOP");
                beMessenger_SelectGroup((::beMessenger *)_messenger, "STAGECTL");
                beMessenger_AppendString((::beMessenger *)_messenger, "stagIS08");
                beMessenger_DispatchSelected((::beMessenger *)_messenger, "NEXTSTAGE");
                ctrl->_st2 = 3;
                ctrl->_st3 = 0;
                goto done;
            case 3:
                goto done;
            }
            break;
        }
        break;
    case TitleStateFadeOut: /* Fade out for Game Start. */
        switch (ctrl->_st1) {
        case 0:
            beNDMWLoadIntf2ComMdlCtrl__Start((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "i_fadewn01", "SQ_WTOUT60", 1);
            beNDMWLoadIntf2ComMdlCtrl__Close((::beNDMWLoadIntf2ComMdlCtrl *)models, 0, "j_startback", "SQ_CLOSE", 1);
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            goto done;
        case 1:
            if (beNDMWLoadIntf2ComMdlCtrl__IsCloseQueueEmpty((::beNDMWLoadIntf2ComMdlCtrl *)models) == 1) {
                ctrl->_st0 = TitleStateLoadHandoff;
                ctrl->_st3 = 0;
                ctrl->_st2 = 0;
                ctrl->_st1 = 0;
                goto done;
            }
            break;
        }
        break;
    case TitleStateLoadHandoff: /* LOADCTRL2 GENERATE_TITLE handoff. */
        switch (ctrl->_st1) {
        case 0:
            ensureDataList(infoRam);
            option = (beNDMWTitle2Option *)infoRam->_dataList->search((igStringMetaField *)igNamedObject::k_name, "OPTION");
            cameraMode = option->_comConf;
            lightMode = option->_lightConf;
            beMessenger_SelectReceivers((::beMessenger *)_messenger, "LOADCTRL2", 0, 0);
            beMessenger_AppendInt((::beMessenger *)_messenger, cameraMode);
            beMessenger_AppendInt((::beMessenger *)_messenger, lightMode);
            beMessenger_DispatchSelected((::beMessenger *)_messenger, "GENERATE_TITLE");
            ctrl->_st1 = ctrl->_st1 + 1;
            ctrl->_st3 = 0;
            ctrl->_st2 = 0;
            break;
        case 1:
            goto done;
        }
        break;
    /* Jump-table entries 3, 5, 6 and 9 are inert. */
    case 3:
    case 5:
    case 6:
    case 9:
    default:
        goto done;
    }
done:
    return;
}

igMetaObject *beNDMWTitle2::getInfoMeta()
{
    return beNDMWTitle2Info::getClassMeta();
}

/* Slot 29: register the controller as the TITLE2 message receiver. */
void beNDMWTitle2::onAddRam(beBaseInfoRam *info)
{
    beMessenger_RegisterReceiverFromInfo((::beMessenger *)_messenger, (::beBaseInfoRam *)info, "TITLE2");
}

int beNDMWTitle2::onMessage(beBaseInfoRam *ram, beMessengerWork *message) {
    int command;

    if (ram->_dataList == 0) {
        return 1;
    }
    command = beMessenger_ResolveEnumValue((::beMessenger *)_messenger, beNDMWTitle2CtrlData_GetMessageEnum(), (const char *)message->_message);
    switch (command) {
    case 0:
        ram->_st0 = 1;
        ram->_st3 = 0;
        ram->_st2 = 0;
        ram->_st1 = 0;
        break;
    case 1:
        g_commonSettingsValid = 1;
        break;
    }
    return 1;
}
}
}

#pragma pop
