#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/game/ndmw/beNDMWItemWaza.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/be.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/playerLists.h"
#include <string.h>

/* Inventory word shared by every beNDMWItem* class: bits 0-9 record number, bit 10 equipped flag,
 * bits 12-15 kind. Weapons and blue armor add the pocket in bits 16-19, every armor and weapon the
 * revision in bits 20-30, and a disk its stack count in bits 16-19. */
enum {
    ITEM_REC_NO_MASK = 0x3FF,
    ITEM_POCKET_SHIFT = 16,
    ITEM_POCKET_MASK = 0xF,
    ITEM_REVISION_SHIFT = 20,
    ITEM_REVISION_MASK = 0x7FF,
    ITEM_DISK_COUNT_SHIFT = 16,
    ITEM_DISK_COUNT_MASK = 0xF
};

/* matching construct: natural, one of the enum above: the packing functions are 16 bytes short */
const int ITEM_EQUIPPED_BIT = 0x400;

static inline igRandomNumber *systemRandom(beSystem *system) {
    return system->_random;
}

namespace Gap {
namespace Bec {

/* Send "DATABASE <name>" / "GETDATABASE" to the messenger and return the database object it
 * answers with. */
beDataBase *beNDMWItemBase::requestDataBase(beBaseInfoManager *manager, const char *name) {
    beMessenger *messenger = manager->_messenger;
    messenger->sendNamed("DATABASE", name, 0, "GETDATABASE");
    return (beDataBase *)messenger->getObject(0);
}

int beNDMWItemBase::getRecordInt(beBaseInfoManager *manager, const char *key) {
    return getDataBase(manager)->getRecordInt(_recNo, key);
}

bool beNDMWItemBase::getRecordBool(beBaseInfoManager *manager, const char *key) {
    return getDataBase(manager)->getRecordBool(_recNo, key);
}

const char *beNDMWItemBase::getRecordString(beBaseInfoManager *manager, const char *key) {
    return getDataBase(manager)->getRecordString(_recNo, key);
}

/* Text colour of an item name: grey for chips, disks, consumables and key items and for the three
 * unidentified pieces of equipment, otherwise by revision from cyan (1-30) through green, yellow and orange
 * to magenta (1000 and above). */
void beNDMWItemBase::getRevisionColor(igVec3f *out, beNDMWItemBase *item) {
    igVec3f color(0.9f, 0.9f, 0.9f);
    int kind = item->_kindNo;

    if (kind == ITEM_KIND_ABILITY_CHIP || kind == ITEM_KIND_DISK || kind == ITEM_KIND_INSTANT ||
        kind == ITEM_KIND_IMPORTANT) {
        *out = color;
        return;
    }
    if ((kind == ITEM_KIND_WEAPON && item->_recNo == UNIDENTIFIED_WEAPON) ||
        (kind == ITEM_KIND_BLUE_ARMOR && item->_recNo == UNIDENTIFIED_BLUE_ARMOR) ||
        (kind == ITEM_KIND_YELLOW_ARMOR && item->_recNo == UNIDENTIFIED_YELLOW_ARMOR)) {
        *out = color;
        return;
    }
    int revision = ((beNDMWItemRevisionBase *)item)->_revision;
    if (revision >= 1000) {
        color = igVec3f(1.0f, 0.0f, 0.9f);
    } else if (revision >= 501) {
        color = igVec3f(1.0f, 0.6f, 0.1f);
    } else if (revision >= 101) {
        color = igVec3f(0.9f, 0.8f, 0.1f);
    } else if (revision >= 31) {
        color = igVec3f(0.4f, 1.0f, 0.6f);
    } else if (revision > 0) {
        color = igVec3f(0.1f, 0.9f, 1.0f);
    }
    *out = color;
}

/* The shop price of an item: the record's HANBAI (sale) or KAITORI (buy-back) value, plus 100 or 25 per revision point of
 * equipment and a bonus for the pocket of weapons and blue armor. */
int beNDMWItemBase::getPrice(beBaseInfoManager *manager, const char *priceKey) {
    int price;

    if (strcmp(priceKey, "HANBAI") == 0) {
        price = getRecordInt(manager, "HANBAI");
        if (_kindNo == ITEM_KIND_YELLOW_ARMOR) {
            price += ((beNDMWItemRevisionBase *)this)->_revision * 100;
        } else if (_kindNo == ITEM_KIND_WEAPON || _kindNo == ITEM_KIND_BLUE_ARMOR) {
            price += ((beNDMWItemRevisionBase *)this)->_revision * 100;
            int pocketBonus[6] = {0, 500, 1500, 6000, 12000, 24000};
            price += pocketBonus[((beNDMWItemRevisionPocketBase *)this)->_pocket];
        }
    } else {
        price = getRecordInt(manager, "KAITORI");
        if (_kindNo == ITEM_KIND_YELLOW_ARMOR) {
            price += ((beNDMWItemRevisionBase *)this)->_revision * 25;
        } else if (_kindNo == ITEM_KIND_WEAPON || _kindNo == ITEM_KIND_BLUE_ARMOR) {
            price += ((beNDMWItemRevisionBase *)this)->_revision * 25;
            int pocketBonus[6] = {0, 250, 750, 3000, 6000, 12000};
            price += pocketBonus[((beNDMWItemRevisionPocketBase *)this)->_pocket];
        }
    }
    return price;
}

/* Index of the first item in `items` whose record number is `recNo`, or -1. */
int beNDMWItemBase::indexOfRecNo(igObjectList *items, int recNo) {
    int count = items->getCount();
    for (int i = 0; i < count; i++) {
        if (recNo == ((beNDMWItemBase *)items->get(i))->_recNo) return i;
    }
    return -1;
}

/* One draw in 6000 gives revision level + 1; the first half of the range gives a random 1..level
 * less a tenth of the first draw, floored at 0; the rest give 0. */
void beNDMWItemRevisionBase::rollRevision(beBaseInfoManager *manager, unsigned int level) {
    int roll = systemRandom(manager->_system)->getNumber() % 6000U + 1;
    int bonus = systemRandom(manager->_system)->getNumber() % level + 1;
    int revision;

    if (roll == 1) {
        revision = level + 1;
    } else if (roll < 3001) {
        revision = bonus - roll / 10;
    } else {
        revision = 0;
    }
    if (revision < 0) revision = 0;
    _revision = revision;
}

/* A draw from 1 to 620, less 1 and one more for each 100 levels, picks the pockets: below 32 one, below 16 two, below 8 three,
 * below 4 four, so each extra pocket halves the odds, and else none. A bug of the original: five needs it to be 1 exactly, so
 * more levels, which take it below 1, make four likelier and five no likelier. */
void beNDMWItemRevisionPocketBase::rollPocket(beBaseInfoManager *manager, int level) {
    int roll = systemRandom(manager->_system)->getNumber() % 620U + 1 - (level / 10 + 10) / 10;
    int pocket;

    if (roll == 1) {
        pocket = 5;
    } else if (roll < 4) {
        pocket = 4;
    } else if (roll < 8) {
        pocket = 3;
    } else if (roll < 16) {
        pocket = 2;
    } else if (roll < 32) {
        pocket = 1;
    } else {
        pocket = 0;
    }
    _pocket = pocket;
}

beDataBase *beNDMWItemWeapon::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "weapon");
}

