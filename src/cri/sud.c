/* CRI SUD: the record of CRI's encoder in the user data of each picture, a line of text of 35 characters that says how the picture is
 * to be shown. MWSFD looks for it (mwsffrm_SavePicUsrDat), SFX reads it. UTY_*Tmr, behind it, is the finer clock of Sofdec: a
 * hardware timer of the EE. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cricfg.h"
#include "dw4/sony/eeregs.h"

/* the record: where each field is */
enum {
    SUD_TAG = 0,              /* "<SUDPS_>" */
    SUD_SIZE = 8,             /* "<000013>": the characters after it */
    SUD_VERSION = 16,         /* two digits */
    SUD_DIVFIELD = 18,        /* "D": each half of the picture is a field; "A" */
    SUD_CCS = 19,             /* "C": the colours need adjusting; "N" */
    SUD_INTL = 20,            /* "I": interlaced; "P" */
    SUD_EXTSCAN = 21,         /* from version 2: "P", "I" */
    SUD_EXTFLAG = 22,         /* "A" for no; the records of the game's movies end before it */
    SUD_EXTVAL = 23,          /* four numbers of three hexadecimal digits */
    SUD_EXTVAL_LEN = 3,
    SUD_LENGTH = 35
};

typedef struct SudChars2 {
    char c[2];
} SudChars2;

typedef struct SudChars3 {
    char c[3];
} SudChars3;

typedef struct SudFlagChars {
    char *s[2];
} SudFlagChars;

/* the 16-bit timer made longer: base goes up by 0x10000 each time it has come round */
typedef struct SudClock {
    long long base;
    unsigned short last;
} SudClock;

typedef struct UtyTsum {
    long long sum;
    long long min;
    long long max;
    int count;
} UtyTsum;

static int sud_init_cnt = 0;
static long long utytmr_unit = 0;
static volatile int utytmr_init_cnt = 0;
static int utytmr_ch = 0;
static int utytmr_save_mode = 0;

static char *volatile sud_version_ptr;
static volatile SudClock utytmr_main;
static volatile SudClock utytmr_sub;
static volatile SudClock *volatile utytmr_ptr;
static volatile int utytmr_lock;

char *sud_GetVersionStr(void);
void utytmr_SetUnit(long long rate);
void SUD_SetFmtTypeToBuf(char *dst, int *flags);
int sud_AnalyHex3(char *header, int size, int offset);
unsigned long sud_StrToUl(char *text, char **end, int radix);
int sud_GetSudDatSize(char *header);

void SUD_Init(void) {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}

char *sud_GetVersionStr(void) {
    return "\nCRI SUD/PS2EE Ver.0.05 Build:Oct  6 2004 11:36:33\n";
}

void SUD_Finish(void) {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

/* The writing side, for an encoder; nothing in the game calls it. Puts CRI's record for one picture into `out`: the tag, the size, version 2
 * and the three letters for `flags` (SUD_SetFmtTypeToBuf), then a line feed instead of the fields behind them. The size it gives is
 * that of a whole record all the same. `out` has to hold zeros before: strncpy writes no end, and strcat looks for one. */
void SUD_MakePicUsrDat(char *out, int unused, int *flags) {
    char number[16];
    char *field;
    strncpy(out, "<SUDPS_>", 8);
    sprintf(number, "<%06X>", SUD_LENGTH - SUD_VERSION);
    field = out + SUD_VERSION;
    strcat(out, number);
    strncpy(field, "02", 2);
    SUD_SetFmtTypeToBuf(field, flags);
    strcat(field, "\n");
}

/* Three flags as letters, behind the version at dst: divided into fields (D, else A), colours to adjust (C, else N), interlaced
 * (I, else P). */
void SUD_SetFmtTypeToBuf(char *dst, int *flags) {
    SudFlagChars divField = {{"A", "D"}};
    SudFlagChars ccs = {{"N", "C"}};
    SudFlagChars intl = {{"P", "I"}};
    strncpy(dst + SUD_DIVFIELD - SUD_VERSION, divField.s[flags[0]], 1);
    strncpy(dst + SUD_CCS - SUD_VERSION, ccs.s[flags[1]], 1);
    strncpy(dst + SUD_INTL - SUD_VERSION, intl.s[flags[2]], 1);
}

unsigned int SUD_AnalyVersion(char *header, int size) {
    SudChars2 digits;
    if (header == 0 || size < 0) {
        return 0;
    }
    digits = *(SudChars2 *)(header + SUD_VERSION);
    return atoi(digits.c);
}

int SUD_AnalyTypeDivField(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + SUD_DIVFIELD, "D", 1) == 0;
}

