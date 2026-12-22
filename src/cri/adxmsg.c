/* CRI ADXMSG: the console messages of the ADX libraries on the PS2, and the level that silences them. */
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/htci.h"
#include "dw4/newlib/newlib_stdio.h"

#define ADXMSG_MSG_SIZE 128

int adxmsg_level = ADXPS2_DEBUG_LEVEL_ALL;

int ADXPS2_GetOutputDebugLevel(void)
{
    return adxmsg_level;
}

void ADXPS2_SetOutputDebugLevel(int level)
{
    adxmsg_level = level;

    htCiSetOutputDebugLevel(level);
    dvCiSetOutputDebugLevel(level);
}

void ADXPS2_PrintfErr(const char *format, ...)
{
    char buffer[ADXMSG_MSG_SIZE];
    va_list args;

    va_start(args, format);
    if (adxmsg_level != ADXPS2_DEBUG_LEVEL_NOTHING) {
        vsprintf(buffer, format, args);
        scePrintf(buffer);
    }
    va_end(args);
}

void ADXPS2_PrintfWarn(const char *format, ...)
{
    char buffer[ADXMSG_MSG_SIZE];
    va_list args;

    va_start(args, format);
    if (adxmsg_level == ADXPS2_DEBUG_LEVEL_ALL) {
        vsprintf(buffer, format, args);
        scePrintf(buffer);
    }
    va_end(args);
}

void ADXMSG_PrintErr(const char *format, ...)
{
    char buffer[ADXMSG_MSG_SIZE];
    va_list args;

    va_start(args, format);
    if (adxmsg_level != ADXPS2_DEBUG_LEVEL_NOTHING) {
        vsprintf(buffer, format, args);
        scePrintf(buffer);
    }
    va_end(args);
}
