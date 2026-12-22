namespace Gap {

/* Whether alchemy.ini and the driver database are read at the start: always. igArkCore and igVisualContext ask. */
bool igAutoLoadRegistry()
{
    return true;
}
}

bool g_loadAlchemyIni = 1;

enum { STANDARD_SECTIONS = 11 };
const char *const g_registrySectionNames[STANDARD_SECTIONS] = {
    "APPS",
    "AUDIO",
    "CORE",
    "DISPLAY",
    "GFX",
    "MATH",
    "MODULES",
    "SG",
    "TESTS",
    "UTILS",
    "OPT"
};

static inline void appendValueText(igStringObj *string, const char *text) {
    int length = string->_length;
    string->insertBefore((char *)text, length, strlen(text));
}

enum { kMaxIncludeDepth = 12 };
int g_registryIncludeDepth;

namespace Gap {
namespace Core {

static inline igFile *openPath(igRegistry *self, const igStringObjRef &path) {
    igFile *file = self->_registryFile.p;
    return file->fopen(path->getBuffer(), "r");
}

/* The table of values starts with 256 slots and doubles when none is free. */
void igRegistry::initDefaults() {
    igObject::initDefaults();
    _valueTable->setCount(256);
}

bool igRegistry::load(const char *registryFile, const char *path) {
    igStringRef fileName(registryFile);
    if (fileName.p == 0 || strlen(fileName.p) == 0) {
        fileName = "alchemy.ini";
    }
    igFile *found = _registryFile->fopen(fileName.p, "r");
    if (found == 0) {
        if (path == 0 || strlen(path) == 0) {
            path = ArkCore->getAlchemyPath();
        }
        if (path != 0 && strlen(path) != 0) {
            igSmartPointer<igFolder> folder(igFolder::_instantiateRefFromPool(getMemoryPool()));
            folder->setFolderName(path);
            found = openPath(this, folder->getPathToFile(fileName.p));
        }
    }
    if (found == 0) {
        igSmartPointer<igFolder> folder(igFolder::_instantiateRefFromPool(getMemoryPool()));
        folder->setFolderName(ArkCore->getApplicationPath());
        found = openPath(this, folder->getPathToFile(fileName.p));
    }
    if (found == 0) {
        return false;
    }
    reset();
    parseRegistry(_registryFile, true);
    _registryFile->fclose();
    return true;
}

bool igRegistry::merge(igRegistry *sourceRegistry, bool replaceDuplicates) {
    int i = 0;
    igSmartPointer<igRegistryValue> value;
    for (; i < sourceRegistry->_valueTable->getCount(); i++) {
        value = sourceRegistry->_valueTable->get(i);
        if (value != 0) {
            int section = findSection(sourceRegistry->getSectionName(value->_section), true);
            if (!replaceDuplicates && findValue(section, value->_valueName->getBuffer(), false) != 0) {
                continue;
            }
            igStringObj *valueText = value->_value;
            igStringObj *valueName = value->_valueName;
            setValue(section, valueName->getBuffer(), valueText->getBuffer());
        }
    }
    return true;
}

/* The index of section `name`: the standard sections first, then the registry's own, added at the
 * end when `create` is set; -1 when it is missing. */
int igRegistry::findSection(const char *sectionName, bool create) {
    for (int i = 0; i < STANDARD_SECTIONS; i++) {
        if (igStrcasecmp(sectionName, g_registrySectionNames[i]) == 0) {
            return i;
        }
    }
    int count = _additionalSectionNames->_count;
    for (int i = 0; i < count; i++) {
        if (igStrcasecmp(sectionName, _additionalSectionNames->get(i)->getBuffer()) == 0) {
            return i + STANDARD_SECTIONS;
        }
    }
    if (create) {
        igStringObjRef section = igStringObj::_instantiateRefFromPool(getMemoryPool());
        section->set(sectionName);
        _additionalSectionNames->append(section);
        return count + STANDARD_SECTIONS;
    }
    return -1;
}

/* The number of keys a section holds. */
unsigned int igRegistry::getKeyCount(int sectionHandle) {
    int keys = 0;
    for (int i = 0; i < _valueTable->getCount(); i++) {
        igRegistryValue *value = _valueTable->get(i);
        if (value != 0 && value->_section == sectionHandle) {
            keys++;
        }
    }
    return keys;
}

/* Copies the index-th key of a section to strVal, retained; false when the section has fewer keys. */
bool igRegistry::getKeyName(int sectionHandle, const unsigned int index, igStringObjRef &strVal) {
    int i;
    int seen = 0;
    bool found = false;
    for (i = 0; i < _valueTable->getCount(); i++) {
        igRegistryValue *value = _valueTable->get(i);
        if (value != 0 && value->_section == sectionHandle) {
            if (seen == index) {
                strVal = value->_valueName;
                found = true;
                break;
            }
            seen++;
        }
    }
    return found;
}

bool igRegistry::getValue(int sectionHandle, const char *valueName, int &intVal, int defaultVal, bool createValue) {
    bool found = false;
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0 && value->_value->asInt(intVal)) {
        found = true;
    }
    if (!found) {
        intVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return found;
}

bool igRegistry::getValue(int sectionHandle, const char *valueName, float &floatVal, float defaultVal, bool createValue) {
    bool found = false;
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0 && value->_value->asFloat(floatVal)) {
        found = true;
    }
    if (!found) {
        floatVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return found;
}

bool igRegistry::getValue(int sectionHandle, const char *valueName, igStringObjRef &strVal, const char *defaultVal,
                          bool createValue) {
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0) {
        strVal = value->_value;
    } else {
        igStringObjRef created = igStringObj::_instantiateRefFromPool(getMemoryPool());
        created->set(defaultVal);
        strVal = created;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return value != 0;
}

bool igRegistry::getValue(int sectionHandle, const char *valueName, igStringRef &strVal, const char *defaultVal,
                          bool createValue) {
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0) {
        strVal = value->_value->getBuffer();
    } else {
        strVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return value != 0;
}

bool igRegistry::getValue(int sectionHandle, const char *valueName, igStringRefList *strListVal, bool createValue)
{
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0) {
        value->_value->tokenize(',', strListVal);
        igStringObjRef text = igStringObj::_instantiateRefFromPool(getMemoryPool());
        for (int i = 0; i < strListVal->getCount(); i++) {
            text->set(strListVal->get(i));
            text->trimSpace();
            strListVal->set(i, text->getBuffer());
        }
    } else if (createValue) {
        igStringObjRef text = igStringObj::_instantiateRefFromPool(getMemoryPool());
        int count = strListVal->getCount();
        if (count != 0) {
            text->set(strListVal->get(0));
        }
        for (int i = 1; i < count; i++) {
            appendValueText(text, ",");
            appendValueText(text, strListVal->get(i));
        }
        setValue(sectionHandle, valueName, text->getBuffer());
    }
    return value != 0;
}

/* Read a boolean value; when it is missing or unreadable, `defaultVal` is returned through `boolVal`
 * and, with `createValue`, written into the registry. */
bool igRegistry::getValue(int sectionHandle, const char *valueName, bool &boolVal, bool defaultVal,
                          bool createValue) {
    bool found = false;
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0 && value->_value->asBool(boolVal)) {
        found = true;
    }
    if (!found) {
        boolVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return found;
}
}
}

