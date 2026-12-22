#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWMdlItem.h"
#include "dw4/game/ndmw/beNDMWMdlItemInfoWork.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/game/be.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/stateSteps.h"
#include <string.h>

/* Per instant item (recNo 1..25): the pickup panel model and the sequence it plays. */
struct ItemPickupSeq { const char *panel; const char *sequence; };
static ItemPickupSeq g_itemPickupSeqs[25] = {
    {"i_getitempnl02", "SQ_X5UP"},
    {"i_getitempnl02", "SQ_X20UP"},
    {"i_getitempnl02", "SQ_X100UP"},
    {"i_getitempnl01", "SQ_STRUP"},
    {"i_getitempnl01", "SQ_STRUP2"},
    {"i_getitempnl01", "SQ_DEFUP"},
    {"i_getitempnl01", "SQ_DEFUP2"},
    {"i_getitempnl03", "SQ_MHPUP"},
    {"i_getitempnl03", "SQ_MHPUP2"},
    {"i_getitempnl03", "SQ_MMPUP"},
    {"i_getitempnl03", "SQ_MMPUP2"},
    {"i_getitempnl01", "SQ_WISUP"},
    {"i_getitempnl01", "SQ_WISUP2"},
    {"i_getitempnl01", "SQ_SPIUP"},
    {"i_getitempnl01", "SQ_SPIUP2"},
    {"i_getitempnl01", "SQ_SPDUP"},
    {"i_getitempnl01", "SQ_SPDUP2"},
    {"i_getitempnl01", "SQ_FIREUP"},
    {"i_getitempnl01", "SQ_FIREUP2"},
    {"i_getitempnl01", "SQ_ICEUP"},
    {"i_getitempnl01", "SQ_ICEUP2"},
    {"i_getitempnl01", "SQ_THUNDUP"},
    {"i_getitempnl01", "SQ_THUNDUP2"},
    {"i_getitempnl01", "SQ_DARKUP"},
    {"i_getitempnl01", "SQ_DARKUP2"},
};
extern "C" { bool g_flagFolderSetValue = 1; }
extern "C" {
/* the model that lies in the stage for each ItemModel */
const char *g_itemFolderNames[10] = {
    "g_000bit", "g_000xdata1", "g_000xdata2", "g_000access", "g_000armor", "g_000boost1", "g_000item", "g_000key",
    "g_000penx", "g_000weapon"
};
/* "font00".."font03": the item-name font of each player */
const char *g_itemNameFontNames[4] = { "font00", "font01", "font02", "font03" };
}

/* beNDMWMdlItemInfoWork::_dbId: which database the item is from. */
enum ItemDatabase { DB_DISK, DB_INSTANT, DB_IMPORTANT, DB_WEAPON, DB_BLUE_ARMOR, DB_YELLOW_ARMOR, DB_ABILITY_CHIP };
/* _kind, the place in g_itemFolderNames: the first three have no name to show. */
enum ItemModel { MODEL_BIT, MODEL_XDATA1, MODEL_XDATA2, MODEL_ACCESS, MODEL_ARMOR, MODEL_BOOST, MODEL_DISK, MODEL_KEY, MODEL_PENX, MODEL_WEAPON, MODEL_COUNT };
/* How near a player has to come, squared: eight units. */
#define NEAR_DISTANCE_SQUARED 64.0f

