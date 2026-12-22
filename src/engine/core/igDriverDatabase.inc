namespace Gap {
namespace Core {
const char *const igDriverDatabase::_propertyTypeNames[13] = {
    "OS",
    "PLATFORM",
    "PLATFORM_VERSION",
    "VENDOR",
    "CHIPSET",
    "DRIVER",
    "CPU_VENDOR",
    "CPU_TYPE",
    "GFX_CAPABILITY",
    "USER_STRING",
    "USER_INT",
    "USER_FLOAT",
    "USER_BOOL"
};
const char *const igDriverDatabase::_operatorStrings[3] = { "=", ">=", "!=" };

/* Reads the verbose flag from the registry and gives each property an empty value. */
void igDriverDatabase::initDefaults()
{
    bool verbose;
    igObject::initDefaults();
    ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, "driverDatabaseVerbose", verbose, _verbose, true);
    _verbose = verbose;
    _currentProperties->setCount(NUM_PROPERTY_TYPES);
    _subPropertyNames->setCount(NUM_PROPERTY_TYPES);
    _subPropertyValues->setCount(NUM_PROPERTY_TYPES);
    for (int i = 0; i < NUM_PROPERTY_TYPES; i++) {
        igSmartPointer<igStringObj> property = igStringObj::_instantiateRefFromPool(getMemoryPool());
        _currentProperties->set(i, property);
    }
}

void igDriverDatabase::releaseDefaults()
{
    unload();
    igObject::releaseDefaults();
}

void igDriverDatabase::setProperty(DRIVER_PROPERTY_TYPE propertyType, const char *value)
{
    _currentProperties->get(propertyType)->set(value);
}

const char *igDriverDatabase::getProperty(DRIVER_PROPERTY_TYPE propertyType)
{
    return _currentProperties->get(propertyType)->getBuffer();
}
}
}

typedef igSmartPointer<igObjectList> igObjectListRef;

