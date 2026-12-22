#ifndef DW4_GAME_NDMW_TEXTFIELDS_H
#define DW4_GAME_NDMW_TEXTFIELDS_H

/* The text fields of the status window. TEXTCTL addresses a text by its field and its cell: the cells "font000", "font001" and so on are mostly
 * the field's rows, "font100" and so on a second column. Which text stands where is known from the scripts that fill the fields. */
#define FIELD_MAIN_MENU "STWINFONT08"        /* the main menu's rows */
#define FIELD_SUB_MENU "STWINFONT09"         /* the rows of the menu under it */
#define FIELD_EQUIPMENT_TITLE "STWINFONT10"  /* the titles over the slots and the pockets */
#define FIELD_EQUIPMENT "STWINFONT11"        /* the devices in the slots, and in the cells from font100 on the chips in the pockets */
#define FIELD_PAGE_TITLE "STWINFONT12"       /* a page's title */
#define FIELD_LIST_TITLE "STWINFONT13"       /* a list's title */
#define FIELD_LIST_NAMES "STWINFONT14"       /* a list's names */
#define FIELD_LIST_COUNTS "STWINFONT15"      /* how many of each disk */
#define FIELD_LIST_REST "STWINFONT16"        /* the right column of the device list, always blank */
#define FIELD_LIST_LEVELS "STWINFONT18"      /* the level of a form or a skill */
#define FIELD_DEVICE_PAGE "STWINFONT23"      /* the page of a device or key folder, and how many there are */
#define FIELD_TECHNIQUE_PAGE "STWINFONT24"   /* the same for the techniques */
#define FIELD_ACTION_MENU "STWINFONT26"      /* the actions beside a list: break, sort, give */
#define FIELD_BITS_HELD "STWINFONT27"        /* the bits of the giver and of each receiver */
#define FIELD_BITS_TO_GIVE "STWINFONT28"     /* the digits of the bits to give */
#define FIELD_MESSAGE "STWINFONT29"          /* the line at the bottom: a description, a question and its answers (cells font000 to font002) or the keys (font100) */
#define FIELD_GIVE_COUNTS "STWINFONT38"      /* disks held, and disks to give */
#define FIELD_GIVE_TITLE "STWINFONT39"       /* the title of a give window */
#define FIELD_BANK_PAGE "STWINFONT40"        /* the page of the bank's devices, and how many there are */
#define FIELD_LEVEL_LABEL "STWINFONT42"      /* the word before a level */

/* Where a cursor or window stands over the status window's parts. */
#define AT_LIST -121.0f, 128.0f, 0.0f       /* the first row of a list */
#define AT_RECEIVERS -121.0f, 109.0f, 0.0f  /* the first of the players something can be given to */
#define AT_ACTIONS 115.0f, 145.0f, 0.0f     /* the action menu beside a list */

#endif
