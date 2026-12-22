#ifndef DW4_LUA_IGLUAGLUE_H
#define DW4_LUA_IGLUAGLUE_H

#include "dw4/lua/lua.h"
#include "dw4/lua/Hashed.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igMemory.h"

/* The binding between C++ and Lua: the classes, methods, fields and enums a
 * binding generator describes, each in a hash table, and the tag methods that let scripts reach them. */
namespace Gap {
namespace Lua {

/* The library object: made, it creates the bound classes; released, it deletes them. */
class igLuaGlue : public igObject {
    IG_OBJECT_DEFINE(igLuaGlue)
public:
    virtual void userInstantiate(bool fromPersistentObject) { initialize(); }
    virtual void userRelease() { shutdown(); }

    static void initialize();
    static void shutdown();
    static void initializeLuaState(lua_State *L);
    static igMemoryPool *_MemPool;

    /* functions and tag methods scripts reach */
    static int unm(lua_State *L);
    static int doOperator(lua_State *L);
    static int cast(lua_State *L);
    static int newPeer(lua_State *L);
    static int setglobal(lua_State *L);
    static int getglobal(lua_State *L);
    static int resolveMethod(lua_State *L);
    static int uniqueMethod(lua_State *L);
    static int peer_gettable(lua_State *L);
    static int peer_settable(lua_State *L);

    static int igObject_settable(lua_State *L);
    static int igObject_gettable(lua_State *L);
    static int igObject_gc(lua_State *L);
    static int igObject_constructor(lua_State *L);

    static int non_igObject_settable(lua_State *L);
    static int non_igObject_gettable(lua_State *L);
    static int non_igObject_constructor(lua_State *L);
    static void setMetaField(lua_State *L, igMetaField *mf, igObject &obj, const char *fieldName, int stackIndex);
    /* The C++ object a script table stands for, in its `peer` field; 0 when it has none. */
    static void *isPeer(lua_State *L, int stackIndex);

    class Class;
    class Method;
    class Field;
    class Enum;
    class Type;
    class Value;
    struct Registrar;

    enum TypeEnum {
        kUnknown, kChar, kUnsignedChar, kShort, kUnsignedShort, kInt, kUnsignedInt, kLong, kUnsignedLong, kBool, kEnum,
        kFloat, kDouble, kString, kObject, kVoid, kConstructor, kFunction, kNumTypeEnums
    };
};

/* A value's C++ type, the Lua types a script may pass for it, and the class, meta-object or enum it names. */
class igLuaGlue::Type {
protected:
    friend class Value;
    friend class Method;
    void init();
    int isNumber() const;
    int matchType(lua_State *L, int i, int &depth);
    int checkTagType(int tag, void *val, int &depth);
    static Type getMetaFieldType(igMetaField *mf);
public:
    TypeEnum _type : 8;
    int _numStars : 2;             /* '*' */
    unsigned int _isRef : 1;       /* '&' */
    unsigned int _isConst : 1;
    unsigned int _isStatic : 1;
    unsigned int _tableRef : 1;    /* a table can be passed for '&' */
    unsigned int _tablePeer : 1;   /* a table can be passed as the peer it stands for */
    unsigned int _hasTableRef : 1; /* a table was passed for '&' */
    int _luaType : 16;             /* the accepted Lua types, 1 << LUA_T* each */
    union {
        const char *_enumName;
        igMetaObject *_meta;
    };
    Class *_class;

    enum { kRef = 1, kConst = 2, kStatic = 4 };
    Type() {}
    Type(const char *strings[], unsigned int val);
    Type(int type, int numStars = 0, int refConstStatic = 0, const char *name = 0);
    void *operator new(unsigned int, void *memory) { return memory; }

    enum Owner { kLuaIsOwner, kCxxIsOwner, kUnknownOwner };
    void toLua(lua_State *L, const char *val);
    void toLua(lua_State *L, Owner owner, void *val);
    void pushUserTag(lua_State *L, void *val, Owner owner = kUnknownOwner);
};

/* One argument or result while a method runs. */
class igLuaGlue::Value : public igLuaGlue::Type {
public:
    union {
        signed char _char;
        unsigned char _unsignedChar;
        short _short;
        unsigned short _unsignedShort;
        int _int;
        unsigned int _unsignedInt;
        long long _long;
        unsigned long long _unsignedLong;
        bool _bool;
        float _float;
        double _double;
        const char *_string;
        void *_ptr;
    };

    Value() {}
    Value(Type &type, lua_State *L, int stackIndex);
    void setTableRef(lua_State *L, int stackIndex);
    static int fromLua(lua_State *L, igMetaField *mf, igObject &obj, int stackIndex);
    static bool toLua(lua_State *L, igMetaField *mf, igObject &obj);
    void *operator new(unsigned int, void *memory) { return memory; }
};

/* An enum of a class; its values follow it. */
class igLuaGlue::Enum : public Hashed<igLuaGlue::Enum, 4> {
public:
    class Value : public Hashed<Value, 8> {
    public:
        Enum &_enum;
        const char *_name;
        int _value;

