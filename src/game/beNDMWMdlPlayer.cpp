#include "dw4/support/reflected.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2InfoWork.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/support/softfloat.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* beNDMWMdlPlayer: the model controller of the player's Digimon. It overrides the beModelCtrl
 * slots that resolve its managers, register it as a PLAYER receiver, drive the pad (turn attacks,
 * guard, the panel and lobby buttons), wait for a combo step to finish, create the player's info
 * work on GENERATE and close the status panel when control, freeze, erase or remove arrive. */

/* Turn attacks: the stick direction (1..15) picks one of eight timers, -1 for none. */
extern "C" {
int g_stickTurnAttackSlot[16] = {-1, 0, 2, 1, 4, -1, 3, -1, 6, 7, -1, -1, 5, -1, -1, -1};
int g_turnAttackTimerStart = 30;
/* "SQ_DLTM01".."SQ_DLTM13": the status panel's attack-delay sequence, by ATTACKDELAY level. */
const char *g_attackDelaySeqNames[13] = { "SQ_DLTM01", "SQ_DLTM02", "SQ_DLTM03", "SQ_DLTM04", "SQ_DLTM05", "SQ_DLTM06", "SQ_DLTM07", "SQ_DLTM08", "SQ_DLTM09", "SQ_DLTM10", "SQ_DLTM11", "SQ_DLTM12", "SQ_DLTM13" };
}
extern "C" {
/* The default names of players 1 to 4. */
const char *g_defaultPlayerNames[4] = { "\202\242\202\277\202\353\202\244", "\202\266\202\353\202\244", "\202\263\202\324\202\353\202\244", "\202\265\202\353\202\244" };
/* Dungeon stages on which the player is told SETMETAL. */
const char *g_metalStageNames[5] = { "dng204b1", "dng204b2", "dng205b1", "dng205b2", "dng205b3" };
const char *g_mainLobbyStageNames[4] = { "stagML02", "stagML11", "stagML12", "stagML13" };
/* "SQ_ENTR1P".."SQ_ENTR4P". */
const char *g_playerEntrySeqNames[4] = { "SQ_ENTR1P", "SQ_ENTR2P", "SQ_ENTR3P", "SQ_ENTR4P" };
unsigned char g_baseIsUseInitial = 1;
}