namespace Gap {
namespace Core {
/* The lists of a property's sub-types and their values are made with its first one. */
void igDriverDatabase::setSubProperty(DRIVER_PROPERTY_TYPE propertyType, const char *subType, const char *value)
{
    igSmartPointer<igStringRefList> names;
    igSmartPointer<igStringRefList> values;
    if (_subPropertyNames->get(propertyType) == 0) {
        names = igStringRefList::_instantiateRefFromPool(getMemoryPool());
        values = igStringRefList::_instantiateRefFromPool(getMemoryPool());
        _subPropertyNames->set(propertyType, names);
        _subPropertyValues->set(propertyType, values);
    } else {
        names = _subPropertyNames->get(propertyType);
        values = _subPropertyValues->get(propertyType);
    }
    int index = names->find(subType);
    if (index >= 0) {
        values->set(index, value);
    } else {
        names->append(subType);
        values->append(value);
    }
}

const char *igDriverDatabase::getSubProperty(DRIVER_PROPERTY_TYPE propertyType, const char *subType)
{
    igSmartPointer<igStringRefList> names;
    igSmartPointer<igStringRefList> values;
    if (_subPropertyNames->get(propertyType) == 0) {
        return 0;
    }
    names = _subPropertyNames->get(propertyType);
    values = _subPropertyValues->get(propertyType);
    int index = names->find(subType);
    if (index >= 0) {
        return values->get(index);
    }
    return 0;
}

void igDriverDatabase::detectAllProperties(igContextList *contexts)
{
    igSmartPointer<igStringObj> property = igStringObj::_instantiateRefFromPool(getMemoryPool());
    if (detectOperatingSystem(property)) {
        setProperty(OS, property->getBuffer());
    }
    if (detectCpuVendor(property)) {
        setProperty(CPU_VENDOR, property->getBuffer());
    }
    if (detectCpuType(property)) {
        setProperty(CPU_TYPE, property->getBuffer());
    }
    if (contexts == 0 || contexts->getCount() == 0) {
        return;
    }
    for (int i = 0; i < contexts->getCount(); i++) {
        ((igVisualContext *)contexts->get(i))->detectDriverDatabaseProperties(this);
    }
}

/* Looks for the file as named, then under `path` (the Alchemy path when it is empty), then under the application's
 * path. */
bool igDriverDatabase::load(const char *databaseFile, const char *path)
{
    igStringRef name(databaseFile);
    if (name == 0 || strlen(name) == 0) {
        name = "drivers.ini";
    }
    _databaseFile = igFile::_instantiateRefFromPool(getMemoryPool());
    igFile *opened = _databaseFile->fopen(name, "r");
    if (opened == 0) {
        if (path == 0 || strlen(path) == 0) {
            path = ArkCore->getAlchemyPath();
        }
        if (path != 0 && strlen(path) != 0) {
            igSmartPointer<igFolder> folder = igFolder::_instantiateRefFromPool(getMemoryPool());
            folder->setFolderName(path);
            opened = _databaseFile->fopen(folder->getPathToFile(name)->getBuffer(), "r");
        }
    }
    if (opened == 0) {
        igSmartPointer<igFolder> folder = igFolder::_instantiateRefFromPool(getMemoryPool());
        folder->setFolderName(ArkCore->getApplicationPath());
        opened = _databaseFile->fopen(folder->getPathToFile(name)->getBuffer(), "r");
    }
    if (opened == 0) {
        _databaseFile = 0;
        return false;
    }
    _databaseFileName->set(opened->_fileName);
    readDatabase(_databaseFile);
    _databaseFile->fclose();
    _databaseFile = 0;
    return true;
}

bool igDriverDatabase::loadFromMemory(const char *database, const char *description)
{
    if (database == 0) {
        return false;
    }
    _databaseFileName->set(description);
    readDatabase(database);
    return true;
}

void igDriverDatabase::unload()
{
    _rawDatabase->removeAll();
}

igDriverDatabase::TokenList *igDriverDatabase::getTokenStream()
{
    Token *token;
    TokenList *tokenStream = (TokenList *)TokenList::_instantiateFromPool(getMemoryPool());
    _currentLine = 1;
    _dbIndex = _rawDatabase->getBuffer();
    do {
        token = parseToken();
        if (token != 0) {
            tokenStream->append(token);
        }
    } while (token != 0);
    return tokenStream;
}

void igDriverDatabase::deleteTokenStream(TokenList *tokenStream)
{
    for (int i = 0; i < tokenStream->getCount(); i++) {
        delete tokenStream->get(i);
        tokenStream->set(i, 0);
    }
    tokenStream->release();
}

/* Whether the whole database could be read. */
bool igDriverDatabase::applySettings(igRegistry *destination, int defaultSectionHandle, bool replaceDuplicates)
{
    igSmartPointer<igRegistry> settings = igRegistry::_instantiateRefFromPool(getMemoryPool());
    TokenList *tokenStream = getTokenStream();
    for (int i = 0; i < tokenStream->getCount(); i++) {
        applyToken(tokenStream->get(i), settings, defaultSectionHandle);
    }
    destination->merge(settings, replaceDuplicates);
    bool complete = *_dbIndex == 0;
    deleteTokenStream(tokenStream);
    unload();
    return complete;
}

/* igVisualContext calls it after applySettings and does not look at the answer. By its name it would apply settings built into the
 * library; this version has none. */
bool igDriverDatabase::applyInternalSettings(igRegistry *destination, int defaultSectionHandle, bool replaceDuplicates)
{
    return true;
}

/* A ';' starts a comment that runs to the end of the line. */
void igDriverDatabase::readDatabase(igFile *file)
{
    char line[4096];
    unload();
    while (readLine(file, line, sizeof(line))) {
        for (char *c = line; *c != 0; c++) {
            if (*c == ';') {
                *c = '\n';
                c[1] = 0;
                break;
            }
        }
        _rawDatabase->append(line);
    }
}

void igDriverDatabase::readDatabase(const char *dbBuffer)
{
    char line[4096];
    unload();
    while (readLine(&dbBuffer, line, sizeof(line))) {
        for (char *c = line; *c != 0; c++) {
            if (*c == ';') {
                *c = '\n';
                c[1] = 0;
                break;
            }
        }
        _rawDatabase->append(line);
    }
}

bool igDriverDatabase::detectOperatingSystem(igStringObj *os)
{
    os->set("psx2");
    return true;
}

bool igDriverDatabase::detectCpuVendor(igStringObj *vendor)
{
    vendor->set("mips");
    return true;
}

bool igDriverDatabase::detectCpuType(igStringObj *cpuType)
{
    cpuType->set("psx2");
    return true;
}

/* Reads a line, cut to the buffer's length; false at the end of the file. */
bool igDriverDatabase::readLine(igFile *file, char *buffer, int bufferLength)
{
    int character = file->fgetc();
    int length = 0;
    while (character != -1 && character != '\n' && character != '\r' && character != 0) {
        if (length < bufferLength - 2) {
            buffer[length] = character;
        }
        character = file->fgetc();
        length++;
    }
    if (length > bufferLength - 2) {
        length = bufferLength - 2;
    }
    buffer[length] = '\n';
    buffer[length + 1] = 0;
    return length > 0 || character != -1;
}

/* The same from text in memory, moving `*dbBuffer` past the line. A bug of the original: past the end too, so after a last
 * line without a line break it reads on behind the text. */
bool igDriverDatabase::readLine(const char **dbBuffer, char *buffer, int bufferLength)
{
    int length = 0;
    int character = *(*dbBuffer)++;
    while (character != '\n' && character != '\r' && character != 0) {
        if (length < bufferLength - 2) {
            buffer[length] = character;
        }
        length++;
        character = *(*dbBuffer)++;
    }
    if (length > bufferLength - 2) {
        length = bufferLength - 2;
    }
    buffer[length] = '\n';
    buffer[length + 1] = 0;
    return length > 0 || character != 0;
}

/* The next settings block or property test, null at the end of the text or where it cannot be read. */
igDriverDatabase::Token *igDriverDatabase::parseToken()
{
    igStringObj *identifier = 0;
    Token *token = 0;
    int i;
    skipSpace();
    if (*_dbIndex == 0) {
        return 0;
    }
    if (readIdentifier(identifier)) {
        if (strcmp(identifier->getBuffer(), "SETTINGS") == 0) {
            SettingsToken *settings = new (getMemoryPool()) SettingsToken;
            if (readSettingsBlock(settings)) {
                token = settings;
            } else {
                delete settings;
            }
        } else {
            int propertyType = -1;
            bool found = false;
            for (i = 0; i < NUM_PROPERTY_TYPES; i++) {
                const char *name = _propertyTypeNames[i];
                if (strcmp(identifier->getBuffer(), name) == 0) {
                    propertyType = i;
                    found = true;
                    break;
                }
            }
            if (found) {
                PropertyToken *properties = new (getMemoryPool()) PropertyToken((DRIVER_PROPERTY_TYPE)propertyType);
                if (readPropertyBlock(properties)) {
                    token = properties;
                } else {
                    delete properties;
                }
            }
        }
        identifier->release();
    }
    return token;
}

/* A settings token writes its assignments into the section it names; a property token applies its children when its
 * test holds. */
void igDriverDatabase::applyToken(Token *token, igRegistry *destination, int defaultSectionHandle)
{
    int i;
    if (token->_tokenType == Token::SETTINGS) {
        SettingsToken *settings = (SettingsToken *)token;
        int section = getSectionMapping(settings->_sectionName, destination, defaultSectionHandle);
        if (section != -1) {
            applyAssignments(settings->_assignments, destination, section);
        }
    } else {
        PropertyToken *property = (PropertyToken *)token;
        const char *value;
        if (property->_subType != 0 && !property->_subType->isEmpty()) {
            value = getSubProperty(property->_propertyType, property->_subType->getBuffer());
        } else {
            value = getProperty(property->_propertyType);
        }
        bool holds;
        if (value == 0 || strlen(value) == 0) {
            holds = false;
        } else {
            holds = testExpression(getPropertyDataType(property->_propertyType), value, property->_operator,
                                   property->_property->getBuffer());
        }
        if (holds) {
            for (i = 0; i < property->_children->getCount(); i++) {
                applyToken(property->_children->get(i), destination, defaultSectionHandle);
            }
        }
    }
}

/* Writes each key/value pair into the registry section. What the key held before is read first and not used. */
void igDriverDatabase::applyAssignments(AssignmentList *assignments, igRegistry *destination, int defaultSectionHandle)
{
    igSmartPointer<igStringObj> present = igStringObj::_instantiateRefFromPool(getMemoryPool());
    for (int i = 0; i < assignments->getCount(); i++) {
        Assignment *assignment = assignments->get(i);
        destination->getValue(defaultSectionHandle, assignment->_id->getBuffer(), present, "", false);
        destination->setValue(defaultSectionHandle, assignment->_id->getBuffer(), assignment->_value->getBuffer());
    }
}

/* The section `sectionName` stands for, by way of the override source when there is one; -1 when the setting is to be
 * ignored. */
int igDriverDatabase::getSectionMapping(igStringObj *sectionName, igRegistry *destination, int defaultSectionHandle)
{
    if (sectionName->isEmpty()) {
        if (_overrideMode == IGNORE_SETTING) {
            return -1;
        }
        return defaultSectionHandle;
    }
    igSmartPointer<igStringObj> mapping = igStringObj::_instantiateRefFromPool(getMemoryPool());
    if (_overrideSource == 0) {
        mapping->set(*sectionName);
    } else if (_overrideSource->getValue(_overrideSourceSection, sectionName->getBuffer(), mapping, sectionName->getBuffer(), false) == false
               && _overrideMode == IGNORE_SETTING) {
        return -1;
    }
    return destination->findSection(mapping->getBuffer(), true);
}

void igDriverDatabase::skipSpace()
{
    char character;
    while (isspace(character = *_dbIndex)) {
        if (character == '\n') {
            _currentLine++;
        }
        _dbIndex++;
    }
}

void igDriverDatabase::removeTrailingSpaces(char *str)
{
    int i = strlen(str) - 1;
    while (i >= 0 && isspace(str[i])) {
        str[i] = 0;
        i--;
    }
}

bool igDriverDatabase::readIdentifier(igStringObj *&identifier)
{
    char text[4096];
    bool found = false;
    skipSpace();
    if (sscanf(_dbIndex, "%[_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./\\-]", text) == 1) {
        _dbIndex += strlen(text);
        identifier = igStringObj::_instantiateFromPool(getMemoryPool());
        identifier->set(text);
        found = true;
    }
    return found;
}

bool igDriverDatabase::readValue(igStringObj *&value)
{
    char text[4096];
    bool found = false;
    skipSpace();
    if (sscanf(_dbIndex, "%[^\r\n{};]", text) == 1) {
        _dbIndex += strlen(text);
        removeTrailingSpaces(text);
        value = igStringObj::_instantiateFromPool(getMemoryPool());
        value->set(text);
        found = true;
    }
    return found;
}

bool igDriverDatabase::readOperator(OPERATOR *op)
{
    char text[4096];
    bool found = false;
    skipSpace();
    if (sscanf(_dbIndex, "%[=<>!]", text) == 1) {
        _dbIndex += strlen(text);
        for (int i = 0; i < OP_NUM_OPERATORS; i++) {
            if (strcmp(text, _operatorStrings[i]) == 0) {
                *op = (OPERATOR)i;
                found = true;
                break;
            }
        }
    }
    return found;
}

/* An optional section name in parentheses, then the assignments between braces. */
bool igDriverDatabase::readSettingsBlock(SettingsToken *settings)
{
    igStringObj *id = 0;
    igStringObj *value = 0;
    igStringObj *sectionName = 0;
    OPERATOR operation = OP_EQUAL;
    skipSpace();
    if (readSubType(sectionName)) {
        settings->_sectionName->set(*sectionName);
        sectionName->release();
        sectionName = 0;
    }
    skipSpace();
    if (*_dbIndex != '{') {
        return false;
    }
    _dbIndex++;
    skipSpace();
    while (*_dbIndex != '}' && *_dbIndex != 0) {
        if (!readIdentifier(id)) {
            return false;
        }
        if (!readOperator(&operation)) {
            id->release();
            id = 0;
            return false;
        }
        if (!readValue(value)) {
            id->release();
            id = 0;
            return false;
        }
        skipSpace();
        Assignment *assignment = new (getMemoryPool()) Assignment;
        assignment->_id->set(*id);
        assignment->_value->set(*value);
        settings->_assignments->append(assignment);
        id->release();
        id = 0;
        value->release();
        value = 0;
    }
    if (*_dbIndex != '}') {
        return false;
    }
    _dbIndex++;
    return true;
}

/* An optional sub-type in parentheses, the test's operator and value, then the tokens between braces. */
bool igDriverDatabase::readPropertyBlock(PropertyToken *properties)
{
    OPERATOR operation = OP_EQUAL;
    igStringObj *value = 0;
    readSubType(properties->_subType);
    if (!readOperator(&operation)) {
        return false;
    }
    properties->_operator = operation;
    if (!readValue(value)) {
        return false;
    }
    properties->_property->set(*value);
    value->release();
    value = 0;
    skipSpace();
    if (*_dbIndex != '{') {
        return false;
    }
    _dbIndex++;
    skipSpace();
    while (*_dbIndex != '}' && *_dbIndex != 0) {
        Token *child = parseToken();
        if (child == 0) {
            break;
        }
        properties->_children->append(child);
        skipSpace();
    }
    if (*_dbIndex != '}') {
        return false;
    }
    _dbIndex++;
    return true;
}

/* A word in parentheses; the character after it is skipped unread. */
bool igDriverDatabase::readSubType(igStringObj *&subType)
{
    skipSpace();
    if (*_dbIndex != '(') {
        return false;
    }
    _dbIndex++;
    if (!readIdentifier(subType)) {
        return false;
    }
    skipSpace();
    _dbIndex++;
    return true;
}

igDriverDatabase::DATA_TYPE igDriverDatabase::getPropertyDataType(DRIVER_PROPERTY_TYPE propertyType)
{
    switch (propertyType) {
    case GFX_CAPABILITY:
    case USER_INT:
        return DT_INT;
    case USER_FLOAT:
        return DT_FLOAT;
    case USER_BOOL:
        return DT_BOOL;
    case USER_STRING:
    default:
        return DT_STRING;
    }
}

/* Both operands are read as the data type first; one that cannot be read makes the test fail. */
bool igDriverDatabase::testExpression(DATA_TYPE dataType, const char *leftOperandStr, OPERATOR op, const char *rightOperandStr)
{
    bool result;
    switch (dataType) {
    case DT_INT: {
        int left = 0;
        int right = 0;
        if (sscanf(leftOperandStr, " %i ", &left) != 1) return false;
        if (sscanf(rightOperandStr, " %i ", &right) != 1) return false;
        result = testExpression(left, op, right);
        break;
    }
    case DT_FLOAT: {
        float left = 0;
        float right = 0;
        if (sscanf(leftOperandStr, " %f ", &left) != 1) return false;
        if (sscanf(rightOperandStr, " %f ", &right) != 1) return false;
        result = testExpression(left, op, right);
        break;
    }
    case DT_BOOL: {
        bool left = false;
        bool right = false;
        igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(getMemoryPool());
        text->set(leftOperandStr);
        if (!text->asBool(left)) return false;
        text->set(rightOperandStr);
        if (!text->asBool(right)) return false;
        result = testExpression(left, op, right);
        break;
    }
    case DT_STRING:
    default:
        result = testExpression(leftOperandStr, op, rightOperandStr);
        break;
    }
    return result;
}

/* For strings, OP_GREATER_EQUAL holds when the left one begins with the right one. */
bool igDriverDatabase::testExpression(const char *leftOperand, OPERATOR op, const char *rightOperand)
{
    switch (op) {
    case OP_EQUAL:
        return strcasecmp(leftOperand, rightOperand) == 0;
    case OP_GREATER_EQUAL:
        return strncasecmp(leftOperand, rightOperand, strlen(rightOperand)) == 0;
    case OP_NOT_EQUAL:
        return strcasecmp(leftOperand, rightOperand) != 0;
    default:
        return false;
    }
}

bool igDriverDatabase::testExpression(int leftOperand, OPERATOR op, int rightOperand)
{
    switch (op) {
    case OP_EQUAL:
        return leftOperand == rightOperand;
    case OP_GREATER_EQUAL:
        return leftOperand >= rightOperand;
    case OP_NOT_EQUAL:
        return leftOperand != rightOperand;
    default:
        return false;
    }
}

bool igDriverDatabase::testExpression(float leftOperand, OPERATOR op, float rightOperand)
{
    switch (op) {
    case OP_EQUAL:
        return leftOperand == rightOperand;
    case OP_GREATER_EQUAL:
        return leftOperand >= rightOperand;
    case OP_NOT_EQUAL:
        return leftOperand != rightOperand;
    }
    return false;
}

bool igDriverDatabase::testExpression(bool leftOperand, OPERATOR op, bool rightOperand)
{
    switch (op) {
    case OP_EQUAL:
        return leftOperand == rightOperand;
    case OP_GREATER_EQUAL:
        break;
    case OP_NOT_EQUAL:
        return leftOperand != rightOperand;
    }
    return false;
}

/* The pool a token's list comes from. */
static inline igMemoryPool *tokenListPool()
{
    if (g_useOwnerAllocator) {
        return igGetMemoryPool(kIGMemoryPoolHandleCurrent);
    }
    return igGetMemoryPool(kIGMemoryPoolHandleList);
}

igDriverDatabase::Assignment::Assignment()
{
    _id = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
    _value = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
}

igDriverDatabase::Assignment::~Assignment()
{
    _id->release();
    _id = 0;
    _value->release();
    _value = 0;
}

igDriverDatabase::SettingsToken::SettingsToken() : Token(SETTINGS)
{
    _assignments = (AssignmentList *)AssignmentList::_instantiateFromPool(tokenListPool());
    _sectionName = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
}

igDriverDatabase::SettingsToken::~SettingsToken()
{
    for (int i = 0; i < _assignments->getCount(); i++) {
        delete _assignments->get(i);
        _assignments->set(i, 0);
    }
    _assignments->release();
    _assignments = 0;
    _sectionName->release();
    _sectionName = 0;
}

igDriverDatabase::PropertyToken::PropertyToken(DRIVER_PROPERTY_TYPE propertyType) : Token(PROPERTY)
{
    _propertyType = propertyType;
    _operator = OP_EQUAL;
    _subType = 0;
    _property = igStringObj::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
    _children = (TokenList *)TokenList::_instantiateFromPool(tokenListPool());
}

igDriverDatabase::PropertyToken::~PropertyToken()
{
    _property->release();
    _property = 0;
    if (_subType != 0) {
        _subType->release();
        _subType = 0;
    }
    for (int i = 0; i < _children->getCount(); i++) {
        delete _children->get(i);
        _children->set(i, 0);
    }
    _children->release();
    _children = 0;
}
}
}