        Value(Enum &owner, const char *name, int value);
        static Value *findValue(const char *val, Class &clss);
        static void deleteValues();
    };
    const char *_name;
    int _numValues;
    Class &_class;

    Enum(const char *name, int numValues, Class &owner);
    static void deleteEnums();
    void operator delete(void *memory) { Gap::Core::igMemory::igFreeToPool(memory, _MemPool); }
};

/* A field, or a global variable, of a class; the class's _getfield and _setfield reach it by its id. */
class igLuaGlue::Field : public igLuaGlue::Type, public Hashed<igLuaGlue::Field, 8> {
public:
    const char *_name;
    Class &_class;
    int _id;

    Field(const char *name, const Type &type, int id, Class &clss);
    static Field *findClassField(Class &clss, const char *name);
    static void deleteFields();
};

/* A class scripts can use. Objects a script made carry _luaIsOwnerTag, those it was handed _cxxIsOwnerTag. The two
 * virtual functions create the class's methods and fields. */
class igLuaGlue::Class : public Hashed<igLuaGlue::Class, 7> {
protected:
    void setParent(Class *parent);
public:
    const char *_name;
    igMetaObject *_meta;
    Class *_parent;
    Class *_child;
    Class *_prev, *_next;
    const char *_parentName;
    int _luaIsOwnerTag;
    int _cxxIsOwnerTag;
    int _classTag;
    int _methodTable;                /* the reference of the Lua table that holds the methods */
    Method *_getOperator;            /* operator[] for getting */
    Method *_setOperator;            /* operator[] for setting */
    lua_CFunction _gcFunc;
    lua_CFunction _setfield;
    lua_CFunction _getfield;
    lua_CFunction _constructor;
    lua_CFunction _peerConstructor;
    Class *_altClass;                /* the array class of an element class */

    Class(const char *name, const char *parentName, lua_CFunction gcFunc = 0, lua_CFunction peerConstructor = 0,
          lua_CFunction getfield = 0, lua_CFunction setfield = 0, lua_CFunction constructor = 0);
    void operator delete(void *memory) { Gap::Core::igMemory::igFreeToPool(memory, _MemPool); }

    int isBaseOfInstance(int tag, int &depth);
    int getInheritanceDepth(Class &child);
    virtual void registerMethods() {}
    virtual void registerFields() {}

    static Class *findClass(const char *name);
    static Class *findClass(int tag);
    static Class *findClass(igMetaObject *meta);
    void registerWithLua(lua_State *L);
    static void deleteClasses();
};

/* A function or method; its argument types follow it. Those of one name and class are linked in a ring. */
class igLuaGlue::Method : public Hashed<igLuaGlue::Method, 8> {
public:
    const char *_name;
    Type _return;
    Class &_class;
    lua_CFunction _cfunc;
    Method *_nextOverride;
    short _id;                       /* negative for a callback */
    unsigned short _numArgs : 12;
    unsigned short _hasThisPtr : 1;
    unsigned short _isUnique : 1;    /* no other method has the name */
    unsigned short _hasRefArg : 1;
    unsigned short _isVirtual : 1;

    Type *getArgs() { return (Type *)(this + 1); }
    bool isConstructor() { return _return._type == kConstructor; }
    bool isCallback() { return _id < 0; }

    Method(lua_CFunction cfunc, int id, const char *name, const Type &ret, Class &clss, int isVirtual, int numArgs = 0);
    void *operator new(unsigned int size, int nargs) {
        return Gap::Core::igMemory::igMallocFromPool(size + nargs * sizeof(Type), _MemPool);
    }
    void operator delete(void *memory) { Gap::Core::igMemory::igFreeToPool(memory, _MemPool); }

    int call(lua_State *L);
    static Method *findMethod(Class &clss, const char *name, bool findCallback = false);
    static Method *findMethod(Method *method, lua_State *L, int firstArg, int lastArg);
    static void updateUniqueness();
    static void registerWithLua(lua_State *L);
    /* Creates the methods the generated tables describe: for each one code word, then its result's and each
     * argument's type code. `virtuals`, if given, receives each virtual method by id. */
    static void createMethods(Class &clss, lua_CFunction memberfunc, lua_CFunction staticfunc, const char *strings[],
                              int numMethods, const unsigned int methods[], Method *virtuals[] = 0);
    static void deleteMethods();
};

/* A static instance has its class created when the binding starts, those of the first pass before the others. */
struct igLuaGlue::Registrar {
    static Registrar *_First;
    enum Pass { kFirstPass, kSecondPass };
    int _pass;
    Class *(*_initFunc)();
    Class *_lwrapper;
    Registrar *_next, *_prev;
    Registrar(Class *(*initFunc)(), Pass pass = kFirstPass);
};
}
}
/* Alchemy's classes are spelled without their namespaces, as everywhere else in the source. */
using Gap::Lua::igLuaGlue;

#endif
