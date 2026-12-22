const char *const g_registrySectionNames[11] = {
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

int g_registryIncludeDepth;

namespace Gap {
namespace Core {

static inline int openPath(igRegistry *self, const igStringObjRef &path) {
    igFile *file = self->_registryFile.p;
    return (int)file->fopen(path->getBuffer(), "r");
}

void igRegistry::initDefaults() {
    igObject::initDefaults();
    _valueTable->setCount(0x100);
}

bool igRegistry::load(const char *registryFile, const char *path) {
    int found;
    igStringRef fileName(registryFile);
    if (fileName.p == 0 || strlen(fileName.p) == 0) {
        fileName = "alchemy.ini";
    }
    found = (int)_registryFile.p->fopen(fileName.p, "r");
    if (found == 0) {
        if (path == 0 || strlen(path) == 0) {
            path = ArkCore->getAlchemyPath();
        }
        if (path != 0 && strlen(path) != 0) {
            igSmartPointer<igFolder> folder(igFolder::_instantiateRefFromPool(getMemoryPool()));
            folder.p->setFolderName(path);
            found = openPath(this, folder.p->getPathToFile(fileName.p));
        }
    }
    if (found == 0) {
        igSmartPointer<igFolder> folder(igFolder::_instantiateRefFromPool(getMemoryPool()));
        folder.p->setFolderName(ArkCore->getApplicationPath());
        found = openPath(this, folder.p->getPathToFile(fileName.p));
    }
    if (found == 0) {
        return false;
    }
    reset();
    parseRegistry(_registryFile, true);
    _registryFile.p->fclose();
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
    int n;
    int i;
    for (i = 0; i < 11; i++) {
        if (igStrcasecmp(sectionName, g_registrySectionNames[i]) == 0) {
            return i;
        }
    }
    n = _additionalSectionNames->_count;
    for (i = 0; i < n; i++) {
        if (igStrcasecmp(sectionName, ((igStringObj **)_additionalSectionNames->_data)[i]->getBuffer()) == 0) {
            return i + 11;
        }
    }
    if (create) {
        igStringObjRef section = igStringObj::_instantiateRefFromPool(getMemoryPool());
        (section.get())->set(sectionName);
        ((igObjectList *)_additionalSectionNames.p)->append(section.get());
        return n + 11;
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
        value->_value->tokenize(',', (igStringRefList *)((::igTDataList<char *> *)strListVal));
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
    if (value != 0 && value->_value->asBool(*(bool *)&boolVal)) {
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
bool igRegistry_ParseEnumFlags(const char *text, unsigned int *value, const igMetaEnum *metaEnum, const char *format) {
    const char *s;
    const char *end;
    bool ok;
    const char *found;
    const char *token;
    int length;
    char name[256];
    int flag;
    s = text;
    end = text + strlen(text);
    *value = 0;
    ok = true;
    while (*s && (_ctype_[*s + 1] & 8)) s++;
    while (*s && *format && *s == *format) {
        s++;
        format++;
    }
    if (*format == '%') {
        format++;
        if (*format == 's') format++;
    }
    if (*format != 0) {
        found = strstr(s, format);
        if (found != 0) end = found;
        else ok = false;
    }
    if ((_ctype_ + 1)[*s] & 4) {
        if (strncmp(text,"0x", 2) == 0) {
            if (sscanf(text,"0x%x", value) == 1) return true;
        } else {
            if (sscanf(text, (const char *)percent_d_7, value) == 1) return true;
        }
    } else {
        while (*s && s < end) {
            while (*s && (_ctype_[*s + 1] & 8)) s++;
            token = s;
            while (*s && !(_ctype_[*s + 1] & 8) && s < end) s++;
            length = s - token;
            if (*token != 0) {
                if (length > 255) length = 255;
                strncpy(name, token, length);
                name[length] = 0;
                flag = 0;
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
static inline int isSpaceChar(char c) { return _ctype_[c + 1] & 8; }

/* Parse a single enum value the same way: a number, or one value name. */
bool igRegistry_ParseEnumValue(const char *text, int *value, const igMetaEnum *metaEnum, const char *format) {
    char name[260];
    const char *end;
    int length;
    const char *token;
    const char *f;
    const char *s;
    f = format;
    s = text;
    end = text + strlen(text);
    while (!(!*s) && isSpaceChar(*s)) {
        s++;
    }
    while (!(!*s) && *f != 0 && sameChar(*s, *f)) {
        s++;
        f++;
    }
    if (*f == '%') {
        f++;
        if (*f == 's') {
            f++;
        }
    }
    if (*f != 0) {
        const char *found = strstr(s, f);
        if (found != 0) {
            end = found;
        } else {
            return false;
        }
    }
    if ((_ctype_ + 1)[*s] & 4) {
        if (strncmp(text,"0x", 2) == 0) {
            if (sscanf(text,"0x%x", value) == 1) {
                return true;
            }
        } else if (sscanf(text, (const char *)percent_d_7, value) == 1) {
            return true;
        }
    } else {
        token = s;
        while (!(!*s) && !isSpaceChar(*s) && s < end) {
            s++;
        }
        if (*token != 0) {
            length = s - token;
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
        igRegistry_ParseEnumValue(value->_value->getBuffer(), &enumVal, metaEnum, (const char *)percent_s);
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
        igRegistry_ParseEnumFlags(value->_value->getBuffer(), &flagsVal, metaEnum, (const char *)percent_s);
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
    if (value == 0) return false;
    ((igStringObj *)((int)value->_value.p))->formatInt(intVal, (const char *)percent_d_7);
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, float floatVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    ((igStringObj *)((int)value->_value.p))->formatFloat(floatVal, "%f");
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, const char *strVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) return false;
    value->_value->set(strVal);
    return true;
}

bool igRegistry::setValue(int sectionHandle, const char *valueName, bool boolVal) {
    igRegistryValue *value = findValue(sectionHandle, valueName, true);
    if (value == 0) {
        return false;
    }
    ((igStringObj *)((int)value->_value.p))->formatBool(boolVal, 0);
    return true;
}

void igRegistry::reset() {
    int n2;
    int j;
    ::igTDataList<igObject *> *l;
    int n1;
    int i;
    igObject *p;

    l = (::igTDataList<igObject *> *)_additionalSectionNames.p;
    n1 = l->_count;
    for (i = 0; i < n1; i++) {
        p = l->_data[i];
        igObject::release(p);
    }
    n2 = l->_count;
    for (j = 0; j < n2; j++) {
        l->_data[j] = 0;
    }
    l->_count = 0;
    _valueTable->clearAll();
}

/* Read registry text: `[section]` lines open a section, `key = value` lines set values (only new ones
 * unless `replaceDuplicates`), and `#` lines are directives. */
void igRegistry::parseRegistry(igFile *file, bool replaceDuplicates) {
    char equals;
    bool showQueries;
    int lineNum;
    char line[4096];
    char key[4096];
    char value[4096];
    int fields;
    int section;
    igRegistry *config;

    lineNum = 0;
    section = -1;
    while (readLine(file, line, &lineNum)) {
        if (sscanf(line," %c ", value) <= 0) {
            continue;
        }
        if (value[0] == '#') {
            preProcessLine(file, line, lineNum, replaceDuplicates);
            continue;
        }
        if (sscanf(line," [ %[_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./\\-] ]", value) == 1) {
            section = findSection(value, true);
            continue;
        }
        fields = sscanf(line," %[_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./\\-] %c %[^\r\n]", key, &equals, value);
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
    config = ArkCore->getRegistry();
    showQueries = _showQueries;
    config->getValue(2, "showRegistryQueries", showQueries, showQueries, false);
    _showQueries = showQueries;
    if (_showQueries != 0 && config == this) {
        config->getValue(2, "showRegistryQueries", showQueries, showQueries, false);
    }
}

bool igRegistry::readLine(igFile *file, char *buffer, int *lineNum) {
    int c = file->fgetc();
    int prev = 0;
    bool comment = false;
    int n = 0;
    bool ret = false;
    bool lead = true;
    while (c != -1 && c != 0) {
        while (lead) {
            if (c == 0x20 || c == 9) { prev = c; c = file->fgetc(); }
            else lead = false;
        }
        if (c == 13) { c = file->fgetc(); continue; }
        if (c != 10) {
            if (!comment) {
                if (c == 0x3B) comment = true;
                else if (c == 0x2F && prev == 0x2F) { n -= 1; comment = true; }
                else {
                    if (n < 0xFFF) buffer[n] = c;
                    n += 1;
                }
            }
        } else {
            if (prev != 0x5C) break;
            lead = true;
            *lineNum += 1;
            if (!comment) n -= 1;
        }
        prev = c;
        c = file->fgetc();
    }
    if (n > 0 || c != -1) {
        ret = true;
        *lineNum += 1;
    }
    if (n >= 0x1000) n = 0xFFF;
    buffer[n] = 0;
    return ret;
}

igRegistryValue *igRegistry::findValue(int sectionHandle, const char *valueName, bool create) {
    int i = 0;
    int freeSlot = -1;
    igSmartPointer<igRegistryValue> value;
    for (; i < _valueTable->getCount(); i++) {
        value = _valueTable->get(i);
        if (value != 0 && sectionHandle == value->_section) {
            if (_valueNameCaseSensitive != 0) {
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
        igRegistryValueList *values;
        if (freeSlot < 0) {
            freeSlot = _valueTable->getCount();
            _valueTable->setCount(freeSlot * 2);
        }
        value = igRegistryValue::_instantiateRefFromPool(getMemoryPool());
        values = _valueTable;
        values->set(freeSlot, value);
        value->_section = sectionHandle;
        value->_valueName->set(valueName);
        return value;
    }
    return 0;
}

const char *igRegistry::getSectionName(int sectionHandle) {
    if (sectionHandle < 11) {
        return g_registrySectionNames[sectionHandle];
    }
    return ((igStringObj **)_additionalSectionNames->_data)[sectionHandle - 11]->getBuffer();
}

/* An `#include "file"` or `#include <file>` directive: read the named file, relative to this file's
 * directory first, into the registry. Includes nest at most 12 deep. */
void igRegistry::preProcessLine(igFile *file, char *lineBuffer, int lineNum, bool replaceDuplicates) {
    char open;
    char close;
    char path[4096];
    int found;

    if (sscanf(lineBuffer," # include %c %[^<>\"\n\r] %c", &open, path, &close) != 3) {
        return;
    }
    if (open != '"' && open != '<') return;
    if ((open == '"' && close != '"') || (open == '<' && close != '>')) return;
    if (g_registryIncludeDepth < 12) {
        g_registryIncludeDepth += 1;
        igSmartPointer<igRegistry> include = _instantiateRefFromPool(getMemoryPool());
        found = 0;
        igStringObjRef directory = igStringObj::_instantiateRefFromPool(getMemoryPool());
        (directory.get())->set(file->_fileName.p);
        (directory.get())->keepPathFromFileName();
        if (directory.get()->_length != 0) {
            igRegistry *target = include.get();
            found = target->load(path, directory->getBuffer()) & 0xFF;
        }
        if (found != 0 || include.get()->load(path, "")) {
            merge(include.get(), replaceDuplicates);
        }
        g_registryIncludeDepth -= 1;
    }
}
}
}

int igReportNotice(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kNotice, format, args);
}

int igReportDetail(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kDetail, format, args);
}

int igReportInfo(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kInfo, format, args);
}

int igReportError(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kError, format, args);
}

int igReportWarning(const char *format, ...) {
    va_list args;
    va_start(args, format);
    return Gap::Core::igReportHandler::reportVaList(Gap::Core::igReportHandler::kWarning, format, args);
}

namespace Gap {
namespace Core {

igReportHandler::ReportType igReportHandler::_ReportLevel = igReportHandler::kInfo;
bool igReportHandler::_AssertOnErrors = true;

/* Prints a report the level lets through: the first four kinds to standard error, the rest to standard output. */
int igReportHandler::defaultReportHandler(ReportType reportType, const char *reportString) {
    const char *typeName;
    if (_ReportLevel < reportType) {
        return IG_REPORT_RETURN_CONTINUE;
    }
    typeName = "UNKNOWN";
    switch (reportType) {
    case kInternalError: typeName = "INTERNAL ERROR"; break;
    case kError: typeName = "ERROR"; break;
    case kWarning: typeName = "WARNING"; break;
    case kDeprecated: typeName = "DEPRECATION"; break;
    case kNotice: typeName = "NOTICE"; break;
    case kInfo: typeName = "INFO"; break;
    case kDetail: typeName = "DETAIL"; break;
    }
    if (reportType < kNotice) {
        igOutput::toStandardError("%s: %s\n", typeName, reportString);
        igOutput::flushStandardError();
    } else {
        IG_PRINTF(("%s: %s\n", typeName, reportString));
        return IG_REPORT_RETURN_CONTINUE;
    }
    igOutput::toStandardError("No stack trace available in this build.\n");
    igOutput::flushStandardError();
    if (_AssertOnErrors) {
        if (reportType == kInternalError || reportType == kError) return IG_REPORT_RETURN_DEBUG;
    }
    return IG_REPORT_RETURN_CONTINUE;
}

igReportHandler::igReportHandlerFunction *igReportHandler::_Handler = igReportHandler::defaultReportHandler;

int igReportHandler::reportVaList(ReportType reportType, const char *format, va_list ap) {
    char message[4096];
    int length;

    if (_Handler == 0) {
        return IG_REPORT_RETURN_CONTINUE;
    }
    length = vsnprintf(message, sizeof(message), format, ap);
    if (length < 0 || length >= (int)sizeof(message)) {
        message[sizeof(message) - 1] = 0;
    }
    return _Handler(reportType, message);
}

static inline igMemoryPool *stringPool() {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    if (g_useOwnerAllocator != 0) {
        return current;
    }
    return igGetMemoryPool(kIGMemoryPoolHandleString);
}

bool igReportHandler::_CoreInited;

/* Reads the two settings the registry file has for the reports. */
void igReportHandler::checkIniFile() {
    _CoreInited = true;
    igRegistry *registry = ArkCore->getRegistry();
    if (registry != 0) {
        registry->getValue(2, "assertOnErrors", _AssertOnErrors, true, false);
        igStringObj *level = igStringObj::_instantiateFromPool(stringPool());
        if (registry->getValue(2, "defaultReportLevel", *(igStringObjRef *)&level, "", false)) {
            const char *name = level->getBuffer();
            if (strcmp(name, "kDetail") == 0) {
                _ReportLevel = kDetail;
            } else if (strcmp(name, "kInfo") == 0) {
                _ReportLevel = kInfo;
            } else if (strcmp(name, "kNotice") == 0) {
                _ReportLevel = kNotice;
            } else if (strcmp(name, "kWarning") == 0) {
                _ReportLevel = kWarning;
            } else if (strcmp(name, "kError") == 0) {
                _ReportLevel = kError;
            }
        }
        igObject::release(level);
    }
}

void igReportHandler::arkCoreExit() {
    _Handler = defaultReportHandler;
    _CoreInited = false;
    _ReportLevel = kInfo;
}
}
}

namespace Gap {
namespace Core {

igSmartPointer<igDirectory> igResource::getDirectory(const char *name) {
    if (strcmp(name, "igImageDirectory") == 0) {
        return igSmartPointer<igDirectory>(getImageDirectory(), kRetainReference);
    }
    return igSmartPointer<igDirectory>(_directoryList->search((igStringMetaField *)igDirectory::k_name, name), kRetainReference);
}

void igResource::appendDirectory(igDirectory *directory)
{
    _directoryList->append(directory);
}

void igResource::addAlignmentPair(const char *name, int value) {
    if (_alignmentStrings.p == 0) {
        _alignmentStrings = igSmartPointer<igStringObjList>(igStringObjList::_instantiateRefFromPool(getMemoryPool()));
        _alignmentValues = igSmartPointer<igIntList>(igIntList::_instantiateRefFromPool(getMemoryPool()));
    }
    igSmartPointer<igStringObj> entry = igStringObj::_instantiateRefFromPool(getMemoryPool());
    entry->set(name);
    ((igObjectList *)_alignmentStrings.p)->append(entry.p);
    _alignmentValues->append(value);
}

igDirectory *igResource::getImageDirectory() {
    if (_imageDirectory.p == 0) {
        _imageDirectory = igSmartPointer<igDirectory>(igDirectory::_instantiateRefFromPool(getMemoryPool()));
        _imageDirectory->setName("igImageDirectory");
        _imageDirectory->setManagingResource(this);
        appendDirectory(_imageDirectory);
    }
    fflush(_impure_ptr->_stdout);
    return _imageDirectory;
}
}
}

void igResource_AsyncLoadThreadProc(int *result, igDirectory *file) {
    igResource *resource;

    if (file == 0) {
        *result = g_resultFailure.v;
    } else {
        resource = file->_managingResource;
        if (file->_loadedRefCount > 1) {
            resource->doLoad((igIGBFile *)file);
            resource->unload(file->_name.p);
        }
        *result = g_resultSuccess.v;
    }
}

