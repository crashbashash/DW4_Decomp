#include "dw4/support/reflected.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/be.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include <string.h>


/* The _kindNo each beNDMWItem* class stamps on its items. */
enum ItemKind {
    ITEM_KIND_WEAPON = 0,
    ITEM_KIND_BLUE_ARMOR = 1,
    ITEM_KIND_YELLOW_ARMOR = 2,
    ITEM_KIND_ABILITY_CHIP = 3,
    ITEM_KIND_DISK = 4,
    ITEM_KIND_INSTANT = 5,
    ITEM_KIND_IMPORTANT = 6,
    ITEM_KIND_WAZA = 9
};

/* Inventory word shared by every beNDMWItem* class: bits 0-9 record number, bit 10 equipped flag,
 * bits 12-15 kind. Weapons and blue armor add the pocket in bits 16-19, every armor and weapon the
 * revision in bits 20-30, and a disk its stack count in bits 16-19. */
#define ITEM_REC_NO_MASK 0x3FF
#define ITEM_EQUIPPED_BIT 0x400
#define ITEM_KIND_SHIFT 12
#define ITEM_KIND_MASK 0xF
#define ITEM_POCKET_SHIFT 16
#define ITEM_POCKET_MASK 0xF
#define ITEM_REVISION_SHIFT 20
#define ITEM_REVISION_MASK 0x7FF
#define ITEM_DISK_COUNT_SHIFT 16
#define ITEM_DISK_COUNT_MASK 0xF




static inline igRandomNumber *systemRandom(beSystem *system) {
    return system->_random;
}


