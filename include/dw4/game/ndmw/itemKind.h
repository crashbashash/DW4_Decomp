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

/* The records of the items named "??????" until they are appraised, one for each kind of equipment. */
enum UnidentifiedItem { UNIDENTIFIED_WEAPON = 276, UNIDENTIFIED_BLUE_ARMOR = 31, UNIDENTIFIED_YELLOW_ARMOR = 44 };

#endif
