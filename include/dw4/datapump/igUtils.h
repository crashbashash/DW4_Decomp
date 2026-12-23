#ifndef DW4_DATAPUMP_IGUTILS_H
#define DW4_DATAPUMP_IGUTILS_H

#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Utils {
/* How an animation goes on after its last key. */
enum IG_UTILS_PLAY_MODE {
    IG_UTILS_PLAY_MODE_REPEAT,
    IG_UTILS_PLAY_MODE_CLAMP,
    IG_UTILS_PLAY_MODE_BOUNCE,
    IG_UTILS_PLAY_MODE_LOOP,
    IG_UTILS_PLAY_MODE_BOUNCEONCE
};

/* A vector from its text, by a sscanf format; without one the values may stand in any brackets
 * (alchemy-kit_202309 igUtils/igUtils.h). */
bool igConvertString(const char *s, igVec3f &v, const char *format = " < %f , %f , %f > ");
bool igConvertString(const char *s, igVec4f &v, const char *format = " < %f , %f , %f , %f > ");
igStringRef igConvertToString(const igVec3f &v, const char *format = "<%f,%f,%f>");
igStringRef igConvertToString(const igVec4f &v, const char *format = "<%f,%f,%f,%f>");

/* A registry value of any type: whether it was found. Where it was not, the default is stored (the two
 * vector forms leave the vector as it was) and, with createValue, written into the registry. */
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, int &intVal, int defaultVal = 0,
                        bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, float &floatVal,
                        float defaultVal = 0.0f, bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igStringObjRef &strVal,
                        const char *defaultVal = "", bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igStringRef &strVal,
                        const char *defaultVal = "", bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, bool &boolVal,
                        bool defaultVal = false, bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igVec3f &vec3fVal,
                        const igVec3f &defaultVal, bool createValue = false);
bool igGetRegistryValue(igRegistry *reg, int sectionHandle, const char *valueName, igVec4f &vec4fVal,
                        const igVec4f &defaultVal, bool createValue = false);
}
}

/* The other libraries and the game write the names bare. */
namespace Gap {
using namespace Utils;
}
using namespace Gap::Utils;

/* The bits a nanosecond time loses on its way to a float. */
#define IG_UTILS_LONG_TIME_PRECISION_DROP 18
/* What is left counts units of so many seconds. */
#define IG_UTILS_LONG_TIME_DROPPED_UNIT ((1 << IG_UTILS_LONG_TIME_PRECISION_DROP) * 1e-9f)

#endif
