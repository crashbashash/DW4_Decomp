#include "dw4/support/reflected.h"
#include "dw4/game/be.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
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
extern "C" { beBaseInfoRam *g_mdlEntity; }
extern "C" { igMatrix44f *g_mdlMatrix; }
extern "C" {
const char *g_itemFolderNames[10] = { "g_000bit", "g_000xdata1", "g_000xdata2", "g_000access", "g_000armor", "g_000boost1", "g_000item", "g_000key", "g_000penx", "g_000weapon" };
/* "font00".."font03": the item-name font of each player */
const char *g_itemNameFontNames[4] = { "font00", "font01", "font02", "font03" };
}

/* beNDMWMdlItemInfoWork::_dbId: which database the item is from. */
enum ItemDatabase { DB_DISK, DB_INSTANT, DB_IMPORTANT, DB_WEAPON, DB_BLUE_ARMOR, DB_YELLOW_ARMOR, DB_ABILITY_CHIP };
/* _kind, the place in g_itemFolderNames: the first three have no name to show. */
enum ItemKind { KIND_BIT, KIND_XDATA1, KIND_XDATA2, KIND_ACCESS, KIND_ARMOR, KIND_BOOST, KIND_DISK, KIND_KEY, KIND_PENX, KIND_WEAPON, KIND_COUNT };
/* What a player can hold: items in the device folder, and disks of one sort. */
enum { DEVICE_FOLDER_SIZE = 36, DISK_LIMIT = 9 };

