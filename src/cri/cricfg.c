/* CRI CFG: a small table of named integer settings the other CRI libraries read at start-up. */
#include <string.h>
#include "dw4/cri/cricfg.h"

typedef struct CriCfgEntry {
    char name[12];
    int value;
} CriCfgEntry;

static char *volatile cricfg_build;
static CriCfgEntry *cricfg_table;   /* the aligned part of cricfg_work */
static int cricfg_count;
static char cricfg_work[256];

void CRICFG_Init(void)
{
    int pad;

    cricfg_build = "\nCRI CFG/PS2EE Ver.1.002 Build:Oct  6 2004 11:47:45\n\0Append: GCC2096 SCE2810\n";
    memset(cricfg_work, 0, sizeof(cricfg_work));
    cricfg_table = (CriCfgEntry *)(((int)cricfg_work + 3) & ~3);
    pad = (char *)cricfg_table - cricfg_work;
    cricfg_count = ((int)sizeof(cricfg_work) - pad) / (int)sizeof(CriCfgEntry);
}

void CRICFG_Finish(void)
{
    cricfg_table = 0;
    cricfg_count = 0;
}

CriCfgEntry *cricfg_SearchFreeEntry(void)
{
    CriCfgEntry *entry = cricfg_table;
    int i;

    for (i = 0; i < cricfg_count; i++, entry++) {
        if (entry->name[0] == 0) {
            return entry;
        }
    }
    return 0;
}

CriCfgEntry *cricfg_SearchEntry(const char *name)
{
    CriCfgEntry *entry;
    int i;

    if (name[0] == 0) {
        return 0;
    }
    entry = cricfg_table;
    for (i = 0; i < cricfg_count; i++, entry++) {
        if (strncmp(entry->name, name, sizeof(entry->name)) == 0) {
            return entry;
        }
    }
    return 0;
}

int CRICFG_Write(const char *name, int value)
{
    CriCfgEntry *entry;

    if (cricfg_table == 0) {
        return CRICFG_ERR_INIT;
    }
    entry = cricfg_SearchFreeEntry();
    if (entry == 0) {
        return CRICFG_ERR_FULL;
    }
    strncpy(entry->name, name, sizeof(entry->name));
    entry->value = value;
    return 0;
}

int CRICFG_Read(const char *name, int *value)
{
    CriCfgEntry *entry;

    if (cricfg_table == 0) {
        return CRICFG_ERR_INIT;
    }
    entry = cricfg_SearchEntry(name);
    if (entry == 0) {
        return CRICFG_ERR_NAME;
    }
    *value = entry->value;
    return 0;
}
