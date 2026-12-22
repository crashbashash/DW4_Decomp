/* libscf.c - libscf, the console's settings: the language, screen, sound and time settings the player chose in the
 * console's own menu, and the drive's clock turned into local time. A development console has no such menu, so there
 * the program sets the answers itself. */
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libscf.h"
#include "dw4/sony/sifdev.h"

#define MINUTES_PER_HOUR 60
#define HOURS_PER_DAY 24
#define MONTHS_PER_YEAR 12
#define ROM_VERSION_LENGTH 14
/* Japan is nine hours ahead of Greenwich. */
#define JAPAN_TIME_ZONE (9 * MINUTES_PER_HOUR)

/* The settings the kernel keeps. The first Japanese consoles (version 0) only have the fields before `version`. */
typedef struct {
    unsigned int spdifMode : 1;
    unsigned int screenType : 2;
    unsigned int videoOutput : 1;
    unsigned int japLanguage : 1;
    unsigned int ps1drvConfig : 8;
    unsigned int version : 3;
    unsigned int language : 5;
    int timezoneOffset : 11;
} OsdConfigParam;

/* Byte 1 of the kernel's extended settings. */
typedef struct {
    unsigned char : 4;
    unsigned char daylightSaving : 1;
    unsigned char timeFormat : 1;
    unsigned char dateFormat : 2;
} OsdConfigTime;
#define OSD_CONFIG_TIME_OFFSET 1

int GetOsdConfigParam2(void *param, unsigned int size, unsigned int offset);

static char __ps2_libinfo__[16] = "PsIIlibscf  2800";
static sceScfT10kConfig t10kConfig = {JAPAN_TIME_ZONE, 0, 0, SCE_JAPANESE_LANGUAGE, 0, 0, 0};
static char romVersion[16] = {0};

/* The boot ROM's version, such as "0160EC20010704": number, region, kind of console and date. Read once. */
static char *readRomVersion(void)
{
    if (romVersion[0] == 0) {
        int fd = sceOpen("rom0:ROMVER", SCE_RDONLY);

        if (fd >= 0) {
            sceRead(fd, romVersion, ROM_VERSION_LENGTH);
            sceClose(fd);
        }
    }
    return romVersion;
}

/* Region T is the development console. */
static int isT10k(void)
{
    if (romVersion[0] == 0) {
        readRomVersion();
    }
    return romVersion[4] == 'T';
}

int sceScfGetLanguage(void)
{
    int language;
    OsdConfigParam param;

    GetOsdConfigParam(&param);
    if (isT10k()) {
        language = t10kConfig.Language;
    } else {
        GetOsdConfigParam(&param);
        if (param.version == 0) {
            language = param.japLanguage;
        } else {
            language = param.language;
        }
    }
    return language;
}

void sceScfSetT10kConfig(const sceScfT10kConfig *config)
{
    t10kConfig = *config;
}

int sceScfGetAspect(void)
{
    OsdConfigParam param;

    if (isT10k()) {
        return t10kConfig.Aspect;
    }
    GetOsdConfigParam(&param);
    return param.screenType;
}

int sceScfGetSpdif(void)
{
    OsdConfigParam param;

    if (isT10k()) {
        return t10kConfig.Spdif;
    }
    GetOsdConfigParam(&param);
    return param.spdifMode;
}

int sceScfGetTimeZone(void)
{
    int timeZone;
    OsdConfigParam param;

    if (isT10k()) {
        timeZone = t10kConfig.TimeZone;
    } else {
        GetOsdConfigParam(&param);
        if (param.version == 0) {
            timeZone = JAPAN_TIME_ZONE;
        } else {
            timeZone = param.timezoneOffset;
        }
    }
    return timeZone;
}

int sceScfGetDateNotation(void)
{
    OsdConfigParam param;
    OsdConfigTime time;
    int notation;

    if (isT10k()) {
        notation = t10kConfig.DateNotation;
    } else {
        GetOsdConfigParam(&param);
        if (param.version == 0) {
            notation = 0;
        } else {
            GetOsdConfigParam2(&time, sizeof(time), OSD_CONFIG_TIME_OFFSET);
            notation = time.dateFormat;
        }
    }
    return notation;
}