namespace Gap {
namespace Bec {

/* Asks this player's panel to open `request` for the work; a reply marks the panel open. */
static inline void openPanel(beNDMWMdlPlayer *player, beBaseInfoRam *ram, beNDMWMdlPlayerInfoWork *work, const char *request)
{
    player->_messenger->selectReceivers("NDMWPANEL", 0, ram->_ramNo);
    player->_messenger->appendObject(work);
    player->_messenger->dispatchSelected(request);
    if (player->_messenger->getBoolCount() != 0) work->_isPanel = true;
}

void beNDMWMdlPlayer::begin()
{
    beBaseInfoManager::begin();
    _gameRam = (beNDMWGameRam *)_insight->getManagerByType(g_beNDMWGameRam_metaObject);
    _padManager = (bePadManager *)_insight->getManagerByType(bePadManager::getClassMeta());
    _viewerSIManager = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
}

bool beNDMWMdlPlayer::isKind(const char *kind)
{
    return strcmp(kind, "KIND_PLAYER") == 0;
}

void beNDMWMdlPlayer::registerReceiver(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "PLAYER");
}

/* Reads the pad: the stick turns the player away from the camera, and stirring it through all eight directions readies
 * the turn attack; the buttons guard, jump, attack, open the panels and, in the main lobby, talk. */
void beNDMWMdlPlayer::updateControl(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work;
    bePadData *pad;
    float stickX, stickY;
    int stickDir;
    int pressed, held;
    unsigned char handled;
    bool turnTimersFull;
    igVec3f cameraForward;

    work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    pad = _padManager->getPadForPlayer(ram->_ramNo);
    stickDir = pad->_lStk;
    stickX = pad->_LStick[0];
    stickY = pad->_LStick[1];
    turnTimersFull = false;
    if (stickDir != 0) {
        int slot;
        igIntList *timers;
        int running;
        int i;
        timers = work->_turnAtkTimer;
        slot = g_stickTurnAttackSlot[stickDir];
        if (slot != -1) {
            timers->set(slot, g_turnAttackTimerStart);
        }
        running = 0;
        for (i = 0; i < 8; i++) {
            int left = timers->get(i);
            if (left > 0) {
                timers->set(i, left - 1);
                running++;
            }
        }
        if (running >= 8) turnTimersFull = true;
        igMatrix44f cameraMatrix;
        igMatrix44f_Invert(cameraMatrix.m, _viewerSIManager->_parameters->_viewMatrix.m);
        igVec3f_TransformVector(cameraForward.vec, g_vec3ZAxis.vec, cameraMatrix.m);
        {
            float cameraYaw = atan2f(cameraForward[0], cameraForward[2]);
            work->_targetDirection[1] = cameraYaw + atan2f(stickX, -stickY);
        }
        work->_keyInput = 1;
    } else {
        work->_keyInput = 0;
    }
    pressed = pad->_trigger;
    held = pad->_button;
    if (!work->_isMainLobby) {
        if (strcmp(work->_seqCodeName, "SQ_JUMP") != 0 && (pressed & 0x8000)) {
            work->setKeyEventName("SQ_GUARD");
        }
        if (held & 0x8000) {
            float t = work->_bodyAtkTimer;
            if (!(t <= 0.0f)) {
                float n = t - _system->_frameTimeF;
                if (!(n < 0.0f)) work->_bodyAtkTimer = n;
                else work->_bodyAtkTimer = 0.0f;
            }
            switch (work->_bodyAtkSt0) {
            case 0:
                if (work->_keyInput == 0) work->_bodyAtkSt0 = 1;
                break;
            case 1:
                if (work->_keyInput == 1) {
                    work->_bodyAtkTimer = 15.0f;
                    work->_bodyAtkPad = stickDir;
                    work->_bodyAtkSt0 = 2;
                }
                break;
            case 2:
                if (work->_bodyAtkTimer == 0.0f) work->_bodyAtkSt0 = 0;
                else if (work->_keyInput == 0) work->_bodyAtkSt0 = 3;
                break;
            case 3:
                if (work->_bodyAtkTimer == 0.0f) {
                    work->_bodyAtkSt0 = 0;
                } else if (work->_keyInput != 0) {
                    if (stickDir == work->_bodyAtkPad && strcmp(work->_seqCodeName, "SQ_JUMP") != 0 && strcmp(work->_seqCodeName, "SQ_FALL") != 0) {
                        work->setKeyEventName("SQ_ATCK3");
                        work->_ctrlSt0 = 0;
                        work->_ctrlSt1 = 0;
                    }
                    work->_bodyAtkSt0 = 0;
                }
                break;
            }
        } else {
            work->_bodyAtkSt0 = 0;
        }
    }
    if (strcmp(work->_seqCodeName, "SQ_JUMP") != 0 && strcmp(work->_seqCodeName, "SQ_FALL") != 0) {
        unsigned char panelOpen = work->_isPanel;
        if (panelOpen != 0) {
            handled = 0;
            _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "ISCHECK");
            beMessenger *messenger = _messenger;
            if (messenger->getBoolCount() == 0 || _messenger->getBool(0) == 0) {
                work->_isPanel = false;
            } else if (_messenger->getBool(2)) {
                if (_messenger->getBool(1)) {
                    work->setKeyEventName("SQ_ITEM");
                } else {
                    setSeqLabel(ram, work, "SQ_WAZA", _messenger->getString(0));
                    work->setKeyEventName("SQ_WAZA");
                }
                handled = 1;
            }
            if (!(handled & 0xFF)) {
                if (pressed & 0x2000) {
                    work->setKeyEventName("SQ_JUMP");
                    return;
                }
                if (pressed & 0x1000) {
                    openPanel(this, ram, work, "GENEEMGHEAL");
                } else if (work->_keyInput == 0 && !(held & ~8) && (pressed & 8)) {
                    _messenger->selectGroup("SOUND");
                    _messenger->appendString("CURSOR_NG");
                    _messenger->dispatchSelected("PLAY");
                }
            }
        } else {
            if (pressed & 0x2000) {
                work->setKeyEventName("SQ_JUMP");
                return;
            }
            if (pressed & 0x1000) {
                openPanel(this, ram, work, "GENEEMGHEAL");
            } else if ((pressed & 0x400) && !(panelOpen & 0xFF)) {
                openPanel(this, ram, work, "GENERATEITEM");
            } else if ((pressed & 0x800) && !(panelOpen & 0xFF)) {
                openPanel(this, ram, work, "GENERATEWAZA");
            } else if ((pressed & 0x200) && !(panelOpen & 0xFF)) {
                openPanel(this, ram, work, "GENERATESTAT");
            } else if (pressed & 0x4000) {
                if (work->_isMainLobby) {
                    igSmartPointer<beModelCtrlHITBOX> hitBox(beModelCtrlHITBOX::_instantiateFromPool(userPool(this)));
                    hitBox->setName("Set");
                    hitBox->_kind = 60000;
                    hitBox->_start = 1.0f;
                    hitBox->_length = 1.0f;
                    hitBox->_offset.set(0.0f, 4.0f, 7.0f);
                    hitBox->_boxSize.set(3.0f, 3.0f, 3.0f);
                    work->_subCommand->addHitBox(hitBox);
                } else {
                    _messenger->selectGroup("DROPITEM");
                    _messenger->appendInt(ram->_ramNo);
                    _messenger->setRunCheck(1);
                    _messenger->dispatchSelected("ACTION1");
                    if (_messenger->getBoolCount() == 0 && ram->isTimerExpired("ATDELAY")) {
                        int delay;
                        int delayStep;
                        if (turnTimersFull) {
                            work->setKeyEventName("SQ_ATCK2");
                            igIntList *timers = work->_turnAtkTimer;
                            if (timers->_count != 0) memset(timers->_data, 0, timers->_count * 4);
                        } else {
                            work->setKeyEventName("SQ_ATCK1");
                        }
                        delay = igProperty_GetRecord(((::igObject **)((::igObjectList *)_gameRam->_playerDataListList)->_data)[ram->_ramNo], "ATTACKDELAY")->_data;
                        ram->startTimer("ATDELAY", __divdi3((long long)delay * 1000000000, 60));
                        delayStep = (delay - 22) / 4;
                        _messenger->sendNamed("MODELCTRL", "i_stpnl05", ram->_ramNo, g_attackDelaySeqNames[delayStep]);
                    }
                }
            } else if (work->_keyInput == 0 && !(held & ~8) && (pressed & 8)) {
                _messenger->sendNamed("NDMWPANEL", 0, -1, "ISRUN");
                if (_messenger->getBoolCount() != 0 && _messenger->getBool(0) == 1) {
                    _messenger->selectGroup("SOUND");
                    _messenger->appendString("CURSOR_NG");
                    _messenger->dispatchSelected("PLAY");
                    return;
                }
                _messenger->selectReceivers("SUBWND", 0, 0);
                _messenger->appendInt(ram->_ramNo);
                _messenger->appendString("STATUS");
                _messenger->dispatchSelected("GENERATE");
            }
        }
    }
}

