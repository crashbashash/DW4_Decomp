#ifndef DW4_GAME_NDMW_SHOPMESSAGES_H
#define DW4_GAME_NDMW_SHOPMESSAGES_H

/* The numbers of txt_shop.lua: each fills the text cells of one message, menu or title of the shops. The comments give the American texts. */
namespace Gap {
namespace Bec {

enum ShopMessage {
    SHOP_MSG_TITLE_DEVICE_FOLDER = 1000, /* Device Folder */
    SHOP_MSG_TITLE_DISK_FOLDER = 1001, /* Disk Folder */
    /* X-Data: raising the Digimon's stats and its chips */
    SHOP_MSG_SERVICE_XDATA = 1100,     /* * Data Keeper */
    SHOP_MSG_XDATA_TITLES = 1101,      /* Parameter / * Data */
    SHOP_MSG_XDATA_STAT_NAMES = 1103,  /* Strength / Defense / Wisdom / Spirit / Speed / Max HP / Max MP */
    SHOP_MSG_CHIP_TITLES = 1110,       /* Adjustment chip. / * Data */
    SHOP_MSG_XDATA_MENU = 1150,        /* Raise Digimon parameter. / Raise Ability Chip parameter. / Return to ... */
    SHOP_MSG_XDATA_SELECT_STAT = 1153, /* Select the parameter you want to raise. */
    SHOP_MSG_XDATA_ABOUT_STAT = 1154,  /* Current attack power The higher this value, the more damage you will ...; and one more number for each following stat of XdataStat */
    SHOP_MSG_XDATA_TOO_LITTLE = 1161,  /* Insufficient * Data. Power cannot be raised. */
    SHOP_MSG_XDATA_STAT_AT_LIMIT = 1162, /* The parameter is already maxed. Power cannot be raised further. */
    SHOP_MSG_XDATA_RAISE_STAT = 1163,  /* Raise this parameter. / Choose another parameter. */
    SHOP_MSG_XDATA_RAISE_ANOTHER = 1165, /* Do you want to raise another parameter? */
    SHOP_MSG_XDATA_GO_ON = 1166,       /* Raise another parameter. / End raising parameter. */
    SHOP_MSG_CHIP_NONE = 1169,         /* No Ability Chip */
    SHOP_MSG_CHIP_AT_LIMIT = 1170,     /* This Ability Chip cannot be raised. */
    SHOP_MSG_CHIP_RAISE = 1171,        /* Raise this chip's parameter. / Choose another chip. */
    SHOP_MSG_XDATA_PRICE_STRENGTH = 11730, /* Parameter / Strength / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_DEFENSE = 11735, /* Parameter / Defense / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_WISDOM = 11740, /* Parameter / Wisdom / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_SPIRIT = 11745, /* Parameter / Spirit / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_SPEED = 11750, /* Parameter / Speed / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_MAX_HP = 11755, /* Parameter / Max HP / Remainder / * Data / OK? */
    SHOP_MSG_XDATA_PRICE_MAX_MP = 11760, /* Parameter / Max MP / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_STRENGTH = 11765, /* Strength / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_WISDOM = 11769, /* Wisdom / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_SPIRIT = 11773, /* Spirit / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_SPEED = 11777, /* Speed / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_RESIST_1 = 11781, /* *Resist / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_RESIST_2 = 11785, /* *Resist / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_RESIST_3 = 11789, /* *Resist / Remainder / * Data / OK? */
    SHOP_MSG_CHIP_PRICE_RESIST_4 = 11793, /* *Resist / Remainder / * Data / OK? */
    /* Digi-Lab: digivolving a Digimon and equipping the new one */
    SHOP_MSG_SERVICE_LAB = 1200,       /* Digi-Lab */
    SHOP_MSG_LAB_STAT_NAMES = 1202,    /* Max HP / Max MP / Strength / Defense / Wisdom / Spirit / Speed / Blunt ... */
    SHOP_MSG_LAB_TITLES = 1218,        /* Digivolve Tech / Spec */
    SHOP_MSG_LAB_WHICH_DIGIMON = 1250, /* Which Digimon do you want to adjust? */
    SHOP_MSG_LAB_SELECT_TECH = 1254,   /* Select digivolve technique. */
    SHOP_MSG_LAB_USE_TECH = 1255,      /* Use this digivolve technique. / Choose another technique. */
    SHOP_MSG_LAB_ITEMS_ARE_RESET = 1257, /* All Items of this Digimon will be reset. */
    SHOP_MSG_LAB_USE_TECH_OR_RETURN = 1258, /* Use this digivolve technique. / Return to the previous screen. */
    SHOP_MSG_LAB_REGISTERED = 1260,    /* This Digimon was registered as digivolve target. */
    SHOP_MSG_LAB_ASK_EQUIP = 1261,     /* Do you want to set equipment for this Digimon? */
    SHOP_MSG_LAB_EQUIP = 1262,         /* Set the equipment for this Digimon. / Do not set equipment for this ... */
    SHOP_MSG_LAB_ASK_CHANGE = 1267,    /* Change the Digimon using registered data. Set the Item using registered ... */
    SHOP_MSG_LAB_CHANGE = 1268,        /* Initiate Digimon Change! / Adjust again. */
    SHOP_MSG_LAB_EQUIP_IN_PANEL = 1272, /* Set the equipment for this Digimon. / Do not set equipment for this ... */
    SHOP_MSG_LAB_NOTHING_TO_CHANGE = 1275, /* There is no data requiring download. Return to Main Lobby. */
    SHOP_MSG_LAB_OTHER_DIGIMON = 2020, /* Select a different Digivolve Digimon. */
    SHOP_MSG_LAB_NO_ITEM_TO_EQUIP = 2021, /* No Item to equip on this Digimon. */
    SHOP_MSG_LAB_MENU_FOR_TEAM = 2030, /* Digivolve Digimon. / Exchange Weapon Unit. / Select Digimon. / Return ... */
    SHOP_MSG_LAB_MENU_FOR_ONE = 2034,  /* Digivolve Digimon. / Exchange Weapon Unit. / Return to Main Lobby. */
    /* Bank */
    SHOP_MSG_SERVICE_BANK = 1300,      /* Bank Keeper */
    SHOP_MSG_BANK_BIT_TITLES = 1301,   /* BITS Folder / BIT Bank */
    SHOP_MSG_TITLE_ITEM_BANK = 1303,   /* Item Bank */
    SHOP_MSG_BANK_MENU = 1350,         /* Put Item into storage. / Retrieve stored Item. / Return to Main Lobby. */
    SHOP_MSG_BANK_ITEM_OR_BIT = 1355,  /* Item / BITS */
    SHOP_MSG_BANK_SELECT_STORE = 1357, /* Select Item to store. */
    SHOP_MSG_BANK_FULL = 1358,         /* The bank is full. You can't deposit any more Item. */
    SHOP_MSG_BANK_STORE_AMOUNT = 1360, /* Amount to deposit. */
    SHOP_MSG_BANK_STORE_BIT = 1362,    /* Deposit into bank. */
    SHOP_MSG_BANK_SELECT_RETRIEVE = 1364, /* Select Item to retrieve. */
    SHOP_MSG_BANK_FOLDER_FULL = 1365,  /* The folder is full. You cannot retrieve any more Item. */
    SHOP_MSG_BANK_WITHDRAW_AMOUNT = 1367, /* Select the amount to withdraw. */
    SHOP_MSG_BANK_WITHDRAW_BIT = 1369, /* Withdraw amount from bank. */
    SHOP_MSG_BANK_EMPTY = 1374,        /* There are no stored Items. */
    SHOP_MSG_BANK_WITHDRAW_TITLES = 1375, /* BITS Folder / Withdraw BITS / BIT Bank */
    SHOP_MSG_BIT_FOLDER_TITLE = 1378,  /* BITS Folder */
    /* Appraisal */
    SHOP_MSG_SERVICE_APPRAISAL = 1400, /* Appraisal Keeper */
    SHOP_MSG_APPRAISAL_SELECT = 1450,  /* Select the Item to appraise. */
    SHOP_MSG_APPRAISAL_TOO_EXPENSIVE = 1451, /* Not enough BITS. Appraisal will be cancelled. Returns to Main Lobby. */
    SHOP_MSG_APPRAISAL_PRICE = 1452,   /* This Item will be appraised. Appraisal costs 300 BITS. OK? */
    SHOP_MSG_APPRAISAL_CONFIRM = 1453, /* Appraise this Item. / Appraise another Item. */
    /* Disk shop; the other shops use its selling texts too */
    SHOP_MSG_SERVICE_DISK = 1500,      /* Disk Shop */
    SHOP_MSG_TITLE_DISK_SHOP = 1501,   /* Disk Shop */
    SHOP_MSG_DISK_HOW_MANY = 1502,     /* How many? */
    SHOP_MSG_SELL_HOW_MANY = 1505,     /* How many? */
    SHOP_MSG_DISK_MENU = 1550,         /* Buy disk / Sell Item in inventory / Return to Main Lobby. */
    SHOP_MSG_DISK_SELECT = 1553,       /* Select the disk to buy. */
    SHOP_MSG_DISK_ASK_BUY = 1555,      /* Do you want to buy this disk? */
    SHOP_MSG_DISK_BUY = 1556,          /* Buy this disk. / Choose another disk. */
    SHOP_MSG_ASK_SELL = 1561,          /* Do you want to sell this Item? */
    SHOP_MSG_SELL = 1562,              /* Sell this Item. / Choose another Item. */
    SHOP_MSG_TOO_EXPENSIVE = 1570,     /* Not enough BITS. */
    SHOP_MSG_DISK_FOLDER_FULL = 1571,  /* The disk folder if full. */
    SHOP_MSG_SELECT_AMOUNT = 1572,     /* Determine the number of disks. */
    SHOP_MSG_WHICH_FOLDER = 1573,      /* Which disk do you want to open? / Device Folder / Disk Folder */
    SHOP_MSG_FOLDER_EMPTY = 1576,      /* The folder contains no Item. Return to the menu. */
    /* Weapon, armor and chip shops */
    SHOP_MSG_SERVICE_WPU = 1600,       /* Weapon Shop */
    SHOP_MSG_TITLE_WEAPON_SHOP = 1601, /* Weapon Shop */
    SHOP_MSG_WEAPON_MENU = 1650,       /* Buy Weapon Unit. / Sell Item in inventory / Return to Main Lobby. */
    SHOP_MSG_WEAPON_SELECT = 1653,     /* Select Weapon Unit to buy. */
    SHOP_MSG_SELL_SELECT = 1654,       /* Select the disk to sell. */
    SHOP_MSG_WEAPON_ASK_BUY = 1655,    /* Do you want to buy this weapon? */
    SHOP_MSG_WEAPON_BUY = 1656,        /* Buy this Weapon Unit. / Choose another Weapon Unit. */
    SHOP_MSG_DEVICE_FOLDER_FULL = 1670, /* The device folder is full. */
    SHOP_MSG_SERVICE_APU = 1700,       /* Armor Shop */
    SHOP_MSG_TITLE_ARMOR_SHOP = 1701,  /* Armor Shop */
    SHOP_MSG_ARMOR_MENU = 1750,        /* Buy Armor Board. / Sell Item in inventory / Return to Main Lobby. */
    SHOP_MSG_ARMOR_SELECT = 1753,      /* Select Armor Board to buy. */
    SHOP_MSG_ARMOR_ASK_BUY = 1755,     /* Do you want to buy this Armor Board? */
    SHOP_MSG_ARMOR_BUY = 1756,         /* Buy this Armor Board. / Pick another Armor Board. */
    SHOP_MSG_SERVICE_CHIP = 1800,      /* Chip Shop */
    SHOP_MSG_TITLE_CHIP_SHOP = 1801,   /* Chip Shop */
    SHOP_MSG_CHIP_MENU = 1850,         /* Buy chip. / Sell Item in inventory / Return to Main Lobby. */
    SHOP_MSG_CHIP_SELECT = 1853,       /* Select chip to buy. */
    SHOP_MSG_CHIP_ASK_BUY = 1855,      /* Do you want to buy this chip? */
    SHOP_MSG_CHIP_BUY = 1856,          /* Buy this chip. / Pick another chip. */
    SHOP_MSG_CANNOT_EQUIP_YET = 2040,  /* Cannot equip this Item yet. Will you still buy this Item? */
    /* Junk shop: donations to MetalEtemon */
    SHOP_MSG_SERVICE_JUNK = 1900,      /* Junk Shop */
    SHOP_MSG_TITLE_JUNK_SHOP = 1901,   /* Junk Shop */
    SHOP_MSG_JUNK_MENU = 1950,         /* Donate BIT. / Buy junk parts. / Return to Main Lobby. */
    SHOP_MSG_JUNK_SELECT = 1953,       /* Select junk parts to buy. */
    SHOP_MSG_JUNK_ASK_DONATE = 1961,   /* Do you want to donate this amount? */
    SHOP_MSG_JUNK_DONATE = 1962,       /* Donate this amount. / Choose another amount. */
    SHOP_MSG_JUNK_DEVELOPMENT_STARTS = 1970, /* Item development will start. */
    /* Card keeper */
    SHOP_MSG_SERVICE_CARD = 2000,      /* Card Keeper */
    SHOP_MSG_CARD_ALBUM_KEYS = 2001,   /* * Next Page / * Go to Menu. */
    SHOP_MSG_CARD_SELECT_DIGIMON = 2003, /* Select Digimon. / Return to Main Lobby. */
    SHOP_MSG_CARD_MENU = 2005,         /* Open booster pack. / View Album. */
    SHOP_MSG_CARD_NO_BOOSTER = 2007,   /* No booster to open. */
    SHOP_MSG_CARD_OPEN_ANOTHER = 2008, /* Open booster pack. / View Album. */
    SHOP_MSG_CARD_RARE = 2010,         /* Rare is inside! */
    SHOP_MSG_CARD_UNCOMMON = 2011,     /* Uncommon is inside! */
    SHOP_MSG_CARD_ALL_COMMON = 2012,   /* All Common. */
    SHOP_MSG_CARD_BOOSTER_LEFT = 2013  /* Unopened booster is available. */
};

}
}

#endif