namespace Gap {
namespace Bec {

/* Send "DATABASE <name>" / "GETDATABASE" to the status messenger and return the database object it
 * answers with. */
beDataBase *beNDMWItemBase::requestDataBase(beNDMWStatus *status, const char *name) {
    beMessenger *messenger = status->_messenger;
    messenger->sendNamed("DATABASE", name, 0, "GETDATABASE");
    return (beDataBase *)messenger->getObject(0);
}

int beNDMWItemBase::getRecordInt(beBaseInfoManager *status, const char *key) {
    return getDataBase((beNDMWStatus *)status)->getRecordInt(_recNo, key);
}

bool beNDMWItemBase::getRecordBool(beBaseInfoManager *status, const char *key) {
    return getDataBase((beNDMWStatus *)status)->getRecordBool(_recNo, key);
}

char *beNDMWItemBase::getRecordString(beBaseInfoManager *status, const char *key) {
    return getDataBase((beNDMWStatus *)status)->getRecordString(_recNo, key);
}

/* Text colour of an item name: grey for chips, disks, consumables and key items and for the three
 * blank equipment records, otherwise by revision from cyan (1-30) through green, yellow and orange
 * to magenta (1000 and above). */
void beNDMWItemBase::getRevisionColor(igVec3f *out, beNDMWItemBase *item) {
    igVec3f color(0.9f, 0.9f, 0.9f);
    int kind = item->_kindNo;

    if (kind == ITEM_KIND_ABILITY_CHIP || kind == ITEM_KIND_DISK || kind == ITEM_KIND_INSTANT ||
        kind == ITEM_KIND_IMPORTANT) {
        *out = color;
        return;
    }
    if ((kind == ITEM_KIND_WEAPON && item->_recNo == 276) ||
        (kind == ITEM_KIND_BLUE_ARMOR && item->_recNo == 31) ||
        (kind == ITEM_KIND_YELLOW_ARMOR && item->_recNo == 44)) {
        *out = color;
        return;
    }
    {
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
    }
    *out = color;
}

/* Shop price of a revised item: the record's HANBAI (sale) or KAITORI (buy-back) value, plus 100
 * or 25 per revision point, plus a pocket bonus for weapons and blue armor. */
int beNDMWItemRevisionPocketBase::getPrice(beNDMWStatus *status, const char *priceKey) {
    int price;

    if (strcmp(priceKey, "HANBAI") == 0) {
        price = getRecordInt(status, "HANBAI");
        if (_kindNo == ITEM_KIND_YELLOW_ARMOR) {
            price += _revision * 100;
        } else if (_kindNo == ITEM_KIND_WEAPON || _kindNo == ITEM_KIND_BLUE_ARMOR) {
            price += _revision * 100;
            int pocketBonus[6] = {0, 500, 1500, 6000, 12000, 24000};
            price += pocketBonus[_pocket];
        }
    } else {
        price = getRecordInt(status, "KAITORI");
        if (_kindNo == ITEM_KIND_YELLOW_ARMOR) {
            price += _revision * 25;
        } else if (_kindNo == ITEM_KIND_WEAPON || _kindNo == ITEM_KIND_BLUE_ARMOR) {
            price += _revision * 25;
            int pocketBonus[6] = {0, 250, 750, 3000, 6000, 12000};
            price += pocketBonus[_pocket];
        }
    }
    return price;
}

/* Index of the first item in `items` whose record number is `recNo`, or -1. */
int beNDMWItemBase::indexOfRecNo(igObjectList *items, int recNo) {
    int i;
    beNDMWItemBase **item;
    int count = items->_count;

    i = 0;
    if (0 < count) {
        item = (beNDMWItemBase **)items->_data;
        do {
            if (recNo == (*item)->_recNo) return i;
            i++;
            item++;
        } while (i < count);
    }
    return -1;
}

/* One draw in 6000 gives revision level + 1; the first half of the range gives a random 1..level
 * less a tenth of the first draw, floored at 0; the rest give 0. */
void beNDMWItemRevisionBase::rollRevision(beNDMWStatus *status, unsigned int level) {
    int roll = (systemRandom(status->_system)->getNumber() % 6000U) + 1;
    int bonus = (systemRandom(status->_system)->getNumber() % level) + 1;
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

/* A draw out of 620, shifted down by the level, picks 0 to 5 pockets: each extra pocket halves
 * the odds. */
void beNDMWItemRevisionPocketBase::rollPocket(beNDMWStatus *status, int level) {
    int roll = (systemRandom(status->_system)->getNumber() % 620U) + 1 - ((level / 10 + 10) / 10);
    int pocket = 1;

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

beDataBase *beNDMWItemWeapon::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "weapon");
}

void beNDMWItemWeapon::set(int recNo, int pocket, int revision) {
    _kindNo = ITEM_KIND_WEAPON;
    _recNo = recNo;
    _isEquip = 0;
    _pocket = pocket;
    _revision = revision;
}

void beNDMWItemWeapon::setRandom(int recNo, beNDMWStatus *status, int level) {
    rollPocket(status, level);
    rollRevision(status, level);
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
    _kindNo = (packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
    _pocket = (packed >> ITEM_POCKET_SHIFT) & ITEM_POCKET_MASK;
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemBlueArmor::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "armor1");
}

void beNDMWItemBlueArmor::set(int recNo, int pocket, int revision) {
    _kindNo = ITEM_KIND_BLUE_ARMOR;
    _recNo = recNo;
    _isEquip = 0;
    _pocket = pocket;
    _revision = revision;
}

void beNDMWItemBlueArmor::setRandom(int recNo, beNDMWStatus *status, int level) {
    rollPocket(status, level);
    rollRevision(status, level);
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
    _kindNo = (packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
    _pocket = (packed >> ITEM_POCKET_SHIFT) & ITEM_POCKET_MASK;
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemYellowArmor::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "armor2");
}

void beNDMWItemYellowArmor::set(int recNo, int revision) {
    _kindNo = ITEM_KIND_YELLOW_ARMOR;
    _recNo = recNo;
    _isEquip = 0;
    _revision = revision;
}

void beNDMWItemYellowArmor::setRandom(int recNo, beNDMWStatus *status, int level) {
    rollRevision(status, level);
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
    _kindNo = (packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
    _revision = (packed >> ITEM_REVISION_SHIFT) & ITEM_REVISION_MASK;
}

beDataBase *beNDMWItemAbilityChip::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "abChip");
}

void beNDMWItemAbilityChip::set(int recNo) {
    _kindNo = ITEM_KIND_ABILITY_CHIP;
    _recNo = recNo;
    _isEquip = 0;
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
    _kindNo = (packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
}

beDataBase *beNDMWItemDisk::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "conItem");
}

