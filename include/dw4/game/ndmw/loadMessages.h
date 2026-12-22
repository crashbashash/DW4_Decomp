#ifndef DW4_GAME_NDMW_LOADMESSAGES_H
#define DW4_GAME_NDMW_LOADMESSAGES_H

#include "dw4/game/beBaseInfoRam.h"

/* The messages of the load, save and title screens (g_loadMessageTable), with their American texts. An id holds the player
 * in its bits 16 to 19. The other languages have the texts of 0x507 and 0x50A exchanged. */
namespace Gap {
namespace Bec {

enum LoadMessageId {
    /* The title's options window */
    LOAD_MSG_OPTION_LABELS = 0xF0001,        /* Dungeon camera / Light / Return to Menu / * Move Cursor / * Return to Menu / * ... */
    LOAD_MSG_OPTION_CAMERA_NEAR = 0xF0002,   /* Near */
    LOAD_MSG_OPTION_CAMERA_FAR = 0xF0003,    /* Far */
    LOAD_MSG_OPTION_LIGHT_SOFT = 0xF0004,    /* Soft */
    LOAD_MSG_OPTION_LIGHT_HARD = 0xF0005,    /* Hard */
    LOAD_MSG_OPTION_LANGUAGE_LABEL = 0xF0006, /* Language */
    LOAD_MSG_OPTION_JAPAN = 0xF0007,         /* JAPAN */
    LOAD_MSG_OPTION_USA = 0xF0008,           /* USA */
    LOAD_MSG_OPTION_ENGLISH = 0xF0009,       /* ENGLISH */
    LOAD_MSG_OPTION_FRENCH = 0xF000A,        /* FRANCAIS */
    LOAD_MSG_OPTION_GERMAN = 0xF000B,        /* DEUTSCH */
    LOAD_MSG_OPTION_ITALIAN = 0xF000C,       /* ITALIANO */
    LOAD_MSG_OPTION_SPANISH = 0xF000D,       /* ESPANOL */
    /* The status windows and the save areas without a Digimon */
    LOAD_MSG_STATUS_NO_DATA = 0x10,          /* NO DATA */
    LOAD_MSG_CHECK_NO_DATA = 0x110,          /* NO DATA */
    LOAD_MSG_AREA_1_NO_DATA = 0x300,         /* NO DATA */
    LOAD_MSG_AREA_2_NO_DATA = 0x301,         /* NO DATA */
    LOAD_MSG_AREA_3_NO_DATA = 0x302,         /* NO DATA */
    LOAD_MSG_AREA_4_NO_DATA = 0x303,         /* NO DATA */
    /* Joining, and the choice of a Digimon and of the difficulty */
    LOAD_MSG_JOIN = 0x400,                   /* Press * button. */
    LOAD_MSG_NEW_OR_CALL = 0x401,            /* Create Digimon. / Call Digimon. */
    LOAD_MSG_TWO_DIFFICULTIES = 0x402,       /* Normal / Hard */
    LOAD_MSG_THREE_DIFFICULTIES = 0x403,     /* Normal / Hard / Very Hard */
    LOAD_MSG_SELECT_DIFFICULTY = 0x404,      /* Select Difficulty / *Select *Confirm *Cancel */
    /* Saving */
    LOAD_MSG_ASK_SAVE = 0x500,               /* Do you want to save? */
    LOAD_MSG_SAVE_CHOICE = 0x502,            /* Save. / Do not save. / *Select *Confirm */
    LOAD_MSG_SELECT_SAVE_AREA = 0x503,       /* Select the save box. */
    LOAD_MSG_SELECT_KEYS = 0x504,            /* *Select *Confirm *Cancel */
    LOAD_MSG_ASK_OVERWRITE = 0x505,          /* Do you want to save your / Digimon over this one? */
    LOAD_MSG_SAVE_HERE_CHOICE = 0x507,       /* Save. / Select another box. / *Select *Confirm */
    LOAD_MSG_ASK_SAVE_HERE = 0x508,          /* Do you want to save here? / OK? */
    LOAD_MSG_OVERWRITE_CHOICE = 0x50A,       /* Record over it. / Select another box. / *Select *Confirm */
    LOAD_MSG_SAVED = 0x50B,                  /* Digimon was saved. / Are you done saving? */
    LOAD_MSG_SAVED_CHOICE = 0x50D,           /* Done saving. / Make another save. / *Select *Confirm */
    LOAD_MSG_ASK_LOBBY = 0x50E,              /* Return to the lobby? */
    LOAD_MSG_LOBBY_CHOICE = 0x510,           /* Return to the lobby. / End the game. / *Select *Confirm */
    LOAD_MSG_SELECT_WHERE_TO_SAVE = 0x525,   /* Select where to save your Digimon. / *Select *Confirm *Cancel */
    LOAD_MSG_ASK_DELETE_DATA = 0x527,        /* Delete stored game data? / OK? */
    LOAD_MSG_DELETE_DATA_CHOICE = 0x529,     /* End the game. / Return to the Save Keeper. / *Select *Confirm */
    LOAD_MSG_SAVING = 0x52A,                 /* Saving. . . / Please wait. . . */
    /* Making or calling a Digimon */
    LOAD_MSG_SELECT_DIGIMON = 0x511,         /* Select a Digimon. / *Select *Confirm *Cancel */
    LOAD_MSG_SELECT_DIGIMON_TO_CALL = 0x513, /* Select the Digimon / to call. / *Select *Confirm *Cancel */
    LOAD_MSG_DIGIMON_IN_USE = 0x515,         /* This Digimon has already been called. / *Select *Cancel */
    LOAD_MSG_ENTER_NAME = 0x517,             /* Enter your Digimon's name. / Press the *START button when finished. / *Select ... */
    LOAD_MSG_ASK_NAME = 0x519,               /* Do you want to assign this name? */
    LOAD_MSG_NAME_CHOICE = 0x51B,            /* Yes, assign this name. / No, change name. / *Select *Confirm */
    LOAD_MSG_CALLING = 0x52B,                /* Calling Digimon. . . / OK? */
    LOAD_MSG_DIGIMON_NOT_FOUND = 0x52C,      /* Digimon not found here. */
    LOAD_MSG_CALL_CHOICE = 0x52D,            /* Yes, I'll call this Digimon. / No, I'll call another Digimon. / *Select *Confirm ... */
    /* Starting, and waiting for the others */
    LOAD_MSG_PLEASE_WAIT = 0x51C,            /* Please wait. . . */
    LOAD_MSG_PRESS_START = 0x51D,            /* To log into the Digital World / press the *START button. / *Cancel */
    LOAD_MSG_WAIT_FOR_START = 0x51F,         /* To log into the Digital World / Please wait. . . / *Cancel */
    LOAD_MSG_PRESS_START_NO_CANCEL = 0x521,  /* To log into the Digital World / press the *START button. */
    LOAD_MSG_WAIT_FOR_START_NO_CANCEL = 0x522, /* To log into the Digital World / Please wait. . . */
    LOAD_MSG_KEYS = 0x523,                   /* *Select *Confirm */
    LOAD_MSG_KEYS_WITH_CANCEL = 0x524,       /* *Select *Confirm *Cancel */
    LOAD_MSG_WAIT_FOR_PLAYERS_NO_CANCEL = 0x52F, /* Waiting for other players. . . / Please wait. . . */
    LOAD_MSG_WAIT_FOR_PLAYERS = 0x530        /* Waiting for other players. . . / Please wait. . . / *Cancel */
};

/* The memory card messages. Each console has its own set, and an id adds the set to one of these. */
enum CardMessageId {
    CARD_MSG_ASK_CREATE = 0x00,              /* Do you want to create a new / game file in this memory card (PS2)? */
    CARD_MSG_CREATE_CHOICE = 0x02,           /* Create a new game file. / Select another memory card (PS2). / *Select *Confirm */
    CARD_MSG_CREATING = 0x03,                /* Creating game file. . . / Do not remove the memory card (PS2) or touch the RESET ... */
    CARD_MSG_ACCESSING = 0x04,               /* Accessing memory card (PS2). / Do not remove the memory card (PS2) or touch the ... */
    CARD_MSG_ASK_FORMAT = 0x05,              /* This memory card (PS2) is / not yet formatted. Format the memory card (PS2)? */
    CARD_MSG_FORMAT_CHOICE = 0x07,           /* Yes, format the memory card (PS2). / No, do not format it. / *Select *Confirm */
    CARD_MSG_FORMATTING = 0x08,              /* Formatting memory card (PS2). . . / Do not remove the memory card (PS2) or touch ... */
    CARD_MSG_SELECT_TO_CALL = 0x09,          /* Select a memory card (PS2) to call a Digimon. / *Select *Confirm *Cancel */
    CARD_MSG_CALLING = 0x0A,                 /* Calling a Digimon. . . / Do not remove the memory card (PS2) or touch the RESET ... */
    CARD_MSG_SAVING = 0x0B,                  /* Saving. . . / Do not remove the memory card (PS2) or touch the RESET button. */
    CARD_MSG_SLOT_NAMES = 0x0C,              /* MEMORY CARD slot 1 / MEMORY CARD slot 2 */
    CARD_MSG_READ_FAILED = 0x0D,             /* Reading of the memory card (PS2) has failed. */
    CARD_MSG_WRITE_FAILED = 0x0E,            /* Write to the memory card (PS2) has failed. */
    CARD_MSG_NO_GAME_DATA = 0x0F,            /* This memory card (PS2) / contains no game data. */
    CARD_MSG_DAMAGED = 0x10,                 /* This memory card (PS2) / is damaged and cannot be used. */
    CARD_MSG_NOT_READY = 0x11,               /* The memory card (PS2) is not / ready. Please try again. */
    CARD_MSG_NOT_INITIALIZED = 0x12,         /* This memory card (PS2) / is not yet initialized. */
    CARD_MSG_DATA_DAMAGED = 0x13,            /* This memory card (PS2) / contains damaged game data. */
    CARD_MSG_TOO_FULL = 0x14,                /* Game file cannot be created. / At least 120KB is required to create a file. */
    CARD_MSG_TOO_MANY_FILES = 0x15,          /* Game file cannot be created / due to insufficient free file space. */
    CARD_MSG_NOT_INSERTED = 0x16,            /* Memory card (PS2) not inserted. */
    CARD_MSG_ASK_INSERT = 0x17,              /* Memory card (PS2) not inserted. / Insert a memory card (PS2)? */
    CARD_MSG_INSERT_CHOICE = 0x18,           /* Yes, will insert memory card (PS2). / No, will continue as is. / *Select *Confirm */
    CARD_MSG_ASK_GO_ON_WITHOUT = 0x1A,       /* Cannot save game data. / OK? */
    CARD_MSG_GO_ON_CHOICE = 0x1B,            /* Continue / Return / *Select *Confirm */
    CARD_MSG_CHECKING = 0x1D,                /* Checking memory card (PS2). / Do not remove the memory card (PS2) or touch the ... */
    CARD_MSG_FORMAT_RUNNING = 0x1E,          /* Formattting memory card (PS2). / Do not remove the memory card (PS2) or touch the ... */
    CARD_MSG_FORMATTED = 0x1F,               /* Memory card (PS2) has been formatted. */
    CARD_MSG_SELECT_TO_SAVE = 0x24,          /* Select where to save your Digimon. / *Select *Confirm *Cancel */
    CARD_MSG_CREATE_TOO_FULL = 0x26,         /* Game file cannot be created. / At least 120KB is required to create a file. */
    CARD_MSG_CANNOT_SAVE = 0x27,             /* Cannot save onto this / memory card (PS2). */
    CARD_MSG_NO_GAME_FILE = 0x28,            /* This memory card (PS2) / contains no Digimon World 4 game file. */
    CARD_MSG_CANNOT_CALL = 0x29,             /* Cannot call a Digimon from this / memory card (PS2). */
    CARD_MSG_NOT_FORMATTED = 0x2A,           /* This memory card (PS2) / is not formatted. */
    CARD_MSG_FILE_CORRUPTED = 0x2B,          /* Game file is corrupted. */
    CARD_MSG_ASK_REPLACE_FILE = 0x2C,        /* Delete and save over it? */
    CARD_MSG_REPLACE_CHOICE = 0x2D,          /* Yes, save game. No, do not save game. / *Select *Confirm */
    CARD_MSG_SLOT_EMPTY = 0x2E,              /* Memory card (PS2) not inserted. */
    CARD_MSG_SLOT_1 = 0x100,                 /* MEMORY CARD slot 1 */
    CARD_MSG_SLOT_2 = 0x101,                 /* MEMORY CARD slot 2 */
    CARD_MSG_SLOT_1A = 0x102,                /* MEMORY CARD slot 1-A */
    CARD_MSG_SLOT_1B = 0x103,                /* MEMORY CARD slot 1-B */
    CARD_MSG_SLOT_1C = 0x104,                /* MEMORY CARD slot 1-C */
    CARD_MSG_SLOT_1D = 0x105                 /* MEMORY CARD slot 1-D */
};

/* The console whose memory cards are used (_kindHard), and the sets of card messages. */
enum SaveHardware { HARDWARE_PS2, HARDWARE_GAMECUBE, HARDWARE_XBOX };
enum { PS2_CARD_SLOTS = 5, GAMECUBE_CARD_SLOTS = 2, XBOX_CARD_SLOTS = 9 };
enum CardMessageSet { CARD_MSG_PS2 = 0x1000, CARD_MSG_GAMECUBE = 0x2000, CARD_MSG_XBOX = 0x3000, CARD_MSG_SET_MASK = 0xF000 };

static inline int playerMessage(int player, int message) { return (player << 16) | message; }

/* The id of a card message for the player of a record and the console the game runs on. */
static inline int cardMessage(const beBaseInfoRam *host, int hardware, int message) {
    int id = -1;
    switch (hardware) {
    case HARDWARE_PS2: id = (host->_ramNo << 16) | (CARD_MSG_PS2 + message); break;
    case HARDWARE_GAMECUBE: id = (host->_ramNo << 16) | (CARD_MSG_GAMECUBE + message); break;
    case HARDWARE_XBOX: id = (host->_ramNo << 16) | (CARD_MSG_XBOX + message); break;
    }
    return id;
}

}
}

#endif
