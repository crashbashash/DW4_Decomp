#ifndef DW4_GAME_NDMW_STATUSMESSAGES_H
#define DW4_GAME_NDMW_STATUSMESSAGES_H

/* The numbers of txt_status.lua: each fills the text cells of one message, menu or title of the status menus. The comments give the American texts. */
namespace Gap {
namespace Bec {

enum StatusMessage {
    STATUS_MSG_KEY_HELP = 0,           /* * Select / * Confirm / * Cancel */
    STATUS_MSG_STAT_NAMES = 3,         /* Strength / Defense / Wisdom / Spirit / Speed / *Resist / *Resist / ... */
    STATUS_MSG_MAIN_MENU = 15,         /* Equipment / Folder / Techniques */
    /* Equipment */
    STATUS_MSG_EQUIPMENT_TITLE = 30,   /* Equipment */
    STATUS_MSG_EQUIPMENT_MENU = 31,    /* Weapon Slot / Armor Slot / Sub Slot / Select the slot to change Item. */
    STATUS_MSG_ABOUT_SLOT = 35,        /* Slot for * Weapon Units.; + slot (weapon, armor, sub) */
    STATUS_MSG_WEAPON_SLOTS_TITLE = 38, /* Weapon Slot / Mods */
    STATUS_MSG_ARMOR_SLOTS_TITLE = 40, /* Armor Slot / Mods */
    STATUS_MSG_SUB_SLOTS_TITLE = 42,   /* Sub Slot */
    STATUS_MSG_SELECT_ITEM = 43,       /* Select an Item. */
    STATUS_MSG_WEAPON_SLOT_MENU = 46,  /* Equip Weapon Unit. / Edit Slot / Remove Equipment / Select option. */
    STATUS_MSG_ARMOR_SLOT_MENU = 120,  /* Equip Armor Board / Edit Slot / Remove Equipment / Select option. */
    STATUS_MSG_WEAPON_EXCHANGE_MENU = 124, /* Exchange Weapon Unit. / Edit Slot / Select option. */
    STATUS_MSG_POCKET_MENU = 127,      /* Equip Ability Chip / Remove Ability Chip / Select option. */
    STATUS_MSG_CANNOT_EQUIP = 130,     /* This Item cannot be equipped. */
    STATUS_MSG_SELECT_SOCKET = 136,    /* Select the socket. */
    STATUS_MSG_SELECT_SLOT = 137,      /* Select the slot. */
    STATUS_MSG_SELECT_MOD = 138,       /* Select the mod. */
    STATUS_MSG_SELECT_ITEM_TO_EQUIP = 139, /* Select Item to equip. */
    /* Folders: sorting, giving and breaking what they hold */
    STATUS_MSG_FOLDER_TITLE = 60,      /* Folder */
    STATUS_MSG_FOLDER_MENU = 61,       /* Device Folder / Key Folder / Disk Folder / BITS Folder / Select the ... */
    STATUS_MSG_SORT_OR_GIVE = 65,      /* Sort / Give */
    STATUS_MSG_BREAK_SORT_OR_GIVE = 67, /* Break / Sort / Give */
    STATUS_MSG_DEVICE_FOLDER_TITLE = 70, /* Device Folder */
    STATUS_MSG_KEY_FOLDER_TITLE = 71,  /* Key Folder */
    STATUS_MSG_DISK_FOLDER_TITLE = 72, /* Disk Folder */
    STATUS_MSG_GIVE_TO = 73,           /* Give to? */
    STATUS_MSG_GIVE_DISKS = 74,        /* Give to? / How many? */
    STATUS_MSG_GIVE_BIT = 76,          /* Give to? / How much? */
    STATUS_MSG_ASK_BREAK = 78,         /* Break Item? */
    STATUS_MSG_BREAK_CHOICE = 79,      /* Yes break this Item. / No change Item. */
    STATUS_MSG_ABOUT_FOLDER = 81,      /* Folder for Weapon Units, * Armor Boards, * Armor Boards and Ability Chips.; + folder (devices, keys, disks, BITS) */
    STATUS_MSG_NOBODY_FOR_BIT = 88,    /* No Digimon to give BITS to */
    STATUS_MSG_CONFIRM_GIVE_ITEM = 131, /* Give this Item. */
    STATUS_MSG_CONFIRM_GIVE_DISK = 132, /* Give this disk . */
    STATUS_MSG_CONFIRM_GIVE_BIT = 133, /* Give this amount. */
    STATUS_MSG_SCROLL_HELP = 135,      /* Scroll for Item information. */
    STATUS_MSG_NO_DISK = 141,          /* No disk */
    STATUS_MSG_NOBODY_FOR_DISK = 142,  /* No one to give disk to. */
    STATUS_MSG_RECEIVER_DISKS_FULL = 143, /* Receiver's disk folder is full. */
    STATUS_MSG_CANNOT_BREAK_EQUIPPED = 144, /* Equipped Item cannot be damaged. */
    STATUS_MSG_CANNOT_BREAK = 145,     /* This Item cannot be damaged. */
    STATUS_MSG_CANNOT_GIVE_EQUIPPED = 146, /* Equipped Item cannot be sent. */
    STATUS_MSG_CANNOT_GIVE = 147,      /* This Item cannot be sent. */
    STATUS_MSG_NOBODY_FOR_ITEM = 148,  /* No one to give Item to. */
    STATUS_MSG_RECEIVER_DEVICES_FULL = 149, /* Receiver's device folder is full. */
    /* Techniques */
    STATUS_MSG_TECHNIQUE_TITLE = 90,   /* Techniques */
    STATUS_MSG_TECHNIQUE_MENU = 91,    /* Digivolve Tech / Techniques / MP Tech. / Select the Tech to check. */
    STATUS_MSG_TECHNIQUE_LIST_TITLE = 95, /* Digivolve Tech; + list (digivolve, skill, MP) */
    STATUS_MSG_ABOUT_TECHNIQUES = 98,  /* Check the learned Digivolve Tech; + list */
    STATUS_MSG_SKILL_NAMES = 101,      /* Blunt / Slash / Stab / Bash / Shot / Crush / Blast / Heal / Force */
    STATUS_MSG_ABOUT_SKILL = 111       /* Skill required to use axe or maul Weapon Unit; + skill */
};

}
}

#endif
