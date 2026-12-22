#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beModelCtrlHITBOX.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beTime.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer.h"
#include "dw4/game/ndmw/beNDMWMdlPlayerInfoWork.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/playerLists.h"
#include "dw4/game/padBits.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* beNDMWMdlPlayer: the model controller of the player's Digimon. It overrides the beModelCtrl
 * slots that resolve its managers, register it as a PLAYER receiver, drive the pad (turn attacks,
 * guard, the panel and lobby buttons), wait for a combo step to finish, create the player's info
 * work on GENERATE and close the status panel when control, freeze, erase or remove arrive. */

/* Turn attacks: the timer of each stick direction, eight clockwise from up, by the direction bits (1 up, 2 right, 4 down,
 * 8 left); -1 for bits that are no direction. */
enum { TURN_DIRECTIONS = 8 };
/* _bodyAtkSt0: with guard held, the stick pushed twice the same way within fifteen frames starts the body attack. */
enum BodyAttackStep { BODY_WAIT_NEUTRAL, BODY_FIRST_PUSH, BODY_RELEASE, BODY_SECOND_PUSH };
#define BODY_PUSH_FRAMES 15.0f
/* The kind of the hit box that talks to people. It lies outside the kinds of all attacks of the players. */
enum { HIT_KIND_TALK = 60000 };
/* The shortest ATTACKDELAY, in frames, and what each of the panel's thirteen steps adds. */
enum { DELAY_SHORTEST = 22, DELAY_STEP = 4 };
/* How far the player turns in a frame at most, in degrees. */
#define TURN_LIMIT 7.0f
/* The reply of NDMWPANEL to ISCHECK, by the number of its truth values. */
enum PanelReply { PANEL_IS_OPEN = 0, PANEL_IS_ITEM = 1, PANEL_HAS_CHOSEN = 2 };
/* The frame of SQ_WAIT at which the player's number appears over the Digimon: eight seconds after the sequence began. */
#define NUMBER_ICON_FRAME 480.0f
extern "C" {
int g_stickTurnAttackSlot[16] = {-1, 0, 2, 1, 4, -1, 3, -1, 6, 7, -1, -1, 5, -1, -1, -1};
int g_turnAttackTimerStart = 30;
/* "SQ_DLTM01".."SQ_DLTM13": the status panel's attack-delay sequence, by ATTACKDELAY level. */
const char *g_attackDelaySeqNames[13] = { "SQ_DLTM01", "SQ_DLTM02", "SQ_DLTM03", "SQ_DLTM04", "SQ_DLTM05", "SQ_DLTM06", "SQ_DLTM07", "SQ_DLTM08", "SQ_DLTM09", "SQ_DLTM10", "SQ_DLTM11", "SQ_DLTM12", "SQ_DLTM13" };
}
extern "C" {
/* The default names of players 1 to 4, in Shift-JIS: Ichirou, Jirou, Saburou and Shirou in hiragana. */
const char *g_defaultPlayerNames[4] = { "\202\242\202\277\202\353\202\244", "\202\266\202\353\202\244", "\202\263\202\324\202\353\202\244", "\202\265\202\353\202\244" };
/* Dungeon stages on which the player is told SETMETAL. */
enum { METAL_STAGES = 5, MAIN_LOBBY_STAGES = 4 };
const char *g_metalStageNames[METAL_STAGES] = { "dng204b1", "dng204b2", "dng205b1", "dng205b2", "dng205b3" };
const char *g_mainLobbyStageNames[MAIN_LOBBY_STAGES] = { "stagML02", "stagML11", "stagML12", "stagML13" };
/* "SQ_ENTR1P".."SQ_ENTR4P". */
const char *g_playerEntrySeqNames[4] = { "SQ_ENTR1P", "SQ_ENTR2P", "SQ_ENTR3P", "SQ_ENTR4P" };
bool g_baseIsUseInitial = 1;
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
    _gameRam = (beNDMWGameRam *)_insight->getManagerByType(beNDMWGameRam::getClassMeta());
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
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    /* The stick: the direction to walk in, seen from the camera, and the eight timers of the turn attack. */
    bePadData *pad = _padManager->getPadForPlayer(ram->_ramNo);
    int stickDir = pad->_lStk;
    float stickX = pad->_LStick[0];
    float stickY = pad->_LStick[1];
    bool turnTimersFull = false;
    if (stickDir != 0) {
        igVec3f cameraForward;
        igIntList *timers = work->_turnAtkTimer;
        int slot = g_stickTurnAttackSlot[stickDir];
        if (slot != -1) {
            timers->set(slot, g_turnAttackTimerStart);
        }
        int running = 0;
        for (int i = 0; i < TURN_DIRECTIONS; i++) {
            int left = timers->get(i);
            if (left > 0) {
                timers->set(i, left - 1);
                running++;
            }
        }
        if (running >= TURN_DIRECTIONS) turnTimersFull = true;
        igMatrix44f cameraMatrix;
        cameraMatrix.invert(_viewerSIManager->_parameters->_viewMatrix);
        cameraForward.transformVector(g_vec3ZAxis, cameraMatrix);
        {
            float cameraYaw = atan2f(cameraForward[0], cameraForward[2]);
            work->_targetDirection[1] = cameraYaw + atan2f(stickX, -stickY);
        }
        work->_keyInput = 1;
    } else {
        work->_keyInput = 0;
    }
    int pressed = pad->_trigger;
    int held = pad->_button;
    /* Outside the lobby: the guard, and from it the body attack. */
    if (!work->_isMainLobby) {
        if (!isInSequence(work, "SQ_JUMP") && (pressed & PAD_SQUARE)) {
            work->setKeyEventName("SQ_GUARD");
        }
        if (held & PAD_SQUARE) {
            float timer = work->_bodyAtkTimer;
            if (!(timer <= 0.0f)) {
                float remaining = timer - _system->_frameTimeF;
                if (!(remaining < 0.0f)) work->_bodyAtkTimer = remaining;
                else work->_bodyAtkTimer = 0.0f;
            }
            switch (work->_bodyAtkSt0) {
            case BODY_WAIT_NEUTRAL:
                if (!work->_keyInput) work->_bodyAtkSt0 = BODY_FIRST_PUSH;
                break;
            case BODY_FIRST_PUSH:
                if (work->_keyInput == 1) {
                    work->_bodyAtkTimer = BODY_PUSH_FRAMES;
                    work->_bodyAtkPad = stickDir;
                    work->_bodyAtkSt0 = BODY_RELEASE;
                }
                break;
            case BODY_RELEASE:
                if (work->_bodyAtkTimer == 0.0f) work->_bodyAtkSt0 = BODY_WAIT_NEUTRAL;
                else if (!work->_keyInput) work->_bodyAtkSt0 = BODY_SECOND_PUSH;
                break;
            case BODY_SECOND_PUSH:
                if (work->_bodyAtkTimer == 0.0f) {
                    work->_bodyAtkSt0 = BODY_WAIT_NEUTRAL;
                } else if (work->_keyInput) {
                    if (stickDir == work->_bodyAtkPad && !isInSequence(work, "SQ_JUMP") && !isInSequence(work, "SQ_FALL")) {
                        work->setKeyEventName("SQ_ATCK3");
                        work->_ctrlSt0 = 0;
                        work->_ctrlSt1 = 0;
                    }
                    work->_bodyAtkSt0 = BODY_WAIT_NEUTRAL;
                }
                break;
            }
        } else {
            work->_bodyAtkSt0 = BODY_WAIT_NEUTRAL;
        }
    }
    /* On the ground: the buttons. */
    if (!isInSequence(work, "SQ_JUMP") && !isInSequence(work, "SQ_FALL")) {
        bool panelOpen = work->_isPanel;
        if (panelOpen) {
            /* A panel is open and has most of the buttons: it tells whether an item or a technique was chosen. */
            bool handled = false;
            _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "ISCHECK");
            if (_messenger->getBoolCount() == 0 || _messenger->getBool(PANEL_IS_OPEN) == 0) {
                work->_isPanel = false;
            } else if (_messenger->getBool(PANEL_HAS_CHOSEN)) {
                if (_messenger->getBool(PANEL_IS_ITEM)) {
                    work->setKeyEventName("SQ_ITEM");
                } else {
                    setSeqLabel(ram, work, "SQ_WAZA", _messenger->getString(0));
                    work->setKeyEventName("SQ_WAZA");
                }
                handled = true;
            }
            if (handled == false) {
                if (pressed & PAD_CIRCLE) {
                    work->setKeyEventName("SQ_JUMP");
                    return;
                }
                if (pressed & PAD_TRIANGLE) {
                    openPanel(this, ram, work, "GENEEMGHEAL");
                } else if (!work->_keyInput && !(held & ~PAD_START) && (pressed & PAD_START)) {
                    _messenger->selectGroup("SOUND");
                    _messenger->appendString("CURSOR_NG");
                    _messenger->dispatchSelected("PLAY");
                }
            }
        } else {
            if (pressed & PAD_CIRCLE) {
                work->setKeyEventName("SQ_JUMP");
                return;
            }
            if (pressed & PAD_TRIANGLE) {
                openPanel(this, ram, work, "GENEEMGHEAL");
            } else if ((pressed & PAD_L1) && panelOpen == false) { /* closed for certain here; the original asks again */
                openPanel(this, ram, work, "GENERATEITEM");
            } else if ((pressed & PAD_R1) && panelOpen == false) {
                openPanel(this, ram, work, "GENERATEWAZA");
            } else if ((pressed & PAD_R2) && panelOpen == false) {
                openPanel(this, ram, work, "GENERATESTAT");
            } else if (pressed & PAD_CROSS) {
                if (work->_isMainLobby) {
                    /* Talk: a hit box in front of the player, 7 ahead and 4 up, for one frame. Whoever it touches is spoken to. */
                    igSmartPointer<beModelCtrlHITBOX> hitBox = beModelCtrlHITBOX::_instantiateRefFromPool(userPool(this));
                    hitBox->setName("Set");
                    hitBox->_kind = HIT_KIND_TALK;
                    hitBox->_start = 1.0f;
                    hitBox->_length = 1.0f;
                    hitBox->_offset.set(0.0f, 4.0f, 7.0f);
                    hitBox->_boxSize.set(3.0f, 3.0f, 3.0f);
                    work->_subCommand->addHitBox(hitBox);
                } else {
                    /* Pick up what lies here; with nothing there, attack. */
                    _messenger->selectGroup("DROPITEM");
                    _messenger->appendInt(ram->_ramNo);
                    _messenger->setRunCheck(1);
                    _messenger->dispatchSelected("ACTION1");
                    if (_messenger->getBoolCount() == 0 && ram->isTimerExpired("ATDELAY")) {
                        if (turnTimersFull) {
                            work->setKeyEventName("SQ_ATCK2");
                            igIntList *timers = work->_turnAtkTimer;
                            if (timers->getCount() != 0) memset(timers->_data, 0, timers->getCount() * sizeof(int));
                        } else {
                            work->setKeyEventName("SQ_ATCK1");
                        }
                        int delay = _gameRam->_playerDataListList->get(ram->_ramNo)->searchInt("ATTACKDELAY")->_data;
                        ram->startTimer("ATDELAY", framesToTime(delay));
                        int delayStep = (delay - DELAY_SHORTEST) / DELAY_STEP;
                        _messenger->sendNamed("MODELCTRL", "i_stpnl05", ram->_ramNo, g_attackDelaySeqNames[delayStep]);
                    }
                }
            } else if (!work->_keyInput && !(held & ~PAD_START) && (pressed & PAD_START)) {
                /* The status window, unless any player has a panel open. */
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
    int ramNo;
    beBaseInfo *info = ram->_parentInfo;
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    int held = 0;
    if (work->_isOnCtrl) {
        held = _padManager->getPadForPlayer(ram->_ramNo)->_button;
    }
    if (strcmp(work->_wCheckName, "Atck01") == 0) {
        switch (work->_wCheckSt) {
        case 0:
            work->_wCheckMode = 0;
            work->_wCheckSt = 1;
        case 1:
            if (!(held & PAD_CROSS)) {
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
        if (!(held & PAD_CROSS)) {
            onMessageText(ram, "SQ_WAIT");
        }
        ramNo = ram->_ramNo;
        _messenger->sendNamed("ACTION", info->getName(), ramNo, "ISCOMEND");
        if (_messenger->getBool(0)) {
            work->setWCheckName(0);
            runCommands((beModelCtrlInfo *)info, ram, work);
        }
    } else if (strcmp(work->_wCheckName, "Atck03") == 0 && !(held & PAD_CROSS)) {
        work->setWCheckName(0);
        runCommands((beModelCtrlInfo *)info, ram, work);
    }
}

/* Makes the player's work and puts it at its start point, ties it to the player's record (made anew for a player not
 * in use yet), and tells the arms, the meters and the numbers. */
void beNDMWMdlPlayer::onGenerate(beBaseInfoRam *ram)
{
    beNDMWMdlPlayerInfoWork *work;
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beNDMWMdlPlayerInfoWork> newWork = beNDMWMdlPlayerInfoWork::_instantiateRefFromPool(userPool(this));
        data->_work = newWork.p;
        work = newWork;
        work->_isPlayer = true;
        work->_directionLimiter.set(0.0f, TURN_LIMIT, 0.0f);
        igSmartPointer<igIntList> timers = igIntList::_instantiateRefFromPool(userPool(this));
        timers->setCapacity(TURN_DIRECTIONS);
        timers->setCount(TURN_DIRECTIONS);
        igIntList *list = timers;
        if (list->getCount() != 0) memset(list->_data, 0, list->getCount() * sizeof(int));
        work->_turnAtkTimer = timers.p;
    }
    /* without a place in the message, the stage's start point for this player */
    if (_messenger->getVec3Count() == 0 && _messenger->getMatrixCount() == 0) {
        igMatrix44f startMatrix;
        _messenger->pushArgContext();
        _messenger->selectGroup("PLAYERPOINT");
        _messenger->appendInt(0);
        _messenger->appendInt(ram->_ramNo);
        _messenger->dispatchSelected("GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            startMatrix = _messenger->getMatrix(0);
        }
        _messenger->popArgContext();
        _messenger->appendMatrix(startMatrix);
    }
    generate(ram);
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("GETPLAYER");
    beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
    work->_hp = player->searchInt("HP");
    work->_mHp = player->searchInt("MHP");
    /* who has no HP starts with everything */
    if (work->_hp->_data == 0) {
        int full = player->searchInt("MHP")->_data;
        player->searchInt("HP")->_data = full;
        full = player->searchInt("MMP")->_data;
        player->searchInt("MP")->_data = full;
    }
    /* A bug of the original: the loops stop short of the resistances and of the attack delay, so these keep what REFRACT and
     * METAL left. */
    for (int i = 0; i < UP_FIRE; i++) {
        player->searchIntList("UPDATA")->_data->set(i, 0);
    }
    for (int i = 0; i < DOWN_DELAY; i++) {
        player->searchIntList("DOWNDATA")->_data->set(i, 0);
    }
    if (!player->searchBool("ISUSE")->_data) {
        _messenger->selectGroup("GAMERAM");
        _messenger->appendInt(ram->_ramNo);
        _messenger->appendString(info->getName());
        _messenger->appendString(g_defaultPlayerNames[ram->_ramNo]);
        _messenger->dispatchSelected("GAMESTART");
        player->searchBoolList("BASE_ISUSE")->_data->setAll(g_baseIsUseInitial);
    }
    /* the weapon in the hand */
    if (player->searchStringList("POWERSOCKETNAME")->_data->getCount() != 0) {
        igStringRef socket = player->searchStringList("POWERSOCKETNAME")->_data->get(0);
        _messenger->sendDelayedNamed("PLAYERARMS", socket, ram->_ramNo, "GENERATE", 1);
    }
    _messenger->selectGroup("GAMERAM");
    _messenger->appendInt(ram->_ramNo);
    _messenger->dispatchSelected("RECALCPLAYER");
    _messenger->selectReceivers("NUMBERCTRL", "lvnm", ram->_ramNo);
    _messenger->appendInt(player->searchInt("LEVEL")->_data);
    _messenger->dispatchSelected("SETVALUE");
    _messenger->selectReceivers("METERCTRL", "hpmt", ram->_ramNo);
    {
        int maxHp = player->searchInt("MHP")->_data;
        _messenger->appendFloat(100.0f * (float)player->searchInt("HP")->_data / (float)maxHp);
    }
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "hpnm", ram->_ramNo);
    _messenger->appendInt(player->searchInt("HP")->_data);
    _messenger->dispatchSelected("SETVALUE");
    _messenger->selectReceivers("METERCTRL", "mpmt", ram->_ramNo);
    {
        int mp = player->searchInt("MP")->_data;
        beDataObjInt *maxMp = player->searchInt("MMP");
        _messenger->appendFloat((float)(mp * 100 / maxMp->_data));
    }
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "mpnm", ram->_ramNo);
    _messenger->appendInt(player->searchInt("MP")->_data);
    _messenger->dispatchSelected("SETVALUE");
    const char *const stageName = _system->_stageName;
    for (int i = 0; i < METAL_STAGES; i++) {
        if (strcmp(g_metalStageNames[i], stageName) == 0) {
            _messenger->sendNamed("PLAYER", 0, ram->_ramNo, "SETMETAL");
            break;
        }
    }
    for (int i = 0; i < MAIN_LOBBY_STAGES; i++) {
        if (strcmp(g_mainLobbyStageNames[i], stageName) == 0) {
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
    beBaseInfo *info = ram->_parentInfo;
    char openSequence[24];
    beNDMWMdlPlayerInfoWork *work = (beNDMWMdlPlayerInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (strcmp(work->_seqCodeName, "SQ_WAIT") == 0) {
        int ramNo = ram->_ramNo;
        _messenger->selectReceivers("MODELCTRL", info->getName(), ramNo);
        _messenger->appendString("i_pcnumic");
        sprintf(openSequence, "SQ_OPENP%d", ram->_ramNo);
        _messenger->appendString(openSequence);
        _messenger->appendFloat(NUMBER_ICON_FRAME);
        _messenger->appendVec3(igVec3f(0.0f, 10.0f, 0.0f));
        _messenger->appendBool(1);  /* ends with the sequence */
        _messenger->appendBool(1);  /* follows the model */
        _messenger->dispatchSelected("SETEFFECT");
    }
    if (work->_isPanel) {
        int closeSeq;
        if (getPanelCloseSeqListMetaEnum()->getEnumValue(work->_seqCodeName, closeSeq) == g_resultSuccess) {
            work->_isPanel = false;
            _messenger->sendNamed("NDMWPANEL", 0, ram->_ramNo, "REMOVE");
        }
    }
    checkStatusSequence(ram);
}

/* Leaves the player's backup chip where the model stood. */
/* The player's model goes. Its backup chip appears where it stood, with that player's own sequence, and when it did, takes
 * the bits and a part of the experience along. An open panel closes. */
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