int SUD_AnalyTypeCcs(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + SUD_CCS, "C", 1) == 0;
}

/* Whether the picture is interlaced. Records without a version (0) do not say so. */
int SUD_AnalyTypeIntl(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) == 0) {
        return 0;
    }
    return strncmp(header + SUD_INTL, "I", 1) == 0;
}

int SUD_AnalyExtScan(char *header, int size) {
    char *field;
    int kind;
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) < 2) {
        return 0;
    }
    field = header + SUD_EXTSCAN;
    if (strncmp(field, "P", 1) == 0) {
        kind = 1;
    } else {
        kind = strncmp(field, "I", 1) != 0 ? 0 : 2;
    }
    return kind;
}

/* The flag of version 2: 0 for "A", 1 for any other letter. What it means is not known, nor what the four numbers after it do:
 * the records of the game's movies, "02ANPP", end before them. */
int SUD_AnalyExtFlag(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) < 2) {
        return 0;
    }
    return strncmp(header + SUD_EXTFLAG, "A", 1) != 0;
}

/* The first of the four numbers of version 2, three hexadecimal digits each; 0 in older records. */
int SUD_AnalyExtVal0(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) >= 2) {
        return sud_AnalyHex3(header, size, SUD_EXTVAL);
    }
    return 0;
}

/* One of the four numbers of three hexadecimal digits at the end of CRI's record in a picture's user data: the second, characters
 * 26 to 28. 0 when there is no record or it is older than version 2. What the numbers mean is not known; the records of the game's
 * movies end before them. */
int SUD_AnalyExtVal1(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) >= 2) {
        return sud_AnalyHex3(header, size, SUD_EXTVAL + SUD_EXTVAL_LEN);
    }
    return 0;
}

/* One of the four numbers of three hexadecimal digits at the end of CRI's record in a picture's user data: the third, characters
 * 29 to 31. 0 when there is no record or it is older than version 2. What the numbers mean is not known; the records of the game's
 * movies end before them. */
int SUD_AnalyExtVal2(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) >= 2) {
        return sud_AnalyHex3(header, size, SUD_EXTVAL + 2 * SUD_EXTVAL_LEN);
    }
    return 0;
}

/* One of the four numbers of three hexadecimal digits at the end of CRI's record in a picture's user data: the last, characters
 * 32 to 34. 0 when there is no record or it is older than version 2. What the numbers mean is not known; the records of the game's
 * movies end before them. */
int SUD_AnalyExtVal3(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    if (SUD_AnalyVersion(header, size) >= 2) {
        return sud_AnalyHex3(header, size, SUD_EXTVAL + 3 * SUD_EXTVAL_LEN);
    }
    return 0;
}

int sud_AnalyHex3(char *header, int size, int offset) {
    SudChars3 digits;
    char *end;
    if (header == 0 || size < 0) {
        return 0;
    }
    digits = *(SudChars3 *)(header + offset);
    return sud_StrToUl(digits.c, &end, 16);
}

unsigned long sud_StrToUl(char *text, char **end, int radix) {
    return strtoul(text, end, radix);
}

/* The last record in the text. */
void SUD_SearchSudDat(char *text, int length, char **sud, int *size) {
    int i;
    *size = 0;
    *sud = 0;
    if (text == 0 || length <= 0) {
        return;
    }
    for (i = 0; i < length; i++, text++) {
        if (memcmp(text, "<", 1) == 0 && memcmp(text, "<SUDPS_>", 8) == 0) {
            *sud = text;
            *size = sud_GetSudDatSize(text);
        }
    }
}

int sud_GetSudDatSize(char *header) {
    return header ? SUD_LENGTH : 0;
}

/* The hardware timers' mode and count registers, indexed by timer channel. */
#define T_MODE_CLKS_256 0x02                                /* counts the bus clock / 256 */
#define T_MODE_MASK 0xC7                                    /* clock, gate, reset, run */
#define T_MODE_FLAGS (T_MODE_EQUF | T_MODE_OVFF)                                  /* the interrupt flags, cleared by writing 1 */
#define TMR_UNIT 576000                                     /* 147.456 MHz / 256 */
static volatile unsigned int *const utytmr_t_mode[] = {
    (unsigned int *)0x10000010, (unsigned int *)0x10000810,
    (unsigned int *)0x10001010, (unsigned int *)0x10001810,
};
static volatile unsigned int *const utytmr_t_count[] = {
    (unsigned int *)0x10000000, (unsigned int *)0x10000800,
    (unsigned int *)0x10001000, (unsigned int *)0x10001800,
};