namespace Gap {
namespace Bec {

/* Plays the pickup effect of the instant item with record `recNo` on the player; bits have a number instead. */
void beNDMWMdlItem::playPickupEffect(int recNo, int playerNo)
{

    _messenger->prepareDelayedSelection("PLAYER", 0, playerNo);
    int index = recNo - INSTANT_XDATA_5;
    _messenger->appendString(g_itemPickupSeqs[index].panel);
    _messenger->appendString(g_itemPickupSeqs[index].sequence);
    _messenger->appendFloat(1.0f);
    _messenger->appendVec3(igVec3f(g_vec3Zero));
    _messenger->appendBool(0);
    _messenger->appendBool(1);
    _messenger->enqueueSelected("SETEFFECT", 1);
}

bool beNDMWMdlItem::isKind(const char *kind)
{
    return strcmp(kind, "KIND_ITEM") == 0;
}

void beNDMWMdlItem::registerReceiver(beBaseInfoRam *ram)
{
    _messenger->registerReceiverFromInfo(ram, "DROPITEM");
}

void beNDMWMdlItem::begin()
{
    beBaseInfoManager::begin();
    _viewerSIManager = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
}

void beNDMWMdlItem::prepare()
{
    _lockRamList->removeAll();
}

/* Makes the item the message names by its record and database; its folder model gives its kind. A weapon or an armor is
 * drawn for the first player's level. */
void beNDMWMdlItem::onGenerate(beBaseInfoRam *ram)
{
    beBaseInfo *info = ram->_parentInfo;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    {
        igSmartPointer<beNDMWMdlItemInfoWork> work = beNDMWMdlItemInfoWork::_instantiateRefFromPool(userPool(this));
        data->_work = work.p;
        if (_messenger->getIntCount() != 0) {
            work.p->_recNo = _messenger->getInt(0);
            work.p->_dbId = _messenger->getInt(1);
        }
        for (int i = 0; i < MODEL_COUNT; i++) {
            if (strcmp(info->getName(), g_itemFolderNames[i]) == 0) {
                work->_kind = i;
                break;
            }
        }
        if (work->_kind < MODEL_ACCESS) {
            work->_isNamed = false;
        } else {
            work->_isNamed = true;
        }
        switch (work->_dbId) {
        case DB_DISK: {
            igSmartPointer<beNDMWItemDisk> item = beNDMWItemDisk::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
            item->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_INSTANT: {
            igSmartPointer<beNDMWItemInstant> item = beNDMWItemInstant::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
            item->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_IMPORTANT: {
            igSmartPointer<beNDMWItemImportant> item = beNDMWItemImportant::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
            item->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_ABILITY_CHIP: {
            igSmartPointer<beNDMWItemAbilityChip> item = beNDMWItemAbilityChip::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
            item->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_WEAPON:
        case DB_BLUE_ARMOR:
        case DB_YELLOW_ARMOR: {
            _messenger->pushArgContext();
            _messenger->sendGroup("GAMERAM", "GETPLAYER1");
            int level = ((beDataObjList *)_messenger->getObject(0))->searchInt("LEVEL")->_data;
            switch (work->_dbId) {
            case DB_WEAPON: {
                igSmartPointer<beNDMWItemWeapon> item = beNDMWItemWeapon::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
                item->setRandom(work->_recNo, this, level);
                work->setItemObject(item);
                break;
            }
            case DB_BLUE_ARMOR: {
                igSmartPointer<beNDMWItemBlueArmor> item = beNDMWItemBlueArmor::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
                item->setRandom(work->_recNo, this, level);
                work->setItemObject(item);
                break;
            }
            case DB_YELLOW_ARMOR: {
                igSmartPointer<beNDMWItemYellowArmor> item = beNDMWItemYellowArmor::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
                item->setRandom(work->_recNo, this, level);
                work->setItemObject(item);
                break;
            }
            }
            _messenger->popArgContext();
            break;
        }
        }
    }
    generate(ram);
}

/* The name over an item: it stands ten units above it and is dark every other half second. The text layer counts from the
 * middle of the screen, 100 pixels to a unit. */
#define BLINK_TIME 500000000
static const float BLINK_DARKER = 3.0f;
static const float LABEL_HEIGHT = 10.0f;
static const float TEXT_PIXELS = 100.0f;
static const float LABEL_LEFT = 0.7f;
static const float LABEL_DEPTH = -5.0f;

/* The states (_st0) of an item that shows its name. */
enum { LABEL_HIDDEN, LABEL_SHOWN };

/* Per frame: find the nearest player. A plain item (money, recovery) is used up by the first
 * player who comes near; a named item shows its name over itself in that player's font, locks
 * itself to the player, blinks the name colour and keeps the label on the item's screen position
 * until the player walks away (then the item is released by onErase). */
void beNDMWMdlItem::updateControl(beBaseInfoRam *ram)
{
    int x;
    int y;
    igVec3f color;
    igVec3f itemPos;
    igVec3f playerPos;
    igMatrix44f view(0);
    igMatrix44f projection(0);
    float distSq;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    beNDMWMdlItemInfoWork *work = (beNDMWMdlItemInfoWork *)data->_work.p;
    if (_lockRamList->getCount() == 0) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            _lockRamList->append(0);
        }
    }
    bool isNear = false;
    int ramNo = 0;
    if (beTargetObj::selectTarget(data->_node->_m, "PLAYER", "NEAR")) {
        float targetDistSq = beTargetObj::getTargetDistanceSq();
        ramNo = beTargetObj::getTargetRamNo();
        isNear = targetDistSq < NEAR_DISTANCE_SQUARED;
    }
    if (!work->_isNamed) {
        if (isNear) {
            work->_itemObject->use(this, ramNo);
            work->setKeyEventName("SQ_DDMG");
            switch (work->_itemObject->_recNo) {
            case INSTANT_BITS:
                g_mdlEntity = ram;
                g_mdlMatrix = &data->_node->_m;
                FloatingNumber_Spawn(((beNDMWItemInstant *)work->_itemObject.p)->_value, FLOATING_NUMBER_BIT);
                break;
            case INSTANT_XDATA_5: case INSTANT_XDATA_20: case INSTANT_XDATA_100: case INSTANT_STRENGTH_1:
            case INSTANT_STRENGTH_2: case INSTANT_DEFENSE_1: case INSTANT_DEFENSE_2: case INSTANT_MAX_HP_1:
            case INSTANT_MAX_HP_2: case INSTANT_MAX_MP_1: case INSTANT_MAX_MP_2: case INSTANT_WISDOM_1:
            case INSTANT_WISDOM_2: case INSTANT_SPIRIT_1: case INSTANT_SPIRIT_2: case INSTANT_SPEED_1:
            case INSTANT_SPEED_2: case INSTANT_FIRE_1: case INSTANT_FIRE_2: case INSTANT_ICE_1:
            case INSTANT_ICE_2: case INSTANT_THUNDER_1: case INSTANT_THUNDER_2: case INSTANT_DARK_1:
            case INSTANT_DARK_2:
                playPickupEffect(work->_itemObject->_recNo, ramNo);
                break;
            }
        }
    } else switch (ram->_st0) {
    case LABEL_HIDDEN:
        if (isNear == false) break;
        if (_lockRamList->get(ramNo) == 0) {
            const char *font = g_itemNameFontNames[ramNo];
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(font);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            const char *name = work->_itemObject->getRecordString(this, "NAME");
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(font);
            _messenger->appendString(name);
            _messenger->dispatchSelected("TEXTSET");
            work->_isColorLight = false;
            ram->removeTimer("COLOR");
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(font);
            _messenger->appendString("SET");
            _messenger->dispatchSelected("SWITCH");
            work->_isDispName = true;
            work->setFontType(font);
            work->_dispPlayerRamNo = ramNo;
            _lockRamList->set(ramNo, ram);
            nextState(ram);
        }
        if (ram->_st0 == LABEL_HIDDEN) break;
    case LABEL_SHOWN:
        if (ram->isTimerExpired("COLOR")) {
            beNDMWItemBase::getRevisionColor(&color, work->_itemObject.p);
            if (work->_isColorLight) {
                work->_isColorLight = false;
                color[0] /= BLINK_DARKER;
                color[1] /= BLINK_DARKER;
                color[2] /= BLINK_DARKER;
            } else {
                work->_isColorLight = true;
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(work->_fontType);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected("COLOR");
            ram->startTimer("COLOR", BLINK_TIME);
        }
        data->_node->_m.getTranslation(itemPos);
        _messenger->sendNamed("PLAYER", 0, work->_dispPlayerRamNo, "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igMatrix44f playerMatrix = _messenger->getMatrix(0);
            playerMatrix.getTranslation(playerPos);
            distSq = itemPos.distance2(playerPos);
        } else {
            distSq = 100.0f; /* the player is gone: far enough not to be near */
        }
        if (distSq < NEAR_DISTANCE_SQUARED) {
            int width;
            int height;
            igVec3f pos;
            igVec3f eye;
            view.makeIdentity();
            projection.makeIdentity();
            view = _viewerSIManager->_parameters->_viewMatrix;
            projection = _viewerSIManager->_parameters->_projectionMatrix;
            data->_node->_m.getTranslation(pos);
            pos[1] += LABEL_HEIGHT;
            eye.transformPoint(pos, view);
            pos.transformPoint(eye, projection);
            _insight->_visualContext->getViewport(x, y, width, height);
            float screenX = x + (1.0f + pos.vec[0]) * width / 2.0f;
            float screenY = height - (y + (1.0f + pos.vec[1]) * height / 2.0f);
            screenX -= width / 2;
            screenY = height - screenY - height / 2;
            screenX /= TEXT_PIXELS;
            screenY /= TEXT_PIXELS;
            screenX -= LABEL_LEFT;
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(work->_fontType);
            _messenger->appendVec3(igVec3f(screenX, screenY, LABEL_DEPTH));
            _messenger->dispatchSelected("SETPOSITION");
        } else {
            onErase(ram);
            setState(ram, LABEL_HIDDEN);
        }
        break;
    }
}

/* Takes the name off and frees the player it was shown to. */
void beNDMWMdlItem::onErase(beBaseInfoRam *ram)
{
    beNDMWMdlItemInfoWork *work = (beNDMWMdlItemInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (work->_isDispName) {
        work->_isDispName = false;
        _lockRamList->set(work->_dispPlayerRamNo, 0);
        work->_dispPlayerRamNo = -1;
        _messenger->selectGroup("TEXTCTL");
        _messenger->appendString("ITNAMEFONT");
        _messenger->appendString(work->_fontType);
        _messenger->appendString("CLR");
        _messenger->dispatchSelected("SWITCH");
    }
}

void beNDMWMdlItem::onSequenceChange(beBaseInfoRam *ram)
{
    if (strcmp(((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work->_seqCodeName, "SQ_EXIT") == 0)
        onErase(ram);
}

/* The player to whom the item shows its name takes it, if there is room for it. */
void beNDMWMdlItem::onAction1(beBaseInfoRam *ram)
{
    beNDMWMdlItemInfoWork *work = (beNDMWMdlItemInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (_messenger->getBoolCount() == 0 && work->_isNamed && work->_isDispName) {
        int playerNo = _messenger->getInt(0);
        if (playerNo == work->_dispPlayerRamNo) {
            bool canTake = true;
            _messenger->pushArgContext();
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            beDataObjList *player = (beDataObjList *)_messenger->getObject(0);
            switch (work->_kind) {
            case MODEL_ACCESS:
            case MODEL_ARMOR:
            case MODEL_WEAPON:
                if (player->searchObjectList("DEVICEFOLDER")->_data->getCount() >= MAX_DEVICES) {
                    canTake = false;
                }
                break;
            case MODEL_BOOST:
            case MODEL_DISK:
            case MODEL_PENX: {
                igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data;
                if (((beNDMWItemDisk *)disks->get(beNDMWItemBase::indexOfRecNo(disks, work->_recNo)))->_kazu >= MAX_DISKS) {
                    canTake = false;
                }
                break;
            }
            }
            if (canTake) {
                igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->_data;
                switch (work->_kind) {
                case MODEL_ACCESS:
                case MODEL_ARMOR:
                case MODEL_WEAPON:
                    devices->append(work->_itemObject);
                    break;
                case MODEL_BOOST:
                case MODEL_DISK:
                case MODEL_PENX: {
                    igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data;
                    beNDMWItemDisk *disk = (beNDMWItemDisk *)disks->get(beNDMWItemBase::indexOfRecNo(disks, work->_recNo));
                    if (disk->_kazu != MAX_DISKS) {
                        disk->_kazu++;
                    }
                    break;
                }
                case MODEL_KEY: {
                    _messenger->sendGroup("GAMERAM", "GETCOMMON");
                    beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
                    common->searchBoolList("FLAGFOLDER")->_data->set(work->_recNo, g_flagFolderSetValue);
                    break;
                }
                }
                int ramNo = ram->_ramNo;
                _messenger->sendNamed("DROPITEM", ram->_parentInfo->getName(), ramNo, "SQ_DDMG");
                onErase(ram);
            }
            _messenger->popArgContext();
            if (canTake) {
                _messenger->appendBool(1);
            }
        }
    }
}
}
}
