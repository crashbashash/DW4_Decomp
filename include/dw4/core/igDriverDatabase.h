#ifndef DW4_CORE_IGDRIVERDATABASE_H
#define DW4_CORE_IGDRIVERDATABASE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/core/igStringRefListList.h"
#include "dw4/core/igTDataList.h"

namespace Gap {
namespace Core {
/* A text file of driver settings: a block applies when the driver has the property it names, and its assignments go
 * into the registry. 56 bytes. */
class igDriverDatabase : public igObject {
public:
    enum DRIVER_PROPERTY_TYPE { OS, PLATFORM, PLATFORM_VERSION, VENDOR, CHIPSET, DRIVER, CPU_VENDOR, CPU_TYPE, GFX_CAPABILITY, USER_STRING, USER_INT, USER_FLOAT, USER_BOOL, NUM_PROPERTY_TYPES };
    enum SECTION_OVERRIDE_MODE { USE_DEFAULT_SECTION, IGNORE_SETTING };
    enum OPERATOR { OP_EQUAL, OP_GREATER_EQUAL, OP_NOT_EQUAL, OP_NUM_OPERATORS };
    enum DATA_TYPE { DT_STRING, DT_INT, DT_FLOAT, DT_BOOL };
    igSmartPointer<igStringObjList> _currentProperties; /* +8 */
    igSmartPointer<igStringRefListList> _subPropertyNames; /* +12 */
    igSmartPointer<igStringRefListList> _subPropertyValues; /* +16 */
    igSmartPointer<igRegistry> _overrideSource;    /* +20 */
    int _overrideSourceSection;                    /* +24 */
    SECTION_OVERRIDE_MODE _overrideMode;           /* +28 */
    igSmartPointer<igFile> _databaseFile;          /* +32 */
    igSmartPointer<igStringObj> _databaseFileName; /* +36 */
    igSmartPointer<igStringObj> _rawDatabase;      /* +40 */
    int _currentLine;                              /* +44 */
    bool _verbose;                                 /* +48 */
    char _pad49[3];
    const char *_dbIndex;                          /* +52 */
    IG_OBJECT_DEFINE(igDriverDatabase)
    static igMetaEnum *getDRIVER_PROPERTY_TYPEMetaEnum();
    static igMetaEnum *getSECTION_OVERRIDE_MODEMetaEnum();
private:
    static igMetaEnum *DRIVER_PROPERTY_TYPE_Meta;
    static igMetaEnum *SECTION_OVERRIDE_MODE_Meta;
public:
    class Token;
    class Assignment;
    class SettingsToken;
    class PropertyToken;
    typedef igTDataList<Token *> TokenList;
    typedef igTDataList<Assignment *> AssignmentList;
protected:
    static igMetaField *k_currentProperties;
public:
    static igMetaField *k_subPropertyNames;
    static igMetaField *k_subPropertyValues;
    static igMetaField *k_overrideSource;
    static igMetaField *k_overrideSourceSection;
    static igMetaField *k_overrideMode;
    static igMetaField *k_databaseFile;
    static igMetaField *k_databaseFileName;
    static igMetaField *k_rawDatabase;
    static igMetaField *k_currentLine;
    static igMetaField *k_verbose;
    static igMetaField *k_dbIndex;
    static const char *const _propertyTypeNames[NUM_PROPERTY_TYPES];
    static const char *const _operatorStrings[OP_NUM_OPERATORS];
    void readDatabase(igFile *file);
    void readDatabase(const char *dbBuffer);
    bool readLine(igFile *file, char *buffer, int bufferLength);
    bool readLine(const char **dbBuffer, char *buffer, int bufferLength);
    Token *parseToken();
    void applyToken(Token *token, igRegistry *destination, int defaultSectionHandle);
    void applyAssignments(AssignmentList *assignments, igRegistry *destination, int defaultSectionHandle);
    int getSectionMapping(igStringObj *sectionName, igRegistry *destination, int defaultSectionHandle);
    void skipSpace();
    void removeTrailingSpaces(char *str);
    bool readIdentifier(igStringObj *&identifier);
    bool readValue(igStringObj *&value);
    bool readOperator(OPERATOR *op);
    bool readSettingsBlock(SettingsToken *settings);
    bool readPropertyBlock(PropertyToken *properties);
    bool readSubType(igStringObj *&subType);
    DATA_TYPE getPropertyDataType(DRIVER_PROPERTY_TYPE propertyType);
    bool testExpression(DATA_TYPE dataType, const char *leftOperandStr, OPERATOR op, const char *rightOperandStr);
    bool testExpression(const char * leftOperand, OPERATOR op, const char * rightOperand);
    bool testExpression(int leftOperand, OPERATOR op, int rightOperand);
    bool testExpression(float leftOperand, OPERATOR op, float rightOperand);
    bool testExpression(bool leftOperand, OPERATOR op, bool rightOperand);
    virtual void initDefaults();
    virtual void releaseDefaults();
    TokenList *getTokenStream();
    void deleteTokenStream(TokenList *tokenStream);
    void setProperty(DRIVER_PROPERTY_TYPE propertyType, const char *value);
    const char *getProperty(DRIVER_PROPERTY_TYPE propertyType);
    void setSubProperty(DRIVER_PROPERTY_TYPE propertyType, const char *subType, const char *value);
    const char *getSubProperty(DRIVER_PROPERTY_TYPE propertyType, const char *subType);
    void detectAllProperties(igContextList *contexts);
    bool applyInternalSettings(igRegistry *destination, int defaultSectionHandle, bool replaceDuplicates = true);
    bool load(const char *databaseFile = "", const char *path = "");
    bool loadFromMemory(const char *database, const char *description = "");
    void unload();
    bool applySettings(igRegistry *destination, int defaultSectionHandle, bool replaceDuplicates = true);
    static bool detectOperatingSystem(igStringObj *os);
    static bool detectCpuVendor(igStringObj *vendor);
    static bool detectCpuType(igStringObj *cpuType);
};
}
}

