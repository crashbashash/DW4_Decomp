#ifndef DW4_IGDRIVERDATABASE_H
#define DW4_IGDRIVERDATABASE_H

#include "dw4/support/reflected.h"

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

    static void *operator new(unsigned int size, igMemoryPoolView *pool) { return Memory_AllocateBufferDirect(size, pool); }
    static void operator delete(void *memory) { Memory_FreeBufferAliasB(memory); }
};

/* `_id = _value`, in a settings token. */
class igDriverDatabase::Assignment {
public:
    igStringObj *_id;
    igStringObj *_value;

    Assignment();
    virtual ~Assignment();

    static void *operator new(unsigned int size, igMemoryPoolView *pool) { return Memory_AllocateBufferDirect(size, pool); }
    static void operator delete(void *memory) { Memory_FreeBufferAliasB(memory); }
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