void beNDMWItemDisk::set(int recNo) {
    _kindNo = ITEM_KIND_DISK;
    _recNo = recNo;
    _isEquip = 0;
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
    _kindNo = (packed >> ITEM_KIND_SHIFT) & ITEM_KIND_MASK;
    _kazu = (packed >> ITEM_DISK_COUNT_SHIFT) & ITEM_DISK_COUNT_MASK;
}

/* Uses a disk on player `playerNo`. Records 0-2 restore HP, 3-5 MP and 9 both, by the record's HP
 * and MP values; 6 may clear the player's poison timer, 7 sends the player's fight calculation a
 * -50 magic effect and 8 runs the gate disc script, the only use that returns 1. */
bool beNDMWItemDisk::use(beNDMWGameRam *gameRam, int playerNo) {
    int recNo = _recNo;

    switch (recNo) {
    case 9: {
        beNDMWGameRam *ram = (beNDMWGameRam *)((igInsightCore *)gameRam->_insight)->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeHp(playerNo, getRecordInt((beNDMWStatus *)gameRam, "HP"), -1);
        ram->changeMp(playerNo, getRecordInt((beNDMWStatus *)gameRam, "MP"));
        return 0;
    }
    }
    switch (recNo) {
    case 0: case 1: case 2: {
        int hp = getRecordInt((beNDMWStatus *)gameRam, "HP");
        beNDMWGameRam *ram = (beNDMWGameRam *)((igInsightCore *)gameRam->_insight)->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeHp(playerNo, hp, -1);
        return 0;
    }
    }
    switch (recNo) {
    case 3: case 4: case 5: {
        int mp = getRecordInt((beNDMWStatus *)gameRam, "MP");
        beNDMWGameRam *ram = (beNDMWGameRam *)((igInsightCore *)gameRam->_insight)->getManagerByType(beNDMWGameRam::getClassMeta());
        ram->changeMp(playerNo, mp);
        return 0;
    }
    }
    switch (recNo) {
    case 6: {
        beMessenger *messenger = (beMessenger *)gameRam->_messenger;
        messenger->sendNamed("PLAYER", 0, playerNo, "GETPEBASEWORK");
        void *model = messenger->getObject(0);
        beNDMWMdlPEBaseInfoWork *work = (beNDMWMdlPEBaseInfoWork *)messenger->getObject(1);
        if (work->isPoisoned()) {
            int endurance = work->_poisonEndurance;
            if ((8 - endurance) >= (int)(systemRandom((beSystem *)gameRam->_system)->getNumber() % 10U)) {
                work->curePoison((beBaseInfoRam *)model);
            }
        }
        return 0;
    }
    case 7: {
        beMessenger *messenger = (beMessenger *)gameRam->_messenger;
        messenger->selectGroup("GAMERAM");
        messenger->appendString("P2PKOUKAMAGIC");
        messenger->appendInt(playerNo);
        messenger->appendInt(playerNo);
        messenger->appendInt(-50);
        messenger->dispatchSelected("FIGHTCALC");
        return 0;
    }
    case 8: {
        igObject *lua = ((igInsightCore *)gameRam->_insight)->getManagerByType(beLua::getClassMeta());
        SYSsetGateStage("Player", playerNo);
        ((beLua *)lua)->runNamedChunk("gatedisc.lua", 0);
        return 1;
    }
    }
    return 0;
}

beDataBase *beNDMWItemInstant::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "insItem");
}

void beNDMWItemInstant::set(int recNo) {
    _recNo = recNo;
    _kindNo = ITEM_KIND_INSTANT;
}

/* Uses a consumable on player `playerNo`, by the record's UP value. Record 0 pays bits: a random
 * amount from a band set by the first player's level, raised by its BITRITSU percentage, kept in
 * _value. Records 1-3 add to the player's "XDATA"; 4-25 add to one UPCNT counter and recalculate the
 * player, the only use that returns 1. */