/* Parse a flags value: a number (decimal or 0x hex), or names of the enum's values separated by spaces
 * and or-ed together. Leading text that matches `format` up to its `%s` is skipped, and the rest of
 * `format` ends the value. False when part of it is not understood. */
static bool parseEnumFlags(const char *text, unsigned int *value, const igMetaEnum *metaEnum, const char *format) {
    char name[256];
    const char *cursor = text;
    const char *end = text + strlen(text);
    *value = 0;
    bool ok = true;
    while (*cursor && isspace(*cursor)) {
        cursor++;
    }
    while (*cursor && *format && *cursor == *format) {
        cursor++;
        format++;
    }
    if (*format == '%') {
        format++;
        if (*format == 's') {
            format++;
        }
    }
    if (*format != 0) {
        const char *found = strstr(cursor, format);
        if (found != 0) {
            end = found;
        } else {
            ok = false;
        }
    }
    if (isdigit(*cursor)) {
        if (strncmp(text, "0x", 2) == 0) {
            if (sscanf(text, "0x%x", value) == 1) {
                return true;
            }
        } else {
            if (sscanf(text, "%d", value) == 1) {
                return true;
            }
        }
    } else {
        while (*cursor && cursor < end) {
            while (*cursor && isspace(*cursor)) {
                cursor++;
            }
            const char *token = cursor;
            while (*cursor && !isspace(*cursor) && cursor < end) {
                cursor++;
            }
            int length = cursor - token;
            if (*token != 0) {
                if (length > 255) {
                    length = 255;
                }
                strncpy(name, token, length);
                name[length] = 0;
                int flag = 0;
                if (metaEnum->getEnumValue(name, flag) == g_resultSuccess) {
                    *value |= flag;
                } else {
                    ok = false;
                }
            }
        }
    }
    return ok;
}