namespace Gap {
namespace Core {

/* What a database's text is read into (alchemy-kit_202309 igCore/igDriverDatabase.h; DW4's tokens are plain classes,
 * where the kit's are reflected). A settings token holds assignments for a registry section; a property token holds
 * further tokens, which count when its test of a property does. */
class igDriverDatabase::Token {
public:
    enum { PROPERTY, SETTINGS };

    int _tokenType;

    Token(int tokenType) { _tokenType = tokenType; }
    virtual ~Token() {}

    static void *operator new(unsigned int size, igMemoryPool *pool) { return igMemory::igMallocFromPool(size, pool); }
    static void operator delete(void *memory) { igMemory::operator delete(memory); }
};

/* `_id = _value`, in a settings token. */
class igDriverDatabase::Assignment {
public:
    igStringObj *_id;
    igStringObj *_value;

    Assignment();
    virtual ~Assignment();

    static void *operator new(unsigned int size, igMemoryPool *pool) { return igMemory::igMallocFromPool(size, pool); }
    static void operator delete(void *memory) { igMemory::operator delete(memory); }
};

class igDriverDatabase::SettingsToken : public igDriverDatabase::Token {
public:
    AssignmentList *_assignments;
    igStringObj *_sectionName;   /* empty for the caller's section */

    SettingsToken();
    virtual ~SettingsToken();
};

class igDriverDatabase::PropertyToken : public igDriverDatabase::Token {
public:
    DRIVER_PROPERTY_TYPE _propertyType;
    igStringObj *_property;      /* the value the property is compared with */
    TokenList *_children;
    OPERATOR _operator;
    igStringObj *_subType;       /* null for a property without sub-types */

    PropertyToken(DRIVER_PROPERTY_TYPE propertyType);
    virtual ~PropertyToken();
};
}
}

#endif