bool beNDMWItemInstant::use(beNDMWGameRam *gameRam, int playerNo) {
    unsigned int recNo;
    int leader;
    int level;
    int low;
    int rate;
    int amount;
    igDataList *counters;
    int high;
    beMessenger *messenger;
    int common;
    int bits;
    int player;
    int up;
    beDataObjInt *field;
    beDataObjIntList *upcnt;
    int counter;
    int roll;
    int count;

    messenger = (beMessenger *)gameRam->_messenger;
    messenger->selectGroup("GAMERAM");
    messenger->appendInt(playerNo);
    messenger->dispatchSelected("GETPLAYER");
    player = (int)messenger->getObject(0);
    up = getRecordInt((beNDMWStatus *)gameRam, "UP");
    recNo = _recNo;
    switch (recNo) {
    case 0: {
        messenger->sendGroup("GAMERAM", "GETPLAYER1");
        leader = (int)messenger->getObject(0);
        level = ((beDataObjList *)leader)->searchInt("LEVEL")->_data;
        rate = ((beDataObjList *)leader)->searchInt("BITRITSU")->_data;
        messenger->sendGroup("GAMERAM", "GETCOMMON");
        common = (int)messenger->getObject(0);
        bits = ((beDataObjList *)player)->searchInt("BIT")->_data;
        ((beDataObjList *)common)->searchInt("DIFFICULTY");
        if (level < 19) { low = 10; high = 55; }
        else if (level < 39) { low = 55; high = 100; }
        else if (level < 60) { low = 87; high = 195; }
        else if (level < 94) { low = 162; high = 350; }
        else if (level < 108) { low = 232; high = 520; }
        else if (level < 144) { low = 340; high = 700; }
        else if (level < 203) { low = 446; high = 860; }
        else { low = 566; high = 1160; }
        {
            unsigned int draw = systemRandom((beSystem *)gameRam->_system)->getNumber() % (unsigned int)(high - low);
            roll = draw + low;
        }
        amount = roll * (rate + 100) / 100;
        field = ((beDataObjList *)player)->searchInt("BIT");
        field->_data = bits + amount;
        _value = amount;
        break;
    }
    case 1: case 2: case 3: {
        int xdata = ((beDataObjList *)player)->searchInt("XDATA")->_data;
        field = ((beDataObjList *)player)->searchInt("XDATA");
        field->_data = xdata + up;
        break;
    }
    default:
        break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: {
        counter = 0;
        switch (recNo - 4) {
        case 0: case 1: counter = 2; break;
        case 2: case 3: counter = 3; break;
        case 4: case 5: case 6: case 7: counter = 0; break;
        case 8: case 9: counter = 4; break;
        case 10: case 11: counter = 5; break;
        case 12: case 13: counter = 6; break;
        case 14: case 15: counter = 7; break;
        case 16: case 17: counter = 8; break;
        case 18: case 19: counter = 9; break;
        case 20: case 21: counter = 10; break;
        }
        upcnt = ((beDataObjList *)player)->searchIntList("UPCNT");
        {
            int current = ((int *)((igDataList *)upcnt->_data)->_data)[counter];
            count = current + up;
        }
        counters = (igDataList *)((beDataObjList *)player)->searchIntList("UPCNT")->_data;
        if (counters->_count != 0 && counter >= 0 && counter < counters->_count) {
            ((int *)counters->_data)[counter] = count;
        }
        messenger->selectGroup("GAMERAM");
        messenger->appendInt(playerNo);
        messenger->dispatchSelected("RECALCPLAYER");
        return 1;
    }
    }
    return 0;
}

beDataBase *beNDMWItemImportant::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "impItem");
}

void beNDMWItemImportant::set(int recNo) {
    _recNo = recNo;
    _kindNo = ITEM_KIND_IMPORTANT;
}

beDataBase *beNDMWItemWaza::getDataBase(beNDMWStatus *status) {
    return requestDataBase(status, "pcTech");
}

void beNDMWItemWaza::set(int recNo, int baseNo) {
    _recNo = recNo;
    _baseNo = baseNo;
    _kindNo = ITEM_KIND_WAZA;
    _isEquip = 0;
}
}
}