void beNDMWItemWeapon::set(int recNo, int pocket, int revision) {
    _kindNo = ITEM_KIND_WEAPON;
    _recNo = recNo;
    _isEquip = false;
    _pocket = pocket;
    _revision = revision;
}

void beNDMWItemWeapon::setRandom(int recNo, beBaseInfoManager *manager, int level) {
    rollPocket(manager, level);
    rollRevision(manager, level);
    set(recNo, _pocket, _revision);
}

/* Packs this item into an inventory word. */
int beNDMWItemWeapon::pack() {
    int packed = _recNo;
    packed |= _isEquip ? ITEM_EQUIPPED_BIT : 0;
    packed |= _kindNo << ITEM_KIND_SHIFT;
    packed |= _pocket << ITEM_POCKET_SHIFT;
    packed |= _revision << ITEM_REVISION_SHIFT;
    return packed;
}

/* Unpacks an inventory word into this item. */
void beNDMWItemWeapon::unpack(int packed) {
    _recNo = packed & ITEM_REC_NO_MASK;
    _isEquip = (packed & ITEM_EQUIPPED_BIT) != 0;
    _kindNo = (ItemKind)((packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK);
    _pocket = (packed >> ITEM_POCKET_SHIFT) & ITEM_POCKET_MASK;
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemBlueArmor::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "armor1");
}

