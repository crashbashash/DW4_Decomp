#ifndef DW4_GAME_NDMW_ITEMKIND_H
#define DW4_GAME_NDMW_ITEMKIND_H

/* beNDMWItemBase::_kindNo: which of the beNDMWItem* classes an item is. */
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

/* Where a packed item, the one word it takes in a save, has its kind. */
enum { ITEM_KIND_SHIFT = 12, ITEM_KIND_MASK = 0xF };

/* The records of the items named "??????" until they are appraised, one for each kind of equipment. */
enum UnidentifiedItem { UNIDENTIFIED_WEAPON = 276, UNIDENTIFIED_BLUE_ARMOR = 31, UNIDENTIFIED_YELLOW_ARMOR = 44 };

/* The records of the disks. The last two have no use of their own. */
enum DiskRecord {
    DISK_HP_1, DISK_HP_2, DISK_HP_3, DISK_MP_1, DISK_MP_2, DISK_MP_3, DISK_CURE, DISK_RAISE, DISK_GATE, DISK_RECOVERY, DISK_B_PACK,
    DISK_KEY_CHAIN
};

/* The records of what works at once when it is picked up. Of each plug, which raises a value for good, there are two. */
enum InstantRecord {
    INSTANT_BITS, INSTANT_XDATA_5, INSTANT_XDATA_20, INSTANT_XDATA_100, INSTANT_STRENGTH_1, INSTANT_STRENGTH_2, INSTANT_DEFENSE_1,
    INSTANT_DEFENSE_2, INSTANT_MAX_HP_1, INSTANT_MAX_HP_2, INSTANT_MAX_MP_1, INSTANT_MAX_MP_2, INSTANT_WISDOM_1, INSTANT_WISDOM_2,
    INSTANT_SPIRIT_1, INSTANT_SPIRIT_2, INSTANT_SPEED_1, INSTANT_SPEED_2, INSTANT_FIRE_1, INSTANT_FIRE_2, INSTANT_ICE_1, INSTANT_ICE_2,
    INSTANT_THUNDER_1, INSTANT_THUNDER_2, INSTANT_DARK_1, INSTANT_DARK_2
};

#endif
