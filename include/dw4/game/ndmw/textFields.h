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

/* The fields beside the window's own: the title over every window, and the shops'. */
#define FIELD_PLAYER_NAME "STWINFONT02"      /* whose status it is */
#define FIELD_LEVEL_AND_FORM "STWINFONT04"   /* his level, and the name of his form */
#define FIELD_PARAMETERS "STWINFONT06"       /* every value of the status; for the cells see beNDMWStatus.cpp */
#define FIELD_LIST_PRICES "STWINFONT17"      /* a list's prices */
#define FIELD_STAT_PRICES "STWINFONT19"      /* what the next point of each stat costs in XDATA */
#define FIELD_FORM_NAMES "STWINFONT20"       /* the lab's list of forms */
#define FIELD_FORM_LEVELS "STWINFONT21"      /* the level each of them has */
#define FIELD_FORM_STATS "STWINFONT22"       /* the names and values of the form under the mark */
#define FIELD_FORM_LEVEL_LABELS "STWINFONT43" /* the word before those levels */
#define FIELD_FORM_PAGE "STWINFONT31"        /* the page of that list, and how many there are */
#define FIELD_AMOUNT_DIGITS "STWINFONT25"    /* the bank's amounts, a digit in each cell: font000 on, font010 on, font020 on */
#define FIELD_SHOP_PAGE "STWINFONT30"        /* the page of a list, and how many there are; for disks to sell, the number (font010) and the sum (font021) */
#define FIELD_BUY_AMOUNT "STWINFONT32"       /* how many disks to buy (font010), and the sum (font021) */
#define FIELD_ALBUM_PAGE "STWINFONT33"       /* the page of the card album, and how many there are */
#define FIELD_ALBUM_KEYS "STWINFONT34"       /* the buttons of the card album */
#define FIELD_XDATA_HEADING "STWINFONT35"    /* the heading over the prices in XDATA */
#define FIELD_AMOUNT_TITLES "STWINFONT36"    /* the names of the bank's amounts */
#define FIELD_LAB_TITLES "STWINFONT37"       /* the titles of the lab's two windows */
#define FIELD_UPGRADE "STWINFONT41"          /* what an upgrade raises (font011) and the XDATA left (font012), with their names */
#define FIELD_TALK "TALKFONT01"              /* the talk window's lines */
#define FIELD_TALK_FORMS "TALKFONT04"        /* the names of the forms beside the players' there */

/* Where a cursor or window stands over the status window's parts. */
#define AT_MAIN_MENU -83.0f, 209.0f, 0.0f   /* the main menu */
#define AT_SUB_MENU -83.0f, 172.0f, 0.0f    /* the menu of a page */
#define AT_SLOTS -83.0f, 148.0f, 0.0f       /* the first equipment slot */
#define AT_POCKETS -83.0f, 55.0f, 0.0f      /* the first pocket of the weapon or armor */
#define AT_FORMS_LEFT -146.0f, 65.0f, 0.0f  /* the arrows beside the list of forms */
#define AT_FORMS_RIGHT 127.0f, 65.0f, 0.0f
#define AT_FACE -410.0f, 240.0f, 0.0f       /* the Digimon's face in the status window */
#define AT_LIST -121.0f, 128.0f, 0.0f       /* the first row of a list */
#define AT_RECEIVERS -121.0f, 109.0f, 0.0f  /* the first of the players something can be given to */
#define AT_ACTIONS 115.0f, 145.0f, 0.0f     /* the action menu beside a list */

#endif