void beNDMWItemBlueArmor::set(int recNo, int pocket, int revision) {
    _kindNo = ITEM_KIND_BLUE_ARMOR;
    _recNo = recNo;
    _isEquip = false;
    _pocket = pocket;
    _revision = revision;
}

void beNDMWItemBlueArmor::setRandom(int recNo, beBaseInfoManager *manager, int level) {
    rollPocket(manager, level);
    rollRevision(manager, level);
    set(recNo, _pocket, _revision);
}

/* Packs this item into an inventory word. */
int beNDMWItemBlueArmor::pack() {
    int packed = _recNo;
    packed |= _isEquip ? ITEM_EQUIPPED_BIT : 0;
    packed |= _kindNo << ITEM_KIND_SHIFT;
    packed |= _pocket << ITEM_POCKET_SHIFT;
    packed |= _revision << ITEM_REVISION_SHIFT;
    return packed;
}

/* Unpacks an inventory word into this item. */
void beNDMWItemBlueArmor::unpack(int packed) {
    _recNo = packed & ITEM_REC_NO_MASK;
    _isEquip = (packed & ITEM_EQUIPPED_BIT) != 0;
    _kindNo = (ItemKind)((packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK);
    _pocket = (packed >> ITEM_POCKET_SHIFT) & ITEM_POCKET_MASK;
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemYellowArmor::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "armor2");
}

void beNDMWItemYellowArmor::set(int recNo, int revision) {
    _kindNo = ITEM_KIND_YELLOW_ARMOR;
    _recNo = recNo;
    _isEquip = false;
    _revision = revision;
}

void beNDMWItemYellowArmor::setRandom(int recNo, beBaseInfoManager *manager, int level) {
    rollRevision(manager, level);
    set(recNo, _revision);
}

/* Packs this item into an inventory word. */
int beNDMWItemYellowArmor::pack() {
    int packed = _recNo;
    packed |= _isEquip ? ITEM_EQUIPPED_BIT : 0;
    packed |= _kindNo << ITEM_KIND_SHIFT;
    packed |= _revision << ITEM_REVISION_SHIFT;
    return packed;
}

/* Unpacks an inventory word into this item. */
void beNDMWItemYellowArmor::unpack(int packed) {
    _recNo = packed & ITEM_REC_NO_MASK;
    _isEquip = (packed & ITEM_EQUIPPED_BIT) != 0;
    _kindNo = (ItemKind)((packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK);
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemAbilityChip::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "abChip");
}

void beNDMWItemAbilityChip::set(int recNo) {
    _kindNo = ITEM_KIND_ABILITY_CHIP;
    _recNo = recNo;
    _isEquip = false;
}

/* Packs this item into an inventory word. */
int beNDMWItemAbilityChip::pack() {
    int packed = _recNo;
    packed |= _isEquip ? ITEM_EQUIPPED_BIT : 0;
    packed |= _kindNo << ITEM_KIND_SHIFT;
    return packed;
}

/* Unpacks an inventory word into this item. */
void beNDMWItemAbilityChip::unpack(int packed) {
    _recNo = packed & ITEM_REC_NO_MASK;
    _isEquip = (packed & ITEM_EQUIPPED_BIT) != 0;
    _kindNo = (ItemKind)((packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK);
}

beDataBase *beNDMWItemDisk::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "conItem");
}

void beNDMWItemDisk::set(int recNo) {
    _kindNo = ITEM_KIND_DISK;
    _recNo = recNo;
    _isEquip = false;
    _kazu = 0;
}

/* Packs this item into an inventory word. */
int beNDMWItemDisk::pack() {
    int packed = _recNo;
    packed |= _isEquip ? ITEM_EQUIPPED_BIT : 0;
    packed |= _kindNo << ITEM_KIND_SHIFT;
    packed |= _kazu << ITEM_DISK_COUNT_SHIFT;
    return packed;
}