namespace Gap {
namespace Bec {

/* The pool the items themselves are made in: the owner's own, or the game's first. */
static inline igMemoryPool *itemPool(const igObject *owner)
{
    igMemoryPool *own = owner->getMemoryPool();
    return g_useOwnerAllocator != 0 ? own : igGetMemoryPool(kIGMemoryPoolHandleUser0);
}

/* Plays the pickup effect of instant item recNo (1..25) on player playerNo. */
void beNDMWMdlItem::playPickupEffect(int recNo, int playerNo)
{
    int index;

    _messenger->prepareDelayedSelection("PLAYER", 0, playerNo);
    index = recNo - 1;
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
        for (int i = 0; i < KIND_COUNT; i++) {
            if (strcmp(info->getName(), g_itemFolderNames[i]) == 0) {
                work->_kind = i;
                break;
            }
        }
        if (work->_kind < KIND_ACCESS) {
            work->_isNamed = false;
        } else {
            work->_isNamed = true;
        }
        switch ((unsigned int)work->_dbId) {
        case DB_DISK: {
            igSmartPointer<beNDMWItemDisk> item = beNDMWItemDisk::_instantiateRefFromPool(itemPool(this));
            item.p->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_INSTANT: {
            igSmartPointer<beNDMWItemInstant> item = beNDMWItemInstant::_instantiateRefFromPool(itemPool(this));
            item.p->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_IMPORTANT: {
            igSmartPointer<beNDMWItemImportant> item = beNDMWItemImportant::_instantiateRefFromPool(itemPool(this));
            item.p->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_ABILITY_CHIP: {
            igSmartPointer<beNDMWItemAbilityChip> item = beNDMWItemAbilityChip::_instantiateRefFromPool(itemPool(this));
            item.p->set(work->_recNo);
            work->setItemObject(item);
            break;
        }
        case DB_WEAPON:
        case DB_BLUE_ARMOR:
        case DB_YELLOW_ARMOR:
            _messenger->pushArgContext();
            _messenger->sendGroup("GAMERAM", "GETPLAYER1");
            int level = ((beDataObjList *)_messenger->getObject(0))->searchInt("LEVEL")->_data;
            switch ((unsigned int)work->_dbId) {
            case DB_WEAPON: {
                igSmartPointer<beNDMWItemWeapon> item = beNDMWItemWeapon::_instantiateRefFromPool(itemPool(this));
                item.p->setRandom(work->_recNo, (beNDMWStatus *)this, level);
                work->setItemObject(item);
                break;
            }
            case DB_BLUE_ARMOR: {
                igSmartPointer<beNDMWItemBlueArmor> item = beNDMWItemBlueArmor::_instantiateRefFromPool(itemPool(this));
                item.p->setRandom(work->_recNo, (beNDMWStatus *)this, level);
                work->setItemObject(item);
                break;
            }
            case DB_YELLOW_ARMOR: {
                igSmartPointer<beNDMWItemYellowArmor> item = beNDMWItemYellowArmor::_instantiateRefFromPool(itemPool(this));
                item.p->setRandom(work->_recNo, (beNDMWStatus *)this, level);
                work->setItemObject(item);
                break;
            }
            }
            _messenger->popArgContext();
            break;
        }
    }
    generate(ram);
}

/* Per frame: find the nearest player. A plain item (money, recovery) is used up by the first
 * player who comes near; a named item shows its name over itself in that player's font, locks
 * itself to the player, blinks the name colour and keeps the label on the item's screen position
 * until the player walks away (then the item is released by onErase). */
void beNDMWMdlItem::updateControl(beBaseInfoRam *ram)
{
    beModelCtrlInfoRamData *data;
    beNDMWMdlItemInfoWork *work;
    int i;
    bool isNear;
    int ramNo;
    int x, y, w, h;
    igVec3f color;
    igVec3f itemPos;
    igVec3f playerPos;
    igVec3f pos;
    igVec3f eye;
    igMatrix44f view(0);
    igMatrix44f projection(0);
    float distSq;
    data = (beModelCtrlInfoRamData *)ram->getData("ONE");
    work = (beNDMWMdlItemInfoWork *)data->_work.p;
    if (_lockRamList->_count == 0) {
        for (i = 0; i < 4; i++) {
            _lockRamList->append(0);
        }
    }
    isNear = false;
    ramNo = 0;
    if (beTargetObj::selectTarget(data->_node->_m, "PLAYER", "NEAR")) {
        float distSq = beTargetObj::getTargetDistanceSq();
        ramNo = beTargetObj::getTargetRamNo();
        isNear = distSq < 64.0f;
    }
    if (!work->_isNamed) {
        if (isNear) {
            work->_itemObject->use((beNDMWGameRam *)this, ramNo);
            work->setKeyEventName("SQ_DDMG");
            switch (work->_itemObject.p->_recNo) {
            case 0:
                g_mdlEntity = ram;
                g_mdlMatrix = &data->_node->_m;
                FloatingNumber_Spawn(((beNDMWItemInstant *)work->_itemObject.p)->_value, 4);
                break;
            case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
            case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
            case 21: case 22: case 23: case 24: case 25:
                playPickupEffect(work->_itemObject.p->_recNo, ramNo);
                break;
            }
        }
    } else switch (ram->_st0) {
    case 0:
        if (isNear == 0) break;
        if (_lockRamList->get(ramNo) == 0) {
            const char *font = g_itemNameFontNames[ramNo];
            const char *name;
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(font);
            _messenger->appendString("CENTER");
            _messenger->dispatchSelected("ALIGN");
            /* The record getters only read the manager's _messenger: their real parameter is the shared base
             * beBaseInfoManager. */
            name = work->_itemObject.p->getRecordString(this, "NAME");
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
            ram->_st0++;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
        }
        if (ram->_st0 == 0) break;
    case 1:
        if (ram->isTimerExpired("COLOR")) {
            beNDMWItemBase::getRevisionColor(&color, work->_itemObject.p);
            if (work->_isColorLight) {
                work->_isColorLight = false;
                color[0] /= 3.0f;
                color[1] /= 3.0f;
                color[2] /= 3.0f;
            } else {
                work->_isColorLight = true;
            }
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(work->_fontType);
            _messenger->appendVec3(igVec3f(color));
            _messenger->dispatchSelected("COLOR");
            ram->startTimer("COLOR", 500000000);
        }
        data->_node->_m.getTranslation(itemPos);
        _messenger->sendNamed("PLAYER", 0, work->_dispPlayerRamNo, "GETMATRIX");
        if (_messenger->getMatrixCount() != 0) {
            igMatrix44f playerMatrix = _messenger->getMatrix(0);
            playerMatrix.getTranslation(playerPos);
            distSq = itemPos.distance2(playerPos);
        } else {
            distSq = 100.0f;
        }
        if (distSq < 64.0f) {
            float screenX, screenY;
            view.makeIdentity();
            projection.makeIdentity();
            view = _viewerSIManager->_parameters->_viewMatrix;
            projection = _viewerSIManager->_parameters->_projectionMatrix;
            data->_node->_m.getTranslation(pos);
            pos[1] += 10.0f;
            eye.transformPoint(pos, view);
            pos.transformPoint(eye, projection);
            _insight->_visualContext->getViewport(x, y, w, h);
            screenX = x + ((1.0f + pos.vec[0]) * w) / 2.0f;
            screenY = h - (y + ((1.0f + pos.vec[1]) * h) / 2.0f);
            screenX -= w / 2;
            screenY = (h - screenY) - h / 2;
            screenX /= 100.0f;
            screenY /= 100.0f;
            screenX -= 0.7f;
            _messenger->selectGroup("TEXTCTL");
            _messenger->appendString("ITNAMEFONT");
            _messenger->appendString(work->_fontType);
            _messenger->appendVec3(igVec3f(screenX, screenY, -5.0f));
            _messenger->dispatchSelected("SETPOSITION");
        } else {
            onErase(ram);
            ram->_st0 = 0;
            ram->_st3 = 0;
            ram->_st2 = 0;
            ram->_st1 = 0;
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

/* The player whose name is shown takes the item, if there is room for it. */
void beNDMWMdlItem::onAction1(beBaseInfoRam *ram)
{
    beNDMWMdlItemInfoWork *work;
    int playerNo;
    bool canTake;
    beDataObjList *player;
    work = (beNDMWMdlItemInfoWork *)((beModelCtrlInfoRamData *)ram->getData("ONE"))->_work.p;
    if (_messenger->getBoolCount() == 0 && work->_isNamed && work->_isDispName) {
        playerNo = _messenger->getInt(0);
        if (playerNo == work->_dispPlayerRamNo) {
            canTake = true;
            _messenger->pushArgContext();
            _messenger->selectGroup("GAMERAM");
            _messenger->appendInt(playerNo);
            _messenger->dispatchSelected("GETPLAYER");
            player = (beDataObjList *)_messenger->getObject(0);
            switch (work->_kind) {
            case KIND_ACCESS:
            case KIND_ARMOR:
            case KIND_WEAPON:
                if (player->searchObjectList("DEVICEFOLDER")->_data->_count >= DEVICE_FOLDER_SIZE) {
                    canTake = false;
                }
                break;
            case KIND_BOOST:
            case KIND_DISK:
            case KIND_PENX: {
                igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data;
                if (((beNDMWItemDisk **)disks->_data)[beNDMWItemBase::indexOfRecNo(disks, work->_recNo)]->_kazu >= DISK_LIMIT) {
                    canTake = false;
                }
                break;
            }
            }
            if (canTake) {
                igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->_data;
                switch (work->_kind) {
                case KIND_ACCESS:
                case KIND_ARMOR:
                case KIND_WEAPON:
                    devices->append(work->_itemObject.p);
                    break;
                case KIND_BOOST:
                case KIND_DISK:
                case KIND_PENX: {
                    igObjectList *disks = player->searchObjectList("DISKFOLDER")->_data;
                    beNDMWItemDisk *disk = ((beNDMWItemDisk **)disks->_data)[beNDMWItemBase::indexOfRecNo(disks, work->_recNo)];
                    int count = disk->_kazu;
                    if (count != DISK_LIMIT) {
                        disk->_kazu = count + 1;
                    }
                    break;
                }
                case KIND_KEY: {
                    _messenger->sendGroup("GAMERAM", "GETCOMMON");
                    beDataObjList *common = (beDataObjList *)_messenger->getObject(0);
                    int recNo = work->_recNo;
                    common->searchBoolList("FLAGFOLDER")->_data->set(recNo, g_flagFolderSetValue);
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