/* The waits of the attack sequences: Atck01 goes on when the action ends with the button held all along, Atck02 when it
 * ends, Atck03 when the button is let go. */
void beNDMWMdlPlayer::onWaitCheck(beBaseInfoRam *ram)
{
    beBaseInfo *info;
    beNDMWMdlPlayerInfoWork *work;
    int held;
    int ramNo;
    info = ram->_parentInfo;
    work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    held = 0;
    if (work->_isOnCtrl) {
        held = _padManager->getPadForPlayer(ram->_ramNo)->_button;
    }
    if (strcmp(work->_wCheckName, "Atck01") == 0) {
        switch (work->_wCheckSt) {
        case 0:
            work->_wCheckMode = 0;
            work->_wCheckSt = 1;
        case 1:
            if (!(held & 0x4000)) {
                work->_wCheckMode = 1;
            }
            ramNo = ram->_ramNo;
            _messenger->sendNamed("ACTION", info->getName(), ramNo, "ISCOMEND");
            if (_messenger->getBool(0)) {
                work->setWCheckName(0);
                work->_wCheckSt = 0;
                if (work->_wCheckMode == 0) {
                    runCommands((beModelCtrlInfo *)info, ram, work);
                    return;
                }
                onMessageText(ram, "SQ_WAIT");
                return;
            }
            break;
        }
    } else if (strcmp(work->_wCheckName, "Atck02") == 0) {
        if (!(held & 0x4000)) {
            onMessageText(ram, "SQ_WAIT");
        }
        ramNo = ram->_ramNo;
        _messenger->sendNamed("ACTION", info->getName(), ramNo, "ISCOMEND");
        if (_messenger->getBool(0)) {
            work->setWCheckName(0);
            runCommands((beModelCtrlInfo *)info, ram, work);
        }
    } else if (strcmp(work->_wCheckName, "Atck03") == 0 && !(held & 0x4000)) {
        work->setWCheckName(0);
        runCommands((beModelCtrlInfo *)info, ram, work);
    }
}