/* Unpacks an inventory word into this item. */
void beNDMWItemDisk::unpack(int packed) {
    _recNo = packed & ITEM_REC_NO_MASK;
    _isEquip = (packed & ITEM_EQUIPPED_BIT) != 0;
    _kindNo = (ItemKind)((packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK);
    _kazu = (packed >> ITEM_DISK_COUNT_SHIFT) & ITEM_DISK_COUNT_MASK;
}

/* Uses a disk on player `playerNo`. Those for HP and MP restore what the record says. The Cure Disk takes a poison away with
 * 9 chances in ten, less one for each point of the poison's strength; the Raise Disk raises the players whose backup chips
 * lie near; the Gate Disk runs the gate script and is the only one whose use returns true.
 * matching construct: natural, one switch over all records: 112 bytes less */
bool beNDMWItemDisk::use(beBaseInfoManager *manager, int playerNo) {
    int recNo = _recNo;

    switch (recNo) {
    case DISK_RECOVERY: {
        beNDMWGameRam *ram = (beNDMWGameRam *)manager->_insight->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeHp(playerNo, getRecordInt(manager, "HP"), -1);
        ram->changeMp(playerNo, getRecordInt(manager, "MP"));
        return false;
    }
    }
    switch (recNo) {
    case DISK_HP_1: case DISK_HP_2: case DISK_HP_3: {
        int hp = getRecordInt(manager, "HP");
        beNDMWGameRam *ram = (beNDMWGameRam *)manager->_insight->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeHp(playerNo, hp, -1);
        return false;
    }
    }
    switch (recNo) {
    case DISK_MP_1: case DISK_MP_2: case DISK_MP_3: {
        int mp = getRecordInt(manager, "MP");
        beNDMWGameRam *ram = (beNDMWGameRam *)manager->_insight->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeMp(playerNo, mp);
        return false;
    }
    }
    switch (recNo) {
    case DISK_CURE: {
        beMessenger *messenger = manager->_messenger;
        messenger->sendNamed("PLAYER", 0, playerNo, "GETPEBASEWORK");
        beBaseInfoRam *model = (beBaseInfoRam *)messenger->getObject(0);
        beNDMWMdlPEBaseInfoWork *work = (beNDMWMdlPEBaseInfoWork *)messenger->getObject(1);
        if (work->isPoisoned()) {
            int endurance = work->_poisonEndurance;
            if (8 - endurance >= (int)(systemRandom(manager->_system)->getNumber() % 10U)) {
                work->curePoison(model);
            }
        }
        return false;
    }
    case DISK_RAISE: {
        beMessenger *messenger = manager->_messenger;
        messenger->selectGroup("GAMERAM");
        messenger->appendString("P2PKOUKAMAGIC");
        messenger->appendInt(playerNo);
        messenger->appendInt(playerNo);
        messenger->appendInt(-TECHNIQUE_RAISE);
        messenger->dispatchSelected("FIGHTCALC");
        return false;
    }
    case DISK_GATE: {
        igObject *lua = manager->_insight->getManagerByType(beLua::getClassMeta());
        SYSsetGateStage("Player", playerNo);
        ((beLua *)lua)->runNamedChunk("gatedisc.lua", 0);
        return true;
    }
    }
    return false;
}

beDataBase *beNDMWItemInstant::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "insItem");
}

void beNDMWItemInstant::set(int recNo) {
    _recNo = recNo;
    _kindNo = ITEM_KIND_INSTANT;
}

/* Uses a consumable on player `playerNo`, by the record's UP value. Record 0 pays bits: a random
 * amount from a band set by the first player's level, raised by its BITRITSU percentage, kept in
 * _value. Records 1-3 add to the player's "XDATA"; 4-25 add to one UPCNT counter and recalculate the
 * player, the only use that returns true. */
