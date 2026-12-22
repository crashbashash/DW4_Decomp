#ifndef DW4_IGDRIVERDATABASE_H
#define DW4_IGDRIVERDATABASE_H

#include "dw4/core/igTDataList.h"
struct ConfigNode;
struct igDriverDatabase;
namespace Gap { namespace Gfx { class igVisualContext; } }

/* The properties that describe a hardware component and its operating system, one per keyword of the database text
 * (the kit's igDriverDatabase::DRIVER_PROPERTY_TYPE, alchemy-kit_202309 igCore/igDriverDatabase.h). The last five
 * hold named sub-types, as in `USER_INT(LIGHT_COUNT)`. */
enum DRIVER_PROPERTY_TYPE {
    DRIVER_PROPERTY_OS,
    DRIVER_PROPERTY_PLATFORM,
    DRIVER_PROPERTY_PLATFORM_VERSION,
    DRIVER_PROPERTY_VENDOR,
    DRIVER_PROPERTY_CHIPSET,
    DRIVER_PROPERTY_DRIVER,
    DRIVER_PROPERTY_CPU_VENDOR,
    DRIVER_PROPERTY_CPU_TYPE,
    DRIVER_PROPERTY_GFX_CAPABILITY,
    DRIVER_PROPERTY_USER_STRING,
    DRIVER_PROPERTY_USER_INT,
    DRIVER_PROPERTY_USER_FLOAT,
    DRIVER_PROPERTY_USER_BOOL,
    NUM_DRIVER_PROPERTY_TYPES
};

extern "C" {
void igDriverDatabase_SetSubProperty(struct igDriverDatabase *self, enum DRIVER_PROPERTY_TYPE property, const char *subType, const char *value);
void *igDriverDatabase_Create(int pool);
int igDriverDatabase_LoadFromFile(void *self, int text, int fileName);
int igDriverDatabase_ApplyToRegistry(struct igDriverDatabase *self, int registry, int section, unsigned char mergeMode);
/* Applies the settings compiled into the library instead of a database's: it has none. Returns whether that worked. */
int igDriverDatabase_ApplyInternalSettings(struct igDriverDatabase *self, int registry, int section, int mergeMode);
igTDataList<struct ConfigNode *> *igDriverDatabase_ParseDatabase(struct igDriverDatabase *s);
void igDriverDatabase_DeleteConfigNodeList(void *self, igTDataList<struct ConfigNode *> *list);
int igDriverDatabase_Load(struct igDriverDatabase *self, const char *fileName, const char *rootPath);
void igDriverDatabase_SetProperty(void *self, int property, const char *value);
void igDriverDatabase_GatherProperties(void *self, igTDataList<Gap::Gfx::igVisualContext *> *list);
}

#endif