static inline bool sameChar(int a, int b) { return (char)a == (char)b; }

/* Parse a single enum value the same way: a number, or one value name. */
static bool parseEnumValue(const char *text, int *value, const igMetaEnum *metaEnum, const char *format) {
    char name[260];
    const char *formatCursor = format;
    const char *cursor = text;
    const char *end = text + strlen(text);
    while (*cursor && isspace(*cursor)) {
        cursor++;
    }
    while (*cursor && *formatCursor != 0 && sameChar(*cursor, *formatCursor)) {
        cursor++;
        formatCursor++;
    }
    if (*formatCursor == '%') {
        formatCursor++;
        if (*formatCursor == 's') {
            formatCursor++;
        }
    }
    if (*formatCursor != 0) {
        const char *found = strstr(cursor, formatCursor);
        if (found != 0) {
            end = found;
        } else {
            return false;
        }
    }
    if (isdigit(*cursor)) {
        if (strncmp(text, "0x", 2) == 0) {
            if (sscanf(text, "0x%x", value) == 1) {
                return true;
            }
        } else if (sscanf(text, "%d", value) == 1) {
            return true;
        }
    } else {
        const char *token = cursor;
        while (*cursor && !isspace(*cursor) && cursor < end) {
            cursor++;
        }
        if (*token != 0) {
            int length = cursor - token;
            if (length > 255) {
                length = 255;
            }
            strncpy(name, token, length);
            name[length] = 0;
            if (metaEnum->getEnumValue(name, *value) == g_resultSuccess) {
                return true;
            }
            return false;
        }
    }
    return false;
}

namespace Gap {
namespace Core {

bool igRegistry::getEnumValue(int sectionHandle, const char *valueName, igMetaEnum *metaEnum, int &enumVal,
                              int defaultVal, bool createValue) {
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0) {
        parseEnumValue(value->_value->getBuffer(), &enumVal, metaEnum, "%s");
    } else {
        enumVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, defaultVal);
        }
    }
    return value != 0;
}

bool igRegistry::getFlagsValue(int sectionHandle, const char *valueName, igMetaEnum *metaEnum, unsigned int &flagsVal,
                               unsigned int defaultVal, bool createValue) {
    igRegistryValue *value = findValue(sectionHandle, valueName, false);
    if (value != 0) {
        parseEnumFlags(value->_value->getBuffer(), &flagsVal, metaEnum, "%s");
    } else {
        flagsVal = defaultVal;
        if (createValue) {
            setValue(sectionHandle, valueName, (int)defaultVal);
        }
    }
    return value != 0;
}

igRegistryValue *igRegistry::getRawValue(int index) {
    return _valueTable->get(index);
}

int igRegistry::getRawValueCount() const {
    return _valueTable->getCount();
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, int intVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    value->_value->formatInt(intVal, "%d");
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, float floatVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    value->_value->formatFloat(floatVal, "%f");
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, const char *strVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    value->_value->set(strVal);
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, bool boolVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    value->_value->formatBool(boolVal, false);
    return true;
}

void igRegistry::reset() {
    _additionalSectionNames->removeAll();
    _valueTable->clearAll();
}

/* Read registry text: `[section]` lines open a section, `key = value` lines set values (only new ones
 * unless `replaceDuplicates`), and `#` lines are directives. */
void igRegistry::parseRegistry(igFile *file, bool replaceDuplicates) {
    char line[4096];
    char key[4096];
    char value[4096];

    int lineNum = 0;
    int section = -1;
    while (readLine(file, line, &lineNum)) {
        char equals;
        if (sscanf(line, " %c ", value) <= 0) {
            continue;
        }
        if (value[0] == '#') {
            preProcessLine(file, line, lineNum, replaceDuplicates);
            continue;
        }
        if (sscanf(line, " [ %[_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./\\-] ]", value) == 1) {
            section = findSection(value, true);
            continue;
        }
        int fields = sscanf(line, " %[_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./\\-] %c %[^\r\n]", key, &equals, value);
        if (fields <= 0 || fields == 1) {
            continue;
        }
        if (fields > 1 && equals != '=') {
            continue;
        }
        if (fields == 2) {
            value[0] = 0;
        }
        if (!replaceDuplicates && findValue(section, key, false) != 0) {
            continue;
        }
        setValue(section, key, (const char *)value);
    }
    igRegistry *config = ArkCore->getRegistry();
    bool showQueries = _showQueries;
    config->getValue(igRegistry::SECTION_CORE, "showRegistryQueries", showQueries, showQueries, false);
    _showQueries = showQueries;
    if (_showQueries && config == this) {
        config->getValue(igRegistry::SECTION_CORE, "showRegistryQueries", showQueries, showQueries, false);
    }
}

