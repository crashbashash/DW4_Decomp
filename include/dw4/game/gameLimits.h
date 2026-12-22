#ifndef DW4_GAME_GAMELIMITS_H
#define DW4_GAME_GAMELIMITS_H

/* How many there are, and how far the game lets a value rise. */
enum {
    MAX_PLAYERS = 4,
    SPECIES_COUNT = 16,
    SKILL_COUNT = 9,
    TECHNIQUE_COUNT = 6,
    DISK_COUNT = 12,
    WEAPON_SLOTS = 3, /* weapons in hand */
    MAX_LEVEL = 999,
    MAX_POINTS = 99999, /* HP and MP */
    MAX_ATTRIBUTE = 9999,
    MAX_DAMAGE = 99999,
    MAX_BIT = 9999999,
    MAX_DEVICES = 36, /* in a device folder */
    MAX_DISKS = 9,    /* of one sort */
    BANK_DEVICE_CAPACITY = 96,
    POWER_SOCKET_COUNT = 3,
    POCKET_COUNT = 5, /* for chips, on the weapons together and on the blue armour */
    CARD_COUNT = 50,
    KEY_ITEM_COUNT = 12,
    STORY_FLAG_COUNT = 1024,
    STORY_COUNTER_COUNT = 16,
    NAME_LENGTH = 8, /* letters of a player's name */
    SAVE_AREAS = 4   /* on a memory card, one Digimon in each */
};

#endif