/* Makes the player's work and puts it at its start point, ties it to the player's record (made anew for a player not
 * in use yet), and tells the arms, the meters and the numbers. */
void beNDMWMdlPlayer::onGenerate(beBaseInfoRam *ram)
{
    float startMatrix[16];
    beBaseInfo *info;
    beModelCtrlInfoRamData *data;
    beNDMWMdlPlayerInfoWork *work;
    info = ram->_parentInfo;
    data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beNDMWMdlPlayerInfoWork> newWork(beNDMWMdlPlayerInfoWork::_instantiateFromPool(userPool(this)));
        data->_work = newWork.p;
        work = newWork;
        work->_isPlayer = true;
        work->_directionLimiter[0] = 0.0f;
        work->_directionLimiter[1] = 7.0f;
        work->_directionLimiter[2] = 0.0f;
        igSmartPointer<igIntList> timers(igIntList::_instantiateFromPool(userPool(this)));
        timers->setCapacity(8);
        timers->setCount(8);
        igIntList *list = timers;
        if (list->_count != 0) memset(list->_data, 0, list->_count * 4);
        work->_turnAtkTimer = timers.p;
    }
    if (_messenger->getVec3Count() == 0 && _messenger->getMatrixCount() == 0) {
        igMatrix44f_MakeIdentity(startMatrix);
        _messenger->pushArgContext();
        _messenger->selectGroup("PLAYERPOINT");
        _messenger->appendInt(0);
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igMatrix44f pointMatrix = _messenger->getMatrix(0);
            igMatrix44f_CopyMatrix(startMatrix, pointMatrix.m);
        }
        _messenger->popArgContext();
        _messenger->appendMatrix(*(igMatrix44f *)startMatrix);
    }
    generate(ram);
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    ::igObject *player = (::igObject *)_messenger->getObject(0);
    work->_hp = (beDataObjInt *)igProperty_GetRecord(player, "HP");
    work->_mHp = (beDataObjInt *)igProperty_GetRecord(player, "MHP");
    if (work->_hp->_data == 0) {
        int full = igProperty_GetRecord(player, "MHP")->_data;
        igProperty_GetRecord(player, "HP")->_data = full;
        full = igProperty_GetRecord(player, "MMP")->_data;
        igProperty_GetRecord(player, "MP")->_data = full;
    }
    for (int i = 0; i < 7; i++) {
        ((igIntList *)igProperty_GetRecordIntList(player, "UPDATA")->_data)->set(i, 0);
    }
    for (int i = 0; i < 6; i++) {
        ((igIntList *)igProperty_GetRecordIntList(player, "DOWNDATA")->_data)->set(i, 0);
    }
    if (igProperty_GetRecordByte(player, "ISUSE")->_data == 0) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->appendString(info->getName());
        _messenger->appendString(g_defaultPlayerNames[ram->_ramNo]);
        _messenger->dispatchSelected("GAMESTART");
        ((igUnsignedCharList *)igProperty_GetRecordArray(player, "BASE_ISUSE")->_data)->setAll(g_baseIsUseInitial);
    }
    if (((igStringRefList *)igProperty_GetRecordStringList(player, "POWERSOCKETNAME")->_data)->_count != 0) {
        igStringRef socket = ((igStringRefList *)igProperty_GetRecordStringList(player, "POWERSOCKETNAME")->_data)->get(0);
        _messenger->sendDelayedNamed("PLAYERARMS", socket, ram->_ramNo, "GENERATE", 1);
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("RECALCPLAYER");
    _messenger->selectReceivers("NUMBERCTRL", "lvnm", ram->_ramNo);
    _messenger->appendInt(igProperty_GetRecord(player, "LEVEL")->_data);
    _messenger->dispatchSelected("SETVALUE");
    _messenger->selectReceivers("METERCTRL", "hpmt", ram->_ramNo);
    {
        int maxHp = igProperty_GetRecord(player, "MHP")->_data;
        _messenger->appendFloat((100.0f * (float)igProperty_GetRecord(player, "HP")->_data) / (float)maxHp);
    }
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "hpnm", ram->_ramNo);
    _messenger->appendInt(igProperty_GetRecord(player, "HP")->_data);
    _messenger->dispatchSelected("SETVALUE");
    _messenger->selectReceivers("METERCTRL", "mpmt", ram->_ramNo);
    {
        int mp = igProperty_GetRecord(player, "MP")->_data;
        ::beDataObjInt *maxMp = igProperty_GetRecord(player, "MMP");
        _messenger->appendFloat((float)(mp * 100 / maxMp->_data));
    }
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "mpnm", ram->_ramNo);
    _messenger->appendInt(igProperty_GetRecord(player, "MP")->_data);
    _messenger->dispatchSelected("SETVALUE");
    const char *const stageName = _system->_stageName;
    for (int j = 0; j < 5; j++) {
        if (strcmp(g_metalStageNames[j], stageName) == 0) {
            _messenger->sendNamed("PLAYER", 0, ram->_ramNo, "SETMETAL");
            break;
        }
    }
    for (int k = 0; k < 4; k++) {
        if (strcmp(g_mainLobbyStageNames[k], stageName) == 0) {
            work->_isMainLobby = true;
            break;
        }
    }
}