/* What a line's buffer holds, its end included. */
enum { kLineBufferSize = 4096 };

/* Reads a line without its leading blanks and its comment, which `;` or two slashes start. A backslash at the end joins the
 * next line. False at the end of the file. */
bool igRegistry::readLine(igFile *file, char *buffer, int *lineNum) {
    int character = file->fgetc();
    int previous = 0;
    bool comment = false;
    int length = 0;
    bool hasLine = false;
    bool skippingSpace = true;
    while (character != -1 && character != 0) {
        while (skippingSpace) {
            if (character == ' ' || character == '\t') {
                previous = character;
                character = file->fgetc();
            } else {
                skippingSpace = false;
            }
        }
        if (character == '\r') {
            character = file->fgetc();
            continue;
        }
        if (character != '\n') {
            if (!comment) {
                if (character == ';') {
                    comment = true;
                } else if (character == '/' && previous == '/') {
                    length -= 1; /* the first slash */
                    comment = true;
                } else {
                    if (length < kLineBufferSize - 1) {
                        buffer[length] = character;
                    }
                    length += 1;
                }
            }
        } else {
            if (previous != '\\') {
                break;
            }
            skippingSpace = true;
            *lineNum += 1;
            if (!comment) {
                length -= 1; /* the backslash */
            }
        }
        previous = character;
        character = file->fgetc();
    }
    if (length > 0 || character != -1) {
        hasLine = true;
        *lineNum += 1;
    }
    if (length >= kLineBufferSize) {
        length = kLineBufferSize - 1;
    }
    buffer[length] = 0;
    return hasLine;
}

igRegistryValue *igRegistry::findValue(int sectionHandle, const char *valueName, bool create) {
    int i = 0;
    int freeSlot = -1;
    igSmartPointer<igRegistryValue> value;
    for (; i < _valueTable->getCount(); i++) {
        value = _valueTable->get(i);
        if (value != 0 && sectionHandle == value->_section) {
            if (_valueNameCaseSensitive) {
                if (strcmp(value->_valueName->getBuffer(), valueName) == 0) {
                    return value;
                }
            } else {
                if (igStrcasecmp(value->_valueName->getBuffer(), valueName) == 0) {
                    return value;
                }
            }
        } else if (value == 0 && freeSlot < 0) {
            freeSlot = i;
        }
    }
    if (create) {
        if (freeSlot < 0) {
            freeSlot = _valueTable->getCount();
            _valueTable->setCount(freeSlot * 2);
        }
        value = igRegistryValue::_instantiateRefFromPool(getMemoryPool());
        igRegistryValueList *values = _valueTable;
        values->set(freeSlot, value);
        value->_section = sectionHandle;
        value->_valueName->set(valueName);
        return value;
    }
    return 0;
}

const char *igRegistry::getSectionName(int sectionHandle) {
    if (sectionHandle < STANDARD_SECTIONS) {
        return g_registrySectionNames[sectionHandle];
    }
    return _additionalSectionNames->get(sectionHandle - STANDARD_SECTIONS)->getBuffer();
}

/* An `#include "file"` or `#include <file>` directive: read the named file, relative to this file's
 * directory first, into the registry. Includes nest at most kMaxIncludeDepth deep. */
void igRegistry::preProcessLine(igFile *file, char *lineBuffer, int lineNum, bool replaceDuplicates) {
    char open;
    char close;
    char path[4096];

    if (sscanf(lineBuffer, " # include %c %[^<>\"\n\r] %c", &open, path, &close) != 3) {
        return;
    }
    if (open != '"' && open != '<') {
        return;
    }
    if ((open == '"' && close != '"') || (open == '<' && close != '>')) {
        return;
    }
    if (g_registryIncludeDepth < kMaxIncludeDepth) {
        g_registryIncludeDepth += 1;
        igSmartPointer<igRegistry> include = _instantiateRefFromPool(getMemoryPool());
        bool found = false;
        igStringObjRef directory = igStringObj::_instantiateRefFromPool(getMemoryPool());
        directory->set(file->_fileName.p);
        directory->keepPathFromFileName();
        if (directory->_length != 0) {
            found = include->load(path, directory->getBuffer());
        }
        if (found || include->load(path, "")) {
            merge(include.get(), replaceDuplicates);
        }
        g_registryIncludeDepth -= 1;
    }
}
}
}