bool beNDMWItemInstant::use(beBaseInfoManager *manager, int playerNo) {
    int low;
    int high;
    beMessenger *messenger;
    beDataObjList *player;
    int up;
    int counter;
    int roll;
    int count;

    messenger = manager->_messenger;
    messenger->selectGroup("GAMERAM");
    messenger->appendInt(playerNo);
    messenger->dispatchSelected("GETPLAYER");
    player = (beDataObjList *)messenger->getObject(0);
    up = getRecordInt(manager, "UP");
    unsigned int recNo = _recNo;
    switch (recNo) {
    case INSTANT_BITS: {
        messenger->sendGroup("GAMERAM", "GETPLAYER1");
        beDataObjList *leader = (beDataObjList *)messenger->getObject(0);
        int level = leader->searchInt("LEVEL")->_data;
        int rate = leader->searchInt("BITRITSU")->_data;
        messenger->sendGroup("GAMERAM", "GETCOMMON");
        beDataObjList *common = (beDataObjList *)messenger->getObject(0);
        int bits = player->searchInt("BIT")->_data;
        common->searchInt("DIFFICULTY");  /* the original looks it up and does not use it */
        if (level < 19) { low = 10; high = 55; }
        else if (level < 39) { low = 55; high = 100; }
        else if (level < 60) { low = 87; high = 195; }
        else if (level < 94) { low = 162; high = 350; }
        else if (level < 108) { low = 232; high = 520; }
        else if (level < 144) { low = 340; high = 700; }
        else if (level < 203) { low = 446; high = 860; }
        else { low = 566; high = 1160; }
        unsigned int draw = systemRandom(manager->_system)->getNumber() % (unsigned int)(high - low);
        roll = draw + low;
        int amount = roll * (rate + 100) / 100;
        player->searchInt("BIT")->setData(bits + amount);
        _value = amount;
        break;
    }
    case INSTANT_XDATA_5: case INSTANT_XDATA_20: case INSTANT_XDATA_100: {
        int xdata = player->searchInt("XDATA")->_data;
        player->searchInt("XDATA")->setData(xdata + up);
        break;
    }
    default:
        break;
    case INSTANT_STRENGTH_1: case INSTANT_STRENGTH_2: case INSTANT_DEFENSE_1: case INSTANT_DEFENSE_2:
    case INSTANT_MAX_HP_1: case INSTANT_MAX_HP_2: case INSTANT_MAX_MP_1: case INSTANT_MAX_MP_2:
    case INSTANT_WISDOM_1: case INSTANT_WISDOM_2: case INSTANT_SPIRIT_1: case INSTANT_SPIRIT_2:
    case INSTANT_SPEED_1: case INSTANT_SPEED_2: case INSTANT_FIRE_1: case INSTANT_FIRE_2:
    case INSTANT_ICE_1: case INSTANT_ICE_2: case INSTANT_THUNDER_1: case INSTANT_THUNDER_2:
    case INSTANT_DARK_1: case INSTANT_DARK_2: {
        counter = UPCNT_HP;
        switch (recNo) {
        case INSTANT_STRENGTH_1: case INSTANT_STRENGTH_2: counter = UPCNT_ATTRIBUTES + ATTRIBUTE_TSUYOSA; break;
        case INSTANT_DEFENSE_1: case INSTANT_DEFENSE_2: counter = UPCNT_ATTRIBUTES + ATTRIBUTE_MAMORI; break;
        /* A bug of the original: the two plugs for MP announce more MP (SQ_MMPUP) and are counted as HP. */
        case INSTANT_MAX_HP_1: case INSTANT_MAX_HP_2: case INSTANT_MAX_MP_1: case INSTANT_MAX_MP_2: counter = UPCNT_HP; break;
        case INSTANT_WISDOM_1: case INSTANT_WISDOM_2: counter = UPCNT_ATTRIBUTES + ATTRIBUTE_KASHIKOSA; break;
        case INSTANT_SPIRIT_1: case INSTANT_SPIRIT_2: counter = UPCNT_ATTRIBUTES + ATTRIBUTE_SEISHIN; break;
        case INSTANT_SPEED_1: case INSTANT_SPEED_2: counter = UPCNT_ATTRIBUTES + ATTRIBUTE_SUBAYASA; break;
        case INSTANT_FIRE_1: case INSTANT_FIRE_2: counter = UPCNT_FIRE; break;
        case INSTANT_ICE_1: case INSTANT_ICE_2: counter = UPCNT_ICE; break;
        case INSTANT_THUNDER_1: case INSTANT_THUNDER_2: counter = UPCNT_THUNDER; break;
        case INSTANT_DARK_1: case INSTANT_DARK_2: counter = UPCNT_DARK; break;
        }
        beDataObjIntList *upcnt = player->searchIntList("UPCNT");
        int current = upcnt->_data->get(counter);
        count = current + up;
        player->searchIntList("UPCNT")->_data->set(counter, count);
        messenger->selectGroup("GAMERAM");
        messenger->appendInt(playerNo);
        messenger->dispatchSelected("RECALCPLAYER");
        return true;
    }
    }
    return false;
}

beDataBase *beNDMWItemImportant::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "impItem");
}

void beNDMWItemImportant::set(int recNo) {
    _recNo = recNo;
    _kindNo = ITEM_KIND_IMPORTANT;
}

beDataBase *beNDMWItemWaza::getDataBase(beBaseInfoManager *manager) {
    return requestDataBase(manager, "pcTech");
}

void beNDMWItemWaza::set(int recNo, int baseNo) {
    _recNo = recNo;
    _baseNo = baseNo;
    _kindNo = ITEM_KIND_WAZA;
    _isEquip = false;
}
}
}