void beNDMWMdlPlayer::onControlOff(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_isPanel) {
        work->_isPanel = false;
        _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
    }
}

void beNDMWMdlPlayer::onFreeze(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_isPanel) {
        work->_isPanel = false;
        _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
    }
}

/* Shows the player's number over a model that waits, and closes the panel for the sequences that do so
 * (PanelCloseSeqList). */
void beNDMWMdlPlayer::onSequenceChange(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work;
    beBaseInfo *info = ram->_parentInfo;
    char seqName[24];
    int enumValue;
    work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (strcmp(work->_seqCodeName, "SQ_WAIT") == 0) {
        int ramNo = ram->_ramNo;
        _messenger->selectReceivers("MODELCTRL", info->getName(), ramNo);
        _messenger->appendString("i_pcnumic");
        sprintf(seqName, "SQ_OPENP%d", ram->_ramNo);
        _messenger->appendString(seqName);
        _messenger->appendFloat(480.0f);
        _messenger->appendVec3(igVec3f(0.0f, 10.0f, 0.0f));
        _messenger->appendBool(1);
        _messenger->appendBool(1);
        _messenger->dispatchSelected("SETEFFECT");
    }
    if (work->_isPanel) {
        if (((igMetaEnum *)PanelCloseSeqList_GetMetaEnum())->getEnumValue(work->_seqCodeName, enumValue) == g_resultSuccess) {
            work->_isPanel = false;
            _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
        }
    }
    checkStatusSequence(ram);
}

/* Leaves the player's backup chip where the model stood. */
void beNDMWMdlPlayer::onErase(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)data->_work.p;
    _messenger->selectReceivers("MODELCTRL", "g_000bcaps", ram->_ramNo);
    _messenger->appendMatrix(data->_node->_m);
    _messenger->appendString(g_playerEntrySeqNames[ram->_ramNo]);
    _messenger->dispatchSelected("GENERATE");
    _messenger->sendNamed("MODELCTRL", "g_000bcaps", ram->_ramNo, "ISRUN");
    if (_messenger->getBoolCount() != 0 && _messenger->getBool(0) == 1) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("BKCHIPBITEXP");
    }
    if (work->_isPanel) {
        work->_isPanel = false;
        _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
    }
}

void beNDMWMdlPlayer::onRemove(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_isPanel) {
        work->_isPanel = false;
        _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
    }
}
}
}
