#ifndef DW4_CORE_IGREGISTRY_H
#define DW4_CORE_IGREGISTRY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igRegistryValueList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/core/igStringRef.h"

struct igStringRef;
namespace Gap {
namespace Core {
/* The program's settings: values by section and name, read from a text file. 24 bytes. */
class igRegistry : public igObject {
public:
    enum DEFAULT_SECTIONS { SECTION_APPS, SECTION_AUDIO, SECTION_CORE, SECTION_DISPLAY, SECTION_GFX, SECTION_MATH, SECTION_MODULES, SECTION_SG, SECTION_TESTS, SECTION_UTILS };
    igSmartPointer<igRegistryValueList> _valueTable; /* +8 */
    igSmartPointer<igFile> _registryFile;          /* +12 */
    igSmartPointer<igStringObjList> _additionalSectionNames; /* +16 */
    bool _showQueries;                             /* +20 */
    bool _valueNameCaseSensitive;                  /* +21 */
    char _pad22[2];
    IG_OBJECT_DEFINE(igRegistry)
private:
    static igMetaField *k_valueTable;
    static igMetaField *k_registryFile;
    static igMetaField *k_additionalSectionNames;
    static igMetaField *k_showQueries;
    static igMetaField *k_valueNameCaseSensitive;
protected:
    void parseRegistry(igFile *file, bool replaceDuplicates);
    bool readLine(igFile *file, char *buffer, int *lineNum);
    igRegistryValue *findValue(int sectionHandle, const char *valueName, bool create);
    void preProcessLine(igFile *file, char *lineBuffer, int lineNum, bool replaceDuplicates);
public:
    virtual void initDefaults();
    bool load(const char *registryFile, const char *path);
    bool merge(igRegistry *sourceRegistry, bool replaceDuplicates);
    void reset();
    int findSection(const char *sectionName, bool create);
    const char *getSectionName(int sectionHandle);
    unsigned int getKeyCount(int sectionHandle);
    bool getKeyName(int sectionHandle, const unsigned int index, igStringObjRef &strVal);
    bool getValue(int sectionHandle, const char *valueName, int &intVal, int defaultVal, bool createValue);
    bool getValue(int sectionHandle, const char *valueName, bool &boolVal, bool defaultVal, bool createValue);
    bool getValue(int sectionHandle, const char *valueName, igStringObjRef &strVal, const char *defaultVal, bool createValue);
    bool getValue(int sectionHandle, const char *valueName, igStringRef &strVal, const char *defaultVal, bool createValue);
    bool getValue(int sectionHandle, const char *valueName, igStringRefList *strListVal, bool createValue);
    bool getValue(int sectionHandle, const char *valueName, float &floatVal, float defaultVal, bool createValue);
    bool getEnumValue(int sectionHandle, const char *valueName, igMetaEnum *metaEnum, int &enumVal, int defaultVal, bool createValue);
    bool getFlagsValue(int sectionHandle, const char *valueName, igMetaEnum *metaEnum, unsigned int &flagsVal, unsigned int defaultVal, bool createValue);
    igRegistryValue *getRawValue(int index);
    int getRawValueCount() const;
    bool setValue(int sectionHandle, const char *valueName, int intVal);
    bool setValue(int sectionHandle, const char *valueName, float floatVal);
    bool setValue(int sectionHandle, const char *valueName, const char *strVal);
    bool setValue(int sectionHandle, const char *valueName, bool boolVal);
    inline void setRegistryFileStructure(igFile *file) { _registryFile = file; }
};
}
}

/* The configuration registry is Gap::Core::igRegistry (alchemy-kit_202309 igCore/igRegistry.h); the
 * object system holds one (ArkCore->getRegistry()). */

namespace Gap {
/* Whether the object system loads the registry file at start; a program may define its own. */
bool igAutoLoadRegistry();
}

#endif