/* channel -1: no timer, UTY_GetTmr gives 0. The settings TMR_CH and TMR_CLK (cricfg.c) go before it. A timer that runs in the right mode
 * already is left alone, else it is put back at the end. */
void UTY_InitTmr(int channel) {
    int value;
    if (CRICFG_Read("TMR_CH", &value) == 0) {
        channel = value;
    }
    utytmr_init_cnt++;
    if (utytmr_init_cnt >= 2 && utytmr_ch == channel) {
        return;
    }
    utytmr_ch = channel;
    if (channel == -1) {
        utytmr_SetUnit(1);
        return;
    }
    utytmr_SetUnit(CRICFG_Read("TMR_CLK", &value) == 0 ? (unsigned int)value : TMR_UNIT);
    utytmr_save_mode = *utytmr_t_mode[channel];
    if ((utytmr_save_mode & T_MODE_MASK) != (T_MODE_CUE | T_MODE_CLKS_256)) {
        *utytmr_t_count[channel] = 0;
        *utytmr_t_mode[channel] = T_MODE_CUE | T_MODE_CLKS_256;
    }
    utytmr_main.last = *utytmr_t_count[channel];
    utytmr_main.base = 0;
    utytmr_sub = utytmr_main;
    utytmr_ptr = &utytmr_main;
    utytmr_lock = 0;
}

void UTY_FinishTmr(void) {
    utytmr_init_cnt--;
    if (utytmr_init_cnt == 0 && utytmr_ch != -1 && (utytmr_save_mode & T_MODE_MASK) != (T_MODE_CUE | T_MODE_CLKS_256)) {
        *utytmr_t_mode[utytmr_ch] = utytmr_save_mode ^ T_MODE_FLAGS;
    }
    if (utytmr_init_cnt < 0) {
        utytmr_init_cnt = 0;
    }
}

/* An interrupt may call this while it runs: then utytmr_lock is above 1, and the copy of the clock is read without a change. */
long long UTY_GetTmr(void) {
    unsigned int count;
    long long now;
    if (utytmr_init_cnt <= 0 || utytmr_ch == -1) {
        return 0;
    }
    utytmr_lock++;
    if (utytmr_lock == 1) {
        utytmr_sub = utytmr_main;
        utytmr_ptr = &utytmr_sub;
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        if (count < utytmr_main.last) {
            utytmr_main.base += 0x10000;
        }
        utytmr_main.last = count;
        now = count + utytmr_main.base;
        utytmr_ptr = &utytmr_main;
    } else {
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        now = count + utytmr_ptr->base;
        if (count < utytmr_ptr->last) {
            now += 0x10000;
        }
    }
    utytmr_lock--;
    return now;
}

/* Whether there is no timer (channel -1): the unit is 1 then, and UTY_GetTmr always gives 0. */
int UTY_IsTmrVoid(void) {
    UTY_GetTmr();
    return utytmr_unit == 1;
}

void UTY_SetTmrUnit(long long rate) {
    utytmr_SetUnit(rate);
}

long long UTY_GetTmrUnit(void) {
    return utytmr_unit;
}

long long UTY_TmrToUsec(long long ticks) {
    return ticks * 1000000 / utytmr_unit;
}

long long UTY_TmrToMsec(long long ticks) {
    return ticks * 1000 / utytmr_unit;
}

long long UTY_TmrToSec(long long ticks) {
    return ticks / utytmr_unit;
}

float UTY_TmrToUsecF(long long ticks) {
    return (float)(int)ticks * 1000000.0f / (float)(int)utytmr_unit;
}

float UTY_TmrToMsecF(long long ticks) {
    return (float)(int)ticks * 1000.0f / (float)(int)utytmr_unit;
}

float UTY_TmrToSecF(long long ticks) {
    return (float)(int)ticks / (float)(int)utytmr_unit;
}

void utytmr_SetUnit(long long rate) {
    utytmr_unit = rate;
}

void UTY_InitTsum(UtyTsum *stats) {
    stats->sum = 0;
    stats->min = 0x7FFFFFFFFFFFFFFFLL;
    stats->max = 0;
    stats->count = 0;
}

void UTY_AddTsum(UtyTsum *stats, long long value) {
    stats->sum += value;
    stats->min = value < stats->min ? value : stats->min;
    stats->max = stats->max < value ? value : stats->max;
    stats->count++;
}