int sceScfGetSummerTime(void)
{
    int summerTime;
    OsdConfigParam param;
    OsdConfigTime time;

    if (isT10k()) {
        summerTime = t10kConfig.SummerTime;
    } else {
        GetOsdConfigParam(&param);
        if (param.version == 0) {
            summerTime = 0;
        } else {
            GetOsdConfigParam2(&time, sizeof(time), OSD_CONFIG_TIME_OFFSET);
            summerTime = time.daylightSaving;
        }
    }
    return summerTime;
}

int sceScfGetTimeNotation(void)
{
    int notation;
    OsdConfigParam param;
    OsdConfigTime time;

    if (isT10k()) {
        notation = t10kConfig.TimeNotation;
    } else {
        GetOsdConfigParam(&param);
        if (param.version == 0) {
            notation = 0;
        } else {
            GetOsdConfigParam2(&time, sizeof(time), OSD_CONFIG_TIME_OFFSET);
            notation = time.timeFormat;
        }
    }
    return notation;
}

/* In binary coded decimal the tens stand in the upper four bits: each ten counts sixteen, six too many. */
static unsigned char toBcd(unsigned char value)
{
    return value / 10 * 6 + value;
}

static unsigned char fromBcd(unsigned char bcd)
{
    unsigned char excess = bcd >> 4;

    excess *= 6;
    return bcd - excess;
}

static void clockFromBcd(sceCdCLOCK *clock)
{
    clock->year = fromBcd(clock->year);
    clock->month = fromBcd(clock->month);
    clock->day = fromBcd(clock->day);
    clock->hour = fromBcd(clock->hour);
    clock->minute = fromBcd(clock->minute);
    clock->second = fromBcd(clock->second);
}

static void clockToBcd(sceCdCLOCK *clock)
{
    clock->year = toBcd(clock->year);
    clock->month = toBcd(clock->month);
    clock->day = toBcd(clock->day);
    clock->hour = toBcd(clock->hour);
    clock->minute = toBcd(clock->minute);
    clock->second = toBcd(clock->second);
}

/* The year has two digits: 99 is followed by 0. */
static void nextDay(sceCdCLOCK *clock)
{
    char monthDays[MONTHS_PER_YEAR] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day++;
    if (clock->year % 4 == 0) {
        monthDays[1] = 29;
    }
    if (monthDays[clock->month - 1] < clock->day) {
        clock->day = 1;
        clock->month++;
        if (clock->month == MONTHS_PER_YEAR + 1) {
            if (clock->year == 99) {
                clock->year = 0;
            } else {
                clock->year++;
            }
            clock->month = 1;
        }
    }
}

static void previousDay(sceCdCLOCK *clock)
{
    char monthDays[MONTHS_PER_YEAR] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    clock->day--;
    if (clock->year % 4 == 0) {
        monthDays[1] = 29;
    }
    if (clock->day == 0) {
        clock->month--;
        if (clock->month == 0) {
            if (clock->year == 0) {
                clock->year = 99;
            } else {
                clock->year--;
            }
            clock->month = MONTHS_PER_YEAR;
        }
        clock->day = monthDays[clock->month - 1];
    }
}

static void nextHour(sceCdCLOCK *clock)
{
    clock->hour++;
    if (clock->hour == HOURS_PER_DAY) {
        clock->hour = 0;
        nextDay(clock);
    }
}

static void previousHour(sceCdCLOCK *clock)
{
    if (clock->hour == 0) {
        clock->hour = HOURS_PER_DAY - 1;
        previousDay(clock);
    } else {
        clock->hour--;
    }
}

/* Moves the clock by `minutes`, forward or back. */
static void addMinutes(sceCdCLOCK *clock, int minutes)
{
    int minute;

    clockFromBcd(clock);
    minute = clock->minute + minutes;
    if (minute >= 0) {
        while (minute >= MINUTES_PER_HOUR) {
            minute -= MINUTES_PER_HOUR;
            nextHour(clock);
        }
    } else {
        while (minute < 0) {
            minute += MINUTES_PER_HOUR;
            previousHour(clock);
        }
    }
    clock->minute = minute;
    clockToBcd(clock);
}

void sceScfGetGMTfromRTC(sceCdCLOCK *clock)
{
    addMinutes(clock, -JAPAN_TIME_ZONE);
}

void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock)
{
    addMinutes(clock, sceScfGetTimeZone() - JAPAN_TIME_ZONE + sceScfGetSummerTime() * MINUTES_PER_HOUR);
}
