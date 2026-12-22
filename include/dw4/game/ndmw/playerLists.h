#ifndef DW4_GAME_NDMW_PLAYERLISTS_H
#define DW4_GAME_NDMW_PLAYERLISTS_H

/* The places of the int lists in a player's record. */

/* UPCNT and BASE_UPCNT: how far the X-Data Keeper raised a value. UPCNT_ATTRIBUTES is the first of the five Attributes. */
enum UpgradeCounter { UPCNT_HP, UPCNT_MP, UPCNT_ATTRIBUTES, UPCNT_FIRE = 7, UPCNT_ICE, UPCNT_THUNDER, UPCNT_DARK, UPCNT_COUNT };

/* The attributes, in the order of their columns and counters. */
enum Attribute { ATTRIBUTE_TSUYOSA, ATTRIBUTE_MAMORI, ATTRIBUTE_KASHIKOSA, ATTRIBUTE_SEISHIN, ATTRIBUTE_SUBAYASA };

/* UPDATA and DOWNDATA, and _upDataList and _downDataList of a player or enemy: what its statuses add and take off. */
enum UpData { UP_SUBAYASA, UP_CHIMEIRITSU, UP_MAHI, UP_KAIHIRITSU, UP_TSUYOSA, UP_MAMORI, UP_MHP, UP_FIRE, UP_ICE, UP_THUNDER, UP_DARK };
enum DownData { DOWN_SUBAYASA, DOWN_CHIMEIRITSU, DOWN_MAHI, DOWN_KAIHIRITSU, DOWN_TSUYOSA, DOWN_MAMORI, DOWN_DELAY };

/* ATTACKZOKUSEI, and the element of an attack. */
enum Element { ELEMENT_NONE = -1, ELEMENT_FIRE, ELEMENT_ICE, ELEMENT_THUNDER, ELEMENT_DARK, ELEMENT_POISON };

#endif
