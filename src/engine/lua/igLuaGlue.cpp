/* The binding between C++ and Lua: what a binding generator describes, made reachable from scripts. */
#include "src/engine/lua/LuaLibrary.h"

#pragma push
#pragma readonly_strings on
int g_luaObjectTag = LUA_UNMADETAG;
int g_luaMetaObjectTag = LUA_UNMADETAG;
int g_luaReservedTag = LUA_UNMADETAG;
/* The tag method each operator binds, by setOperator's index. */
const char *g_luaOperatorEvents[] = {"add", "sub", "mul", "div", "pow", "unm", "lt", "ctor"};

igMemoryPoolView *igLuaGlue::_MemPool;
Gap::Core::igIntList *g_luaObjectTags;
igLuaGlue::Class *g_luaArrayClasses[igLuaGlue::kNumTypeEnums];
igLuaGlue::Class *g_luaGlobalClass;
igLuaGlue::Registrar *igLuaGlue::Registrar::_First;
int g_luaClassesAwaitingBase;

/* Hands out the pools of the memory context in use; slot 21 gives the one for blocks of a size. */
class MemoryContextPools {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual igMemoryPoolView *getPool(int size);
};

namespace Gap {
namespace Lua {

static void setGlobalUserdata(lua_State *L, const char *name, void *object, int tag) {
    lua_getglobals(L);
    lua_pushstring(L, name);
    lua_pushusertag(L, object, tag);
    lua_rawset(L, -3);
    lua_settop(L, -2);
}

igLuaGlue::Registrar::Registrar(Class *(*initFunc)(), Pass pass)
{
    _pass = pass;
    _initFunc = initFunc;
    _next = _First;
    _prev = 0;
    if (_First != 0)
        _First->_prev = this;
    _First = this;
}

/* A type code of a binding table: kind in bits 0-4, indirection in 5-6, three flags in 7-9 and the
 * index of the class name in the rest. */
igLuaGlue::Type::Type(const char *strings[], unsigned int val)
{
    *this = Type(val & 0x1f, (val >> 5) & 3, (val >> 7) & 7, strings[(val >> 10) & 0x3fffff]);
}

/* An object names its class (an object of a class the binding does not know keeps only the meta-object), a pointer to a
 * number or an enum names its array class and an enum its name. */
igLuaGlue::Type::Type(int type, int numStars, int refConstStatic, const char *name)
    : _type((TypeEnum)type), _numStars(numStars)
{
    _isRef = (refConstStatic & kRef) != 0;
    _isConst = (refConstStatic & kConst) != 0;
    _isStatic = (refConstStatic & kStatic) != 0;
    _hasTableRef = 0;
    _meta = 0;
    _class = 0;
    if (_numStars < 2) {
        if (_type == kObject) {
            _class = Class::findClass(name);
            _meta = _class ? _class->_meta : (::igMetaObject *)igObjectSystem_FindMetaByNameDefault(name);
        } else if (_numStars == 1 && (isNumber() || _type == kEnum)) {
            _class = g_luaArrayClasses[_type];
        } else if (_type == kEnum) {
            _enumName = name;
        }
    }
    init();
}

void igLuaGlue::Type::init() {
    int accepts;

    accepts = _isRef != 0;
    if (accepts != 0) {
        accepts = _numStars > 0;
        if (accepts == 0) {
            accepts = _type != kObject;
        }
    }
    _tableRef = accepts;
    accepts = _numStars == 1;
    if (accepts != 0) {
        accepts = _type == kObject;
    }
    _tablePeer = accepts;
    _luaType = 0;
    if (_numStars > 0) {
        if (_type == kFunction && _numStars == 1) {
            _luaType |= (1 << LUA_TNIL) | (1 << LUA_TSTRING);
        } else {
            _luaType |= (1 << LUA_TUSERDATA) | (1 << LUA_TNIL);
        }
    } else if (_type == kObject) {
        _luaType |= 1 << LUA_TUSERDATA;
    } else if (_type == kEnum) {
        _luaType |= (1 << LUA_TNUMBER) | (1 << LUA_TSTRING);
    } else if (_type == kString) {
        _luaType |= (1 << LUA_TNIL) | (1 << LUA_TSTRING);
    } else if ((unsigned int)(_type - kVoid) <= 1U || _type == kUnknown) {
        _luaType = 0;
    } else {
        _luaType |= 1 << LUA_TNUMBER;
    }
    if (_isRef != 0) {
        _luaType &= ~(1 << LUA_TNIL);
    }
    if (_tableRef != 0 || _tablePeer != 0) {
        _luaType |= 1 << LUA_TTABLE;
    }
}

int igLuaGlue::Type::isNumber() const {
    switch (_type) {
    case kChar:
    case kUnsignedChar:
    case kShort:
    case kUnsignedShort:
    case kInt:
    case kUnsignedInt:
    case kLong:
    case kUnsignedLong:
    case kBool:
    case kFloat:
    case kDouble:
        return 1;
    default:
        return 0;
    }
}

/* Whether a userdata of `tag` can stand for `type`, and how many derivations away it is. */
int igLuaGlue::Type::checkTagType(int tag, void *val, int &depth) {
    if (_meta) {
        ::igMetaObject *meta;
        bool isObject = tag == g_luaObjectTag || g_luaObjectTags->sortedFind(tag) >= 0;
        if (!isObject) {
            return 0;
        }
        depth = 0;
        for (meta = ((igObject *)val)->getMeta(); meta; meta = (::igMetaObject *)meta->_parent) {
            if (meta == _meta) {
                return 1;
            }
            depth++;
        }
        return 0;
    }
    if (_class) {
        depth = 0;
        if (_class->isBaseOfInstance(tag, depth)
            || (_class->_altClass && _class->_altClass->isBaseOfInstance(tag, depth))) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/* Pushes an object as userdata: tagged as a new instance, as a reference, or keeping the tag it
 * already has. A script's first reference to an Alchemy object adds one to its count. */
void igLuaGlue::Type::pushUserTag(lua_State *L, void *val, Owner owner) {
    Class *luaClass;

    if (val == 0) {
        lua_pushnil(L);
        return;
    }
    luaClass = _class;
    if (luaClass != 0) {
        if (_meta != 0) {
            luaClass = Class::findClass(((igObject *)val)->getMeta());
        }
        if (owner == kLuaIsOwner) {
            lua_pushusertag(L, val, luaClass->_luaIsOwnerTag);
        } else if (owner == kCxxIsOwner) {
            lua_pushusertag(L, val, luaClass->_cxxIsOwnerTag);
        } else {
            lua_pushusertag(L, val, LUA_ANYTAG);
            if (lua_tag(L, -1) == 0) {
                lua_settag(L, luaClass->_cxxIsOwnerTag);
            }
        }
    } else if (_meta != 0) {
        lua_pushusertag(L, val, g_luaObjectTag);
    }
    if (_meta != 0) {
        if (!((igObject *)val)->getScriptFlag()) {
            ((igObject *)val)->setScriptFlag(true);
            ((igObject *)val)->ref();
        }
    }
}

void igLuaGlue::Type::toLua(lua_State *L, const char *val) {
    if (val != 0) {
        lua_pushstring(L, val);
        return;
    }
    lua_pushnil(L);
}

void igLuaGlue::Type::toLua(lua_State *L, Owner owner, void *val) {
    if (_numStars > 0 || _type == kObject) {
        pushUserTag(L, val, owner);
        return;
    }
    igLuaState::reportError("Unexpected return type");
}

/* How well the Lua value at `index` converts to `type`: 0 when it cannot. */
int igLuaGlue::Type::matchType(lua_State *L, int index, int &depth) {
    int luaType;
    int elementType;
    void *object;
    int tag;
    void *peer;

    depth = 0;
    luaType = lua_type(L, index);
    if (!(_luaType & (1 << luaType))) return 0;
    if (luaType == LUA_TTABLE) {
        if (isPeer(L, index) != 0) return _tablePeer;
        if (_tableRef != 0) {
            if (lua_getn(L, index) == 0) return 1;
            lua_rawgeti(L, index, 1);
            elementType = lua_type(L, -1);
            if (!(_luaType & (1 << elementType))) {
                lua_settop(L, -2);
                return 0;
            }
            if (elementType == LUA_TUSERDATA) {
                tag = lua_tag(L, -1);
                object = lua_touserdata(L, -1);
                lua_settop(L, -2);
                return checkTagType(tag, object, depth);
            }
            if (elementType == LUA_TTABLE) {
                peer = isPeer(L, -1);
                lua_settop(L, -2);
                return peer != 0;
            }
            lua_settop(L, -2);
            return 1;
        }
        return 0;
    } else if (luaType == LUA_TUSERDATA) {
        object = lua_touserdata(L, index);
        return checkTagType(lua_tag(L, index), object, depth);
    } else {
        return 1;
    }
}

/* The type of a reflected field, from its meta-field class. A class whose name ends in
 * "MetaField" is a field of an embedded object of the class before the suffix. */
igLuaGlue::Type igLuaGlue::Type::getMetaFieldType(::igMetaField *mf) {
    ::igMetaObject *meta = ((igObject *)mf)->getMeta();
    Type result(kUnknown, 0, 0, 0);

    if (igCharMetaField::getClassMeta() == meta) {
        result._type = kChar;
    } else if (igUnsignedCharMetaField::getClassMeta() == meta) {
        result._type = kUnsignedChar;
    } else if (igIntMetaField::getClassMeta() == meta) {
        result._type = kInt;
    } else if (igUnsignedIntMetaField::getClassMeta() == meta) {
        result._type = kUnsignedInt;
    } else if (igShortMetaField::getClassMeta() == meta) {
        result._type = kShort;
    } else if (igUnsignedShortMetaField::getClassMeta() == meta) {
        result._type = kUnsignedShort;
    } else if (igLongMetaField::getClassMeta() == meta) {
        result._type = kLong;
    } else if (igUnsignedLongMetaField::getClassMeta() == meta) {
        result._type = kUnsignedLong;
    } else if (igEnumMetaField::getClassMeta() == meta) {
        result._type = kEnum;
    } else if (igFloatMetaField::getClassMeta() == meta) {
        result._type = kFloat;
    } else if (igDoubleMetaField::getClassMeta() == meta) {
        result._type = kDouble;
    } else if (igStringMetaField::getClassMeta() == meta) {
        result._type = kString;
    } else if (igBoolMetaField::getClassMeta() == meta) {
        result._type = kBool;
    } else if (igMemoryRefMetaField::getClassMeta() == meta) {
        result = getMetaFieldType((::igMetaField *)((::igMemoryRefMetaField *)mf)->_memType);
        result._numStars = 1;
        result._isRef = 0;
    } else if (igObjectRefMetaField::getClassMeta() == meta) {
        result._type = kObject;
        result._meta = (::igMetaObject *)((::igObjectRefMetaField *)mf)->_metaObject;
        result._numStars = 1;
        if (result._meta != 0) {
            result._class = Class::findClass((const char *)result._meta->_name);
        }
    } else {
        char *suffix = strstr((char *)meta->_name, "MetaField");
        if (suffix != 0) {
            *suffix = 0;
            result._type = kObject;
            result._class = Class::findClass((const char *)meta->_name);
            result._isRef = 1;
            *suffix = 'M';
        }
        if (result._class == 0) {
            igLuaState::reportError("Unsupported metafield type %s\n", meta->_name);
        }
    }
    result.init();
    return result;
}

/* Converts the Lua value at `index` to `type`. A table stands for its peer object, or for an
 * argument passed by reference in its slot 1 (given a default when empty), which the call then
 * writes back. A callback is named by a global function's name. */
igLuaGlue::Value::Value(Type &type, lua_State *L, int index)
    : Type(type)
{
    int luaType;
    bool inTable;
    const char *name;
    Method *callback;

    _long = 0;
    if (index < 0) {
        index = lua_gettop(L) + index + 1;
    }
    luaType = lua_type(L, index);
    inTable = false;
    if (!(_luaType & (1 << luaType))) goto wrongType;
    if (luaType == LUA_TTABLE) {
        if ((_ptr = isPeer(L, index)) != 0) {
            if (!_tablePeer) goto wrongType;
            return;
        }
        if (!_tableRef) goto wrongType;
        if (lua_getn(L, index) == 0) {
            if (_numStars > 0 || _type == kString) {
                lua_pushnil(L);
            } else {
                lua_pushnumber(L, 0);
            }
            lua_rawseti(L, index, 1);
        }
        lua_rawgeti(L, index, 1);
        index = -1;
        luaType = lua_type(L, index);
        if (luaType == LUA_TTABLE) {
            if ((_ptr = isPeer(L, index)) != 0) {
                if (!_tablePeer) goto wrongType;
                return;
            }
        } else if (!((1 << luaType) & _luaType)) {
            goto wrongType;
        }
        inTable = true;
        _hasTableRef = 1;
    }
    switch (luaType) {
    case LUA_TNUMBER: {
        double number = lua_tonumber(L, index);
        switch (_type) {
        case kChar:
            _char = number;
            break;
        case kUnsignedChar:
            _unsignedChar = number;
            break;
        case kShort:
            _short = number;
            break;
        case kUnsignedShort:
            _unsignedShort = number;
            break;
        case kInt:
        case kEnum:
            _int = number;
            break;
        case kUnsignedInt:
            _unsignedInt = number;
            break;
        case kLong:
            _long = number;
            break;
        case kUnsignedLong:
            _unsignedLong = number;
            break;
        case kBool:
            _bool = number != 0;
            break;
        case kFloat:
            _float = number;
            break;
        case kDouble:
            _double = number;
            break;
        default:
            goto wrongType;
        }
        break;
    }
    case LUA_TSTRING:
        switch (_type) {
        case kString:
            _string = (char *)lua_tostring(L, index);
            break;
        case kFunction:
            if (lua_type(L, index) == LUA_TNIL) {
                _ptr = 0;
            } else {
                name = lua_tostring(L, index);
                callback = g_luaGlobalClass ? Method::findMethod(*g_luaGlobalClass, name, true) : 0;
                if (callback != 0) {
                    _ptr = (void *)callback->_cfunc;
                } else {
                    igLuaState::reportError("Could not find callback with name %s\n", name);
                }
            }
            break;
        default:
            goto wrongType;
        }
        break;
    case LUA_TUSERDATA:
        _ptr = lua_touserdata(L, index);
        break;
    case LUA_TNIL:
        _ptr = 0;
        break;
    case LUA_TTABLE:
    case LUA_TFUNCTION:
    default:
        goto wrongType;
    }
    if (inTable) {
        lua_settop(L, -2);
    }
    return;
wrongType:
    igLuaState::reportError("Type has wrong value!");
}

/* Stores a value back into slot 1 of the table at `table` (an argument passed in a table). */
void igLuaGlue::Value::setTableRef(lua_State *L, int table) {
    if (_numStars > 0) {
        pushUserTag(L, _ptr);
    } else if (_type == kEnum) {
        lua_pushnumber(L, _int);
    } else if (_type == kString) {
        Type::toLua(L, _string);
    } else {
        switch (_type) {
        case kChar:
            lua_pushnumber(L, _char);
            break;
        case kUnsignedChar:
            lua_pushnumber(L, _unsignedChar);
            break;
        case kShort:
            lua_pushnumber(L, _short);
            break;
        case kUnsignedShort:
            lua_pushnumber(L, _unsignedShort);
            break;
        case kInt:
            lua_pushnumber(L, _int);
            break;
        case kUnsignedInt:
            lua_pushnumber(L, _unsignedInt);
            break;
        case kLong:
            lua_pushnumber(L, _long);
            break;
        case kUnsignedLong:
            lua_pushnumber(L, _unsignedLong);
            break;
        case kBool:
            lua_pushnumber(L, _bool);
            break;
        case kFloat:
            lua_pushnumber(L, _float);
            break;
        case kDouble:
            lua_pushnumber(L, _double);
            break;
        }
    }
    lua_rawseti(L, table, 1);
}

/* A reflected field of an object, by its offset. */
template <class T>
static inline T &fieldOf(igObject &obj, ::igMetaField *mf) {
    return *(T *)((char *)&obj + mf->_offset);
}

/* Pushes the value of a reflected field of `object`; false when the binding cannot convert its
 * type. An embedded object is pushed as a reference to it. */
bool igLuaGlue::Value::toLua(lua_State *L, ::igMetaField *mf, igObject &obj) {
    Type type = getMetaFieldType(mf);

    if (type._type != kUnknown) {
        switch (type._type) {
        case kChar:
            lua_pushnumber(L, fieldOf<signed char>(obj, mf));
            break;
        case kUnsignedChar:
            lua_pushnumber(L, fieldOf<unsigned char>(obj, mf));
            break;
        case kInt:
            lua_pushnumber(L, fieldOf<int>(obj, mf));
            break;
        case kUnsignedInt:
            lua_pushnumber(L, fieldOf<unsigned int>(obj, mf));
            break;
        case kShort:
            lua_pushnumber(L, fieldOf<short>(obj, mf));
            break;
        case kUnsignedShort:
            lua_pushnumber(L, fieldOf<unsigned short>(obj, mf));
            break;
        case kLong:
            lua_pushnumber(L, fieldOf<long long>(obj, mf));
            break;
        case kUnsignedLong:
            lua_pushnumber(L, fieldOf<unsigned long long>(obj, mf));
            break;
        case kEnum:
            lua_pushnumber(L, fieldOf<int>(obj, mf));
            break;
        case kFloat:
            lua_pushnumber(L, fieldOf<float>(obj, mf));
            break;
        case kDouble:
            lua_pushnumber(L, fieldOf<double>(obj, mf));
            break;
        case kString:
            type.toLua(L, fieldOf<char *>(obj, mf));
            break;
        case kBool:
            lua_pushnumber(L, fieldOf<bool>(obj, mf));
            break;
        case kObject:
            if (type._meta != 0) {
                type.toLua(L, kUnknownOwner, fieldOf<igObject *>(obj, mf));
            } else if (type._numStars == 1) {
                type.toLua(L, kUnknownOwner, fieldOf<igObject *>(obj, mf));
            } else {
                type.pushUserTag(L, &fieldOf<igObject>(obj, mf));
            }
            break;
        default:
            goto unsupported;
        }
        return true;
    }
unsupported:
    igLuaState::reportError("Unsupported field \"%s\" on class \"%s\"", mf->_fieldName, obj.getMeta()->_name);
    return false;
}

/* Sets a reflected field of `object` from the Lua value at `index`; false when the binding cannot
 * convert its type. */
int igLuaGlue::Value::fromLua(lua_State *L, ::igMetaField *mf, igObject &obj, int stackIndex) {
    Type type = getMetaFieldType(mf);

    if (type._type != kUnknown) {
        Value value(type, L, stackIndex);

        switch (type._type) {
        case kChar:
            fieldOf<signed char>(obj, mf) = value._char;
            break;
        case kUnsignedChar:
            fieldOf<unsigned char>(obj, mf) = value._unsignedChar;
            break;
        case kInt:
            fieldOf<int>(obj, mf) = value._int;
            break;
        case kUnsignedInt:
            fieldOf<unsigned int>(obj, mf) = value._unsignedInt;
            break;
        case kShort:
            fieldOf<short>(obj, mf) = value._short;
            break;
        case kUnsignedShort:
            fieldOf<unsigned short>(obj, mf) = value._unsignedShort;
            break;
        case kLong:
            fieldOf<long long>(obj, mf) = value._long;
            break;
        case kUnsignedLong:
            fieldOf<unsigned long long>(obj, mf) = value._unsignedLong;
            break;
        case kFloat:
            fieldOf<float>(obj, mf) = value._float;
            break;
        case kDouble:
            fieldOf<double>(obj, mf) = value._double;
            break;
        case kString:
            ((igStringMetaField *)mf)->set(&obj, value._string);
            break;
        case kBool:
            fieldOf<bool>(obj, mf) = value._bool;
            break;
        case kEnum:
            fieldOf<int>(obj, mf) = value._int;
            break;
        case kObject:
            if (type._meta != 0) {
                ((igObjectRefMetaField *)mf)->set(&obj, (igObject *)value._ptr);
            } else if (type._numStars == 1) {
                fieldOf<igObject *>(obj, mf) = (igObject *)value._ptr;
            } else {
                fieldOf<void *>(obj, mf) = value._ptr;
            }
            break;
        default:
            goto unsupported;
        }
        return true;
    }
unsupported:
    igLuaState::reportError("Unsupported field \"%s\" on class \"%s\"", mf->_fieldName, obj.getMeta()->_name);
    return false;
}

igLuaGlue::Method::Method(lua_CFunction cfunc, int id, const char *name, const Type &ret, Class &clss, int isVirtual, int numArgs)
    : Hashed<Method, 8>(hashVoidString(&clss, name)), _name(name), _return(ret), _class(clss), _cfunc(cfunc),
      _nextOverride(0), _id(id), _numArgs(numArgs)
{
    _hasThisPtr = ret._type != kConstructor && clss._name[0] != 0;
    _isUnique = 1;
    _hasRefArg = 0;
    _isVirtual = isVirtual;
}

/* The function `name` of `owner` or of its nearest base class that has one: a callback (a
 * function with a negative id) or not, as `callback` asks. */
igLuaGlue::Method *igLuaGlue::Method::findMethod(Class &clss, const char *name, bool callback) {
    Class *luaClass;

    for (luaClass = &clss; luaClass != 0; luaClass = luaClass->_parent) {
        Method::Iterator it(hashVoidString(luaClass, name));

        while (it) {
            Method *function = it;
            if (callback == (function->_id < 0) && strcmp(function->_name, name) == 0
                && &function->_class == luaClass) {
                return function;
            }
            it++;
        }
    }
    return 0;
}

/* The overload of `function` that best takes the arguments from `first` to `last`: the one whose
 * conversions go through the fewest derivations, searched in the owner and then in each base
 * class that has a function of the name. */
igLuaGlue::Method *igLuaGlue::Method::findMethod(Method *function, lua_State *L, int first, int last) {
    int top;
    Class *owner;
    int argCount;
    Method *best;
    Method *overload;
    int bestScore;
    int score;
    Type *argTypes;
    int i;
    int distance;

    top = lua_gettop(L);
    if (first < 0) {
        first += top;
    }
    if (last < 0) {
        last += top + 1;
    }
    owner = &function->_class;
    argCount = last - first + 1;
    do {
        best = 0;
        overload = function;
        bestScore = 999999;
        do {
            if (overload->_numArgs == argCount) {
                argTypes = overload->getArgs();
                score = 0;
                for (i = 0; i < argCount; i++) {
                    if (!argTypes[i].matchType(L, first + i, distance)) goto next;
                    score += distance;
                }
                if (score == 0) {
                    return overload;
                }
                if (score == bestScore) {
                    igLuaState::reportError("%s::%s - Overloads have similar conversions", owner->_name, function->_name);
                }
                if (score < bestScore) {
                    bestScore = score;
                    best = overload;
                }
            }
        next:
            overload = overload->_nextOverride;
        } while (overload != 0 && overload != function);
        if (best != 0) {
            return best;
        }
        if (function->_return._type == kConstructor) {
            return 0;
        }
        owner = owner->_parent;
        if (owner == 0) {
            return 0;
        }
        {
            Method::Iterator it(hashVoidString(owner, function->_name));

            while (true) {
                function = it;
                if (function == 0) {
                    return 0;
                }
                if (&function->_class == owner && strcmp(function->_name, overload->_name) == 0) {
                    break;
                }
                it++;
            }
        }
    } while (owner != 0);
    return 0;
}

/* Chains the functions of one name and owner into a ring of overloads, and marks a function
 * that shares its name with one of a base class as not unique either. */
void igLuaGlue::Method::updateUniqueness() {
    Method::AllIterator walker;

    while (walker) {
        Method *function = walker;
        Class *base;
        Method *last = 0;

        if (function->_nextOverride == 0) {
            Class *owner = &function->_class;

            for (Method::Iterator it(hashVoidString(owner, function->_name));
                 it; it++) {
                Method *other = it;
                if (function != other && &other->_class == &function->_class
                    && strcmp(function->_name, other->_name) == 0) {
                    function->_isUnique = other->_isUnique = 0;
                    other->_nextOverride = function->_nextOverride;
                    function->_nextOverride = other;
                    if (last == 0) {
                        last = other;
                    }
                }
            }
        }
        if (last != 0) {
            last->_nextOverride = function;
        }
        for (base = function->_class._parent; base != 0; base = base->_parent) {
            for (Method::Iterator it(hashVoidString(base, function->_name));
                 it; it++) {
                Method *other = it;
                if (&other->_class == base && strcmp(function->_name, other->_name) == 0) {
                    function->_isUnique = other->_isUnique = 0;
                }
            }
        }
        walker++;
    }
}

/* Converts the arguments, calls the C++ function with them as userdata on top of the stack and
 * stores the arguments it changed back into the tables they came from. */
int igLuaGlue::Method::call(lua_State *L) {
    int argCount;
    Value storage[64];
    Value *values;
    Type *argTypes;
    int first;
    int i;
    void *peer;
    int result;

    argCount = _numArgs;
    if (_isVirtual != 0) {
        peer = isPeer(L, 1);
        if (peer != 0) {
            lua_pushusertag(L, peer, lua_tag(L, 1));
            lua_insert(L, 1);
            lua_remove(L, 2);
        }
    }
    if (argCount == 0) {
        return _cfunc(L);
    }
    values = storage;
    argTypes = getArgs();
    first = _hasThisPtr ? 2 : 1;
    for (i = 0; i < argCount; i++) {
        new (&values[i]) Value(argTypes[i], L, first + i);
    }
    lua_pushusertag(L, values, 0);
    lua_insert(L, -2);
    result = _cfunc(L);
    if (_hasRefArg != 0) {
        for (i = 0; i < argCount; i++) {
            if (values[i]._hasTableRef != 0) {
                values[i].setTableRef(L, first + i);
            }
        }
    }
    return result;
}

/* Binds an operator to a class and every class derived from it. */
static void setOperator(lua_State *L, igLuaGlue::Class *luaClass, igLuaGlue::Method *function, int event) {
    const char **eventName;
    igLuaGlue::Class *derived;

    lua_pushusertag(L, function, 0);
    lua_pushcclosure(L, igLuaGlue::doOperator, 1);
    lua_pushvalue(L, -1);
    eventName = &g_luaOperatorEvents[event];
    lua_settagmethod(L, luaClass->_luaIsOwnerTag, *eventName);
    lua_settagmethod(L, luaClass->_cxxIsOwnerTag, *eventName);
    for (derived = luaClass->_child; derived != 0; derived = derived->_next) {
        setOperator(L, derived, function, event);
    }
}

/* Stores a function in the table on top of the stack under the key below it. */
static void setMethod(lua_State *L, igLuaGlue::Method *function) {
    lua_pushusertag(L, function, 0);
    if (function->_isUnique == 0) {
        lua_pushcclosure(L, igLuaGlue::resolveMethod, 1);
    } else if (!function->_numArgs) {
        lua_pushcclosure(L, function->_cfunc, 1);
    } else {
        lua_pushcclosure(L, igLuaGlue::uniqueMethod, 1);
    }
    lua_rawset(L, -3);
}

/* Binds every function of the function table to its class: a function named as its class is the
 * class's constructor, the arithmetic and comparison operators become tag methods, `operator[]`
 * the index handlers, and any other function, with `==`, `!=` and `=` under the names `equals`,
 * `notequals` and `copy` unless the class binds those itself, a field of the class table. */
void igLuaGlue::Method::registerWithLua(lua_State *L) {
    Method::AllIterator it;
    while (it) {
        Method *function = it;
        int i;
        Type *argTypes = function->getArgs();

        for (i = 0; i < function->_numArgs; i++) {
            if (argTypes[i]._tableRef) {
                function->_hasRefArg = 1;
                break;
            }
        }
        if (function->_id >= 0) {
            if (strcmp(function->_class._name, function->_name) == 0) {
                lua_pushusertag(L, function, 0);
                lua_pushcclosure(L, non_igObject_constructor, 1);
                lua_settagmethod(L, function->_class._classTag, "function");
            } else if (strcmp("operator+", function->_name) == 0) {
                setOperator(L, &function->_class, function, 0);
            } else if (strcmp("operator-", function->_name) == 0) {
                if (!function->_numArgs) {
                    lua_pushusertag(L, function, 0);
                    lua_pushcclosure(L, unm, 1);
                    lua_pushvalue(L, -1);
                    lua_settagmethod(L, function->_class._luaIsOwnerTag, "unm");
                    lua_settagmethod(L, function->_class._cxxIsOwnerTag, "unm");
                } else {
                    setOperator(L, &function->_class, function, 1);
                }
            } else if (strcmp("operator*", function->_name) == 0) {
                setOperator(L, &function->_class, function, 2);
            } else if (strcmp("operator/", function->_name) == 0) {
                setOperator(L, &function->_class, function, 3);
            } else if (strcmp("operator^", function->_name) == 0) {
                setOperator(L, &function->_class, function, 4);
            } else if (strcmp("operator<", function->_name) == 0) {
                setOperator(L, &function->_class, function, 6);
            } else if (strcmp("operator[]", function->_name) == 0) {
                if (function->_return._isRef) {
                    function->_class._setOperator = function;
                    if (function->_class._getOperator == 0) {
                        function->_class._getOperator = function;
                    }
                } else {
                    function->_class._getOperator = function;
                }
            } else {
                lua_getref(L, function->_class._methodTable);
                if (strcmp("operator==", function->_name) == 0 && findMethod(function->_class, "equals") == 0) {
                    lua_pushstring(L, "equals");
                } else if (strcmp("operator!=", function->_name) == 0 &&
                           findMethod(function->_class, "notequals") == 0) {
                    lua_pushstring(L, "notequals");
                } else if (strcmp("operator=", function->_name) == 0 && findMethod(function->_class, "copy") == 0) {
                    lua_pushstring(L, "copy");
                } else {
                    lua_pushstring(L, function->_name);
                }
                setMethod(L, function);
                lua_settop(L, -2);
            }
        }
        it++;
    }
}

/* Binds a class's functions from the tables a binding generator writes: one code word per
 * function (id, argument count, name index, method flag and whether the method entry point
 * handles it) followed by the result's and each argument's type code. */
void igLuaGlue::Method::createMethods(Class &clss, lua_CFunction memberfunc, lua_CFunction staticfunc, const char *strings[],
                                      int numMethods, const unsigned int methods[], Method *virtuals[])
{
    for (int i = 0; i < numMethods; i++) {
        unsigned int code = *methods++;
        unsigned int numArgs = (code >> 8) & 31;
        Method *method = new (numArgs) Method(((code >> 30) & 1) ? memberfunc : staticfunc, code & 0xff,
                                              strings[(code >> 13) & 0x1ffff], Type(strings, *methods++), clss,
                                              ((code >> 31) & 1) != 0, numArgs);
        if (virtuals != 0 && method->_isVirtual)
            virtuals[method->_id] = method;
        Type *args = method->getArgs();
        for (unsigned int j = 0; j < numArgs; j++)
            new (&args[j]) Type(strings, *methods++);
    }
}

/* Empties the function table, freeing every function. */
void igLuaGlue::Method::deleteMethods() {
    Method::AllIterator it;
    while (it) {
        Method *function = it;
        it++;
        delete function;
    }
}

/* The property of a name that a class itself binds, 0 when it has none. */
igLuaGlue::Field *igLuaGlue::Field::findClassField(Class &clss, const char *name) {
    Field::Iterator it(hashVoidString(&clss, name));
    while (it) {
        Field *property = it;
        if (&property->_class == &clss && strcmp(property->_name, name) == 0) {
            return property;
        }
        it++;
    }
    return 0;
}

/* Empties the property table. */
void igLuaGlue::Field::deleteFields() {
    Field::AllIterator it;
    while (it) {
        Field *property = it;
        it++;
        property->~Field();
    }
}

/* The constant of a name in an enum of a class or of one of its bases, 0 when there is none. */
igLuaGlue::Enum::Value *igLuaGlue::Enum::Value::findValue(const char *val, Class &clss) {
    Enum::Value::Iterator it(hashString(val));
    while (it) {
        Enum::Value *constant = it;
        if (strcmp(constant->_name, val) == 0 && constant->_enum._class.getInheritanceDepth(clss) >= 0) {
            return constant;
        }
        it++;
    }
    return 0;
}

/* Empties the enum table, freeing every enum. */
void igLuaGlue::Enum::deleteEnums() {
    Enum::AllIterator it;
    while (it) {
        Enum *enumeration = it;
        it++;
        delete enumeration;
    }
}

/* Empties the constant table. */
void igLuaGlue::Enum::Value::deleteValues() {
    Enum::Value::AllIterator it;
    while (it) {
        Enum::Value *constant = it;
        it++;
        constant->~Value();
    }
}

/* The `getglobal` tag method: a global function of the bound classes, else a meta-object of
 * that name, which becomes a global. */
int igLuaGlue::getglobal(lua_State *L) {
    const char *name;
    igMetaObject *meta;

    name = lua_tostring(L, 1);
    if (g_luaGlobalClass != 0) {
        lua_insert(L, 1);
        lua_pushusertag(L, g_luaGlobalClass, 0);
        return non_igObject_gettable(L);
    }
    meta = (igMetaObject *)igObjectSystem_FindMetaByNameDefault(name);
    if (meta != 0) {
        setGlobalUserdata(L, name, meta, g_luaMetaObjectTag);
        lua_settop(L, 0);
        lua_pushusertag(L, meta, g_luaMetaObjectTag);
        return 1;
    }
    return 0;
}

/* The `setglobal` tag method: a global variable of the bound classes, else a plain global. */
int igLuaGlue::setglobal(lua_State *L) {
    Field *property;

    if (g_luaGlobalClass != 0) {
        property = Field::findClassField(*g_luaGlobalClass, lua_tostring(L, 1));
        if (property != 0) {
            lua_pushusertag(L, property, 0);
            return property->_class._setfield(L);
        }
    }
    lua_getglobals(L);
    lua_pushvalue(L, 1);
    lua_pushvalue(L, 3);
    lua_rawset(L, -3);
    return 0;
}

/* The field of `meta` named `name`, from the fields its class exposed. */
static inline ::igMetaField *findMetaField(::igMetaObject *meta, const char *name) {
    MetaFieldEntry::Iterator it(hashVoidString(meta, name));
    while (it) {
        MetaFieldEntry *entry = it;
        if (entry->_meta == meta && strcmp(((igMetaField *)entry->_field)->getFieldName(), name) == 0) {
            return entry->_field;
        }
        it++;
    }
    return 0;
}

/* The `function` tag method of a bound meta-object: creates an instance and sets the fields a
 * table argument names. */
int igLuaGlue::igObject_constructor(lua_State *L) {
    ::igMetaObject *meta;
    Class *luaClass;
    int tag;
    igObject *object;
    const char *key;
    ::igMetaField *field;

    if (g_luaMetaObjectTag == lua_tag(L, 1)) {
        meta = (::igMetaObject *)lua_touserdata(L, 1);
        tag = g_luaObjectTag;
        luaClass = 0;
    } else {
        luaClass = (Class *)lua_touserdata(L, -1);
        meta = luaClass->_meta;
        tag = luaClass->_luaIsOwnerTag;
    }
    object = (igObject *)igMetaObject_CreateInstanceDefault(meta);
    if (lua_type(L, 2) == LUA_TTABLE) {
        lua_pushnil(L);
        while (lua_next(L, 2)) {
            key = lua_tostring(L, -2);
            if (luaClass) {
                field = findMetaField(meta, key);
            } else {
                field = igMetaObject_FindFieldByName(meta, key);
            }
            setMetaField(L, field, *object, key, -1);
            lua_settop(L, -2);
        }
    }
    object->setScriptFlag(true);
    lua_pushusertag(L, object, tag);
    return 1;
}

/* The `gc` tag method of bound objects: drops the script's reference, through the peer of a
 * table that stands for one. */
int igLuaGlue::igObject_gc(lua_State *L) {
    igObject *object;

    if (lua_type(L, 1) == LUA_TTABLE) {
        lua_pushstring(L, "peer");
        lua_rawget(L, 1);
        object = (igObject *)lua_touserdata(L, -1);
        object->release();
        return 0;
    } else {
        object = (igObject *)lua_touserdata(L, 1);
        object->setScriptFlag(false);
        object->release();
    }
    return 0;
}

/* Calls a function stored in a class table, the class userdata the first argument. */
int igLuaGlue::non_igObject_constructor(lua_State *L) {
    Method *function;

    function = (Method *)lua_touserdata(L, -1);
    lua_remove(L, 1);
    if (function->_isUnique == 0) {
        return resolveMethod(L);
    }
    if (function->_numArgs) {
        return function->call(L);
    }
    return function->_cfunc(L);
}

int igLuaGlue::uniqueMethod(lua_State *L) {
    return ((Method *)lua_touserdata(L, -1))->call(L);
}

/* Calls the overload whose argument types fit the call best. */
int igLuaGlue::resolveMethod(lua_State *L) {
    Method *function;
    const char *name;
    Class *owner;
    Method *chosen;

    function = (Method *)lua_touserdata(L, -1);
    name = function->_name;
    owner = &function->_class;
    chosen = Method::findMethod(function, L, function->_hasThisPtr ? 2 : 1, -2);
    if (chosen != 0) {
        if (function != chosen) {
            lua_settop(L, -2);
            lua_pushusertag(L, chosen, 0);
        }
        return chosen->call(L);
    }
    igLuaState::reportError("Cannot find enum or function %s::%s with appropriate arguments.\n"
             "Make sure you use the obj:foo() syntax for member functions!!!", owner->_name, name);
    return 0;
}

/* Reads a member of a class: a value of its class table, a property, or an enum constant. */
static int getMember(lua_State *L, igLuaGlue::Class *luaClass, const char *name) {
    igLuaGlue::Class *c;
    igLuaGlue::Field *property;
    igLuaGlue::Enum::Value *constant;

    for (c = luaClass; c != 0; c = c->_parent) {
        lua_getref(L, c->_methodTable);
        lua_pushvalue(L, 2);
        lua_rawget(L, -2);
        if (lua_type(L, -1) != LUA_TNIL) {
            return 1;
        }
        lua_settop(L, -3);
        property = igLuaGlue::Field::findClassField(*c, name);
        if (property != 0) {
            lua_settop(L, -2);
            lua_pushusertag(L, property, 0);
            return property->_class._getfield(L);
        }
    }
    constant = igLuaGlue::Enum::Value::findValue(name, *luaClass);
    if (constant != 0) {
        lua_pushnumber(L, constant->_value);
        return 1;
    }
    igLuaState::reportError("Cannot find field \"%s\" on class \"%s\"", name, luaClass->_name);
    return 0;
}

static int getIndexed(lua_State *L, igLuaGlue::Class *luaClass) {
    igLuaGlue::Class *c;

    for (c = luaClass; c != 0; c = c->_parent) {
        if (c->_getOperator != 0) {
            lua_settop(L, -2);
            lua_pushusertag(L, c->_getOperator, 0);
            return c->_getOperator->_cfunc(L);
        }
    }
    igLuaState::reportError("Class \"%s\" does not have operator[] - cannot index this object", luaClass->_name);
    return 0;
}

/* The `gettable` tag method of class tables and of objects without a meta-object. */
int igLuaGlue::non_igObject_gettable(lua_State *L) {
    Class *luaClass;

    if (isPeer(L, 1) != 0) {
        return peer_gettable(L);
    }
    if (lua_type(L, 2) == LUA_TSTRING) {
        luaClass = (Class *)lua_touserdata(L, -1);
        return getMember(L, luaClass, lua_tostring(L, 2));
    }
    return getIndexed(L, (Class *)lua_touserdata(L, -1));
}

/* The `settable` tag method of class tables and of objects without a meta-object. */
int igLuaGlue::non_igObject_settable(lua_State *L) {
    int keyType;
    Class *c;
    Field *property;
    const char *name;
    Class *luaClass;

    if (isPeer(L, 1) != 0) {
        return peer_settable(L);
    }
    keyType = lua_type(L, 2);
    if (keyType == LUA_TSTRING) {
        name = lua_tostring(L, 2);
    } else {
        name = 0;
    }
    c = (Class *)lua_touserdata(L, -1);
    for (; c != 0; c = c->_parent) {
        if (name != 0) {
            property = Field::findClassField(*c, name);
            if (property != 0) {
                lua_settop(L, -2);
                lua_pushusertag(L, property, 0);
                return property->_class._setfield(L);
            }
        } else if (c->_setOperator != 0) {
            lua_settop(L, -2);
            lua_pushusertag(L, c->_setOperator, 0);
            return c->_setOperator->_cfunc(L);
        }
    }
    luaClass = (Class *)lua_touserdata(L, -1);
    if (keyType == LUA_TSTRING) {
        igLuaState::reportError("Cannot find field \"%s\" on class \"%s\"", name, luaClass->_name);
    } else {
        igLuaState::reportError("Class \"%s\" does not have operator[] - cannot index this object", luaClass->_name);
    }
    return 0;
}

/* The `gettable` tag method of objects with a meta-object: a reflected field, else a member of
 * the class. */
int igLuaGlue::igObject_gettable(lua_State *L) {
    int tag;
    int keyType;
    igObject *object;
    ::igMetaObject *meta;
    Class *luaClass;
    ::igMetaField *field;
    const char *key;

    if (isPeer(L, 1) != 0) {
        return peer_gettable(L);
    }
    tag = lua_tag(L, 1);
    keyType = lua_type(L, 2);
    object = (igObject *)lua_touserdata(L, 1);
    meta = object->getMeta();
    if (tag != g_luaObjectTag) {
        luaClass = (Class *)lua_touserdata(L, -1);
        if (keyType == LUA_TSTRING) {
            key = lua_tostring(L, 2);
            field = findMetaField(meta, key);
            return field ? Value::toLua(L, field, *object) : getMember(L, luaClass, key);
        } else {
            return getIndexed(L, luaClass);
        }
    } else if (keyType == LUA_TSTRING) {
        field = igMetaObject_FindFieldByName(meta, lua_tostring(L, 2));
        if (field) {
            return Value::toLua(L, field, *object);
        }
        return 0;
    }
    igLuaState::reportError("Class \"%s\" does not have operator[] - cannot index this object", meta->_name);
    return 0;
}

/* The `settable` tag method of objects with a meta-object. */
int igLuaGlue::igObject_settable(lua_State *L) {
    igObject *object;
    ::igMetaObject *meta;
    int keyType;
    int tag;
    const char *key;

    if (isPeer(L, 1) != 0) {
        return peer_settable(L);
    }
    tag = lua_tag(L, 1);
    keyType = lua_type(L, 2);
    object = (igObject *)lua_touserdata(L, 1);
    meta = object->getMeta();
    if (tag != g_luaObjectTag) {
        if (keyType == LUA_TSTRING) {
            key = lua_tostring(L, 2);
            setMetaField(L, findMetaField(meta, key), *object, key, 3);
            return 0;
        }
        return non_igObject_settable(L);
    }
    if (keyType == LUA_TSTRING) {
        key = lua_tostring(L, 2);
        setMetaField(L, igMetaObject_FindFieldByName(meta, key), *object, key, 3);
    } else {
        igLuaState::reportError("Class \"%s\" does not have operator[] - cannot index this object", meta->_name);
    }
    return 0;
}

/* Reads a key of a script table that extends a C++ object: the table itself, the tables its
 * `base` fields chain to, then the object in its `peer` field. */
int igLuaGlue::peer_gettable(lua_State *L) {
    lua_pushvalue(L, 2);
    lua_rawget(L, 1);
    if (lua_type(L, -1) != LUA_TNIL) {
        return 1;
    }
    lua_settop(L, -2);
    lua_pushvalue(L, 1);
    for (;;) {
        lua_pushstring(L, "base");
        lua_rawget(L, -2);
        if (lua_type(L, -1) != LUA_TTABLE) {
            break;
        }
        lua_pushvalue(L, 2);
        lua_rawget(L, -2);
        if (lua_type(L, -1) != LUA_TNIL) {
            return 1;
        }
        lua_settop(L, -2);
    }
    lua_pushstring(L, "peer");
    lua_rawget(L, 1);
    lua_pushvalue(L, 2);
    lua_gettable(L, -2);
    return 1;
}

static bool s_peerSetFailed;

static void notePeerSetError(const char *message, void *data) {
    s_peerSetFailed = 1;
}

/* Writes a key of such a table: to the object when it has the field, else to the table. */
int igLuaGlue::peer_settable(lua_State *L) {
    void *data;
    igLuaState::ErrorHandler handler;

    lua_pushvalue(L, 2);
    lua_rawget(L, 1);
    if (lua_type(L, -1) == LUA_TNIL) {
        lua_settop(L, -2);
        lua_pushstring(L, "peer");
        lua_rawget(L, 1);
        handler = igLuaState::getErrorHandler(&data);
        igLuaState::setErrorHandler(notePeerSetError, L);
        s_peerSetFailed = 0;
        lua_pushvalue(L, 2);
        lua_pushvalue(L, 3);
        lua_settable(L, -3);
        igLuaState::setErrorHandler(handler, data);
        if (s_peerSetFailed == 0) {
            return 0;
        }
    }
    lua_pushvalue(L, 2);
    lua_pushvalue(L, 3);
    lua_rawset(L, 1);
    return 0;
}

void igLuaGlue::setMetaField(lua_State *L, ::igMetaField *mf, igObject &obj, const char *fieldName, int stackIndex) {
    if (mf == 0) {
        igLuaState::reportError("Cannot find field \"%s\" on class \"%s\"", fieldName, obj.getMeta()->_name);
        return;
    }
    if (Value::fromLua(L, mf, obj, stackIndex) == 0) {
        igLuaState::reportError("Unsupported field \"%s\" on class \"%s\"", fieldName, obj.getMeta()->_name);
    }
}

/* The tag method an operator binds: the operands first, the function as the upvalue. */
int igLuaGlue::doOperator(lua_State *L) {
    Method *function;
    int tag;
    Class *owner;

    function = (Method *)lua_touserdata(L, -1);
    tag = lua_tag(L, 1);
    owner = &function->_class;
    if (tag == owner->_luaIsOwnerTag || tag == owner->_cxxIsOwnerTag) {
        lua_remove(L, 3);
    } else {
        lua_settop(L, -3);
        lua_insert(L, 1);
        lua_pushusertag(L, function, 0);
    }
    if (function->_isUnique == 0) {
        return resolveMethod(L);
    }
    if (function->_numArgs != 0) {
        return function->call(L);
    }
    return function->_cfunc(L);
}

int igLuaGlue::unm(lua_State *L) {
    Method *function;

    function = (Method *)lua_touserdata(L, -1);
    lua_remove(L, 2);
    lua_remove(L, 2);
    return function->_cfunc(L);
}

/* The class of a name, 0 when none is bound. */
igLuaGlue::Class *igLuaGlue::Class::findClass(const char *name) {
    Class::Iterator it(hashString(name));
    while (it) {
        Class *luaClass = it;
        if (strcmp(luaClass->_name, name) == 0) {
            return luaClass;
        }
        it++;
    }
    return 0;
}

/* The class whose instances or references carry a tag, 0 for a plain Alchemy object's. */
igLuaGlue::Class *igLuaGlue::Class::findClass(int tag) {
    if (tag == g_luaObjectTag) {
        return 0;
    }
    Class::AllIterator it;
    while (it) {
        Class *luaClass = it;
        if (tag == luaClass->_luaIsOwnerTag || tag == luaClass->_cxxIsOwnerTag) {
            return luaClass;
        }
        it++;
    }
    return 0;
}

/* The Lua class of a meta-object or of its nearest ancestor that has one. */
igLuaGlue::Class *igLuaGlue::Class::findClass(::igMetaObject *meta) {
    ::igMetaObject *m;
    Class *luaClass;

    for (m = meta; m != 0; m = (::igMetaObject *)m->_parent) {
        luaClass = Class::findClass((const char *)m->_name);
        if (luaClass != 0) return luaClass;
    }
    return 0;
}

/* How many derivations lead from `child` up to this class, -1 when it does not derive from it. */
int igLuaGlue::Class::getInheritanceDepth(Class &child)
{
    int depth = 0;
    Class *clss = &child;
    while (clss != 0) {
        if (clss == this)
            return depth;
        clss = clss->_parent;
        depth++;
    }
    return -1;
}

/* Empties the class table, freeing every class. */
void igLuaGlue::Class::deleteClasses() {
    Class::AllIterator it;
    while (it) {
        Class *luaClass = it;
        it++;
        delete luaClass;
    }
}

/* A class enters the class table and exposes the reflected fields of the meta-object its name
 * names. A second class of a name already taken goes no further. Otherwise it becomes the base of
 * the classes waiting for it by name, and finds its own base, or waits for it. */
igLuaGlue::Class::Class(const char *name, const char *parentName, lua_CFunction gcFunc, lua_CFunction peerConstructor,
                        lua_CFunction getfield, lua_CFunction setfield, lua_CFunction constructor)
    : Hashed<Class, 7>(hashString(name)), _name(name),
      _meta((::igMetaObject *)igObjectSystem_FindMetaByNameDefault(name)), _parent(0), _parentName(parentName),
      _getOperator(0), _setOperator(0), _gcFunc(gcFunc), _setfield(setfield), _getfield(getfield),
      _constructor(constructor), _peerConstructor(peerConstructor), _altClass(0)
{
    ::igMetaObject *meta;
    int count;
    int i;

    _child = 0;
    _prev = 0;
    _next = 0;
    _parent = 0;
    meta = _meta;
    if (meta != 0) {
        count = igMetaObject_GetFieldCount(meta);
        for (i = 0; i < count; i++) {
            new (_MemPool) MetaFieldEntry(meta, (::igMetaField *)igMetaObject_GetFieldAt(meta, i));
        }
    }
    {
        Class::Iterator it(hashString(_name));
        while (it) {
            Class *other = it;
            if (strcmp(other->_name, _name) == 0 && other != this) {
                return;
            }
            it++;
        }
    }
    if (strcmp(_name, "") == 0) {
        g_luaGlobalClass = this;
    }
    _child = 0;
    _prev = 0;
    _next = 0;
    _parent = 0;
    if (_name != 0 && g_luaClassesAwaitingBase != 0) {
        Class::AllIterator it;
        while (it) {
            Class *derived = it;
            if (derived->_parent == 0 && derived->_parentName != 0 && strcmp(derived->_parentName, _name) == 0) {
                derived->setParent(this);
                g_luaClassesAwaitingBase--;
                if (g_luaClassesAwaitingBase == 0) {
                    break;
                }
            }
            it++;
        }
    }
    if (parentName != 0) {
        {
            Class::Iterator it(hashString(parentName));
            while (it) {
                Class *candidate = it;
                if (strcmp(candidate->_name, parentName) == 0) {
                    setParent(candidate);
                    return;
                }
                it++;
            }
        }
        g_luaClassesAwaitingBase++;
    }
}

static void setTagMethod(lua_State *L, igLuaGlue::Class *luaClass, int tag, lua_CFunction handler, const char *event) {
    lua_pushusertag(L, luaClass, 0);
    lua_pushcclosure(L, handler, 1);
    lua_settagmethod(L, tag, event);
}

static void setTableMethods(lua_State *L, igLuaGlue::Class *luaClass, int tag, lua_CFunction set, lua_CFunction get) {
    setTagMethod(L, luaClass, tag, set, "settable");
    setTagMethod(L, luaClass, tag, get, "gettable");
}

/* Gives a class its tags, its global class table and its tag methods. A class with a
 * constructor handles its instances itself; one with a meta-object reads and writes the
 * reflected fields; the others go through their class tables. */
void igLuaGlue::Class::registerWithLua(lua_State *L) {
    char *peerName;
    int tag;

    _classTag = lua_newtag(L);
    setGlobalUserdata(L, _name, this, _classTag);
    if (_peerConstructor != 0) {
        peerName = new char[strlen(_name) + 5];
        sprintf(peerName, "%sPeer", _name);
        lua_getglobals(L);
        lua_pushstring(L, peerName);
        lua_pushcclosure(L, _peerConstructor, 0);
        lua_rawset(L, -3);
        lua_settop(L, -2);
        delete[] peerName;
    }
    if (_constructor != 0) {
        setTagMethod(L, this, _classTag, _constructor, "function");
        _luaIsOwnerTag = lua_newtag(L);
        lua_pushcclosure(L, _gcFunc, 0);
        lua_settagmethod(L, _luaIsOwnerTag, "gc");
        _cxxIsOwnerTag = lua_newtag(L);
        setTableMethods(L, this, _luaIsOwnerTag, _setfield, _getfield);
        setTableMethods(L, this, _cxxIsOwnerTag, _setfield, _getfield);
        return;
    }
    if (_meta != 0) {
        tag = lua_newtag(L);
        _cxxIsOwnerTag = tag;
        _luaIsOwnerTag = tag;
        if (g_luaObjectTags->sortedFind(_luaIsOwnerTag) < 0) {
            g_luaObjectTags->sortedAdd(_luaIsOwnerTag);
        }
        setTagMethod(L, this, _luaIsOwnerTag, igObject_gc, "gc");
        setTableMethods(L, this, _luaIsOwnerTag, igObject_settable, igObject_gettable);
        setTagMethod(L, this, _classTag, igObject_constructor, "function");
    } else {
        _luaIsOwnerTag = lua_newtag(L);
        _cxxIsOwnerTag = lua_newtag(L);
        if (_gcFunc != 0) {
            setTagMethod(L, this, _luaIsOwnerTag, _gcFunc, "gc");
        }
        setTableMethods(L, this, _luaIsOwnerTag, non_igObject_settable, non_igObject_gettable);
        setTableMethods(L, this, _cxxIsOwnerTag, non_igObject_settable, non_igObject_gettable);
    }
    lua_newtable(L);
    lua_settag(L, _classTag);
    lua_pushvalue(L, -1);
    _methodTable = lua_ref(L, -1);
    setTableMethods(L, this, _classTag, non_igObject_settable, non_igObject_gettable);
}

void igLuaGlue::Class::setParent(Class *parent) {
    if (parent != 0) {
        _next = parent->_child;
        if (_next != 0) {
            _next->_prev = this;
        }
        parent->_child = this;
        _prev = 0;
        _parent = parent;
    }
}

/* Whether `tag` belongs to the class or a class derived from it; `depth` counts the
 * derivations down to the one it belongs to. */
int igLuaGlue::Class::isBaseOfInstance(int tag, int &depth) {
    Class *derived;

    if (tag == _luaIsOwnerTag || tag == _cxxIsOwnerTag) {
        return 1;
    }
    depth += 1;
    for (derived = _child; derived != 0; derived = derived->_next) {
        if (derived->isBaseOfInstance(tag, depth)) {
            return 1;
        }
    }
    depth -= 1;
    return 0;
}

/* The script function `getClassTags(class)`: the class table's tag, then the two instance tags. */
int getClassTags(lua_State *L) {
    igLuaGlue::Class *luaClass;

    luaClass = (igLuaGlue::Class *)lua_touserdata(L, 1);
    if (luaClass == 0) {
        igLuaState::reportError("function getClassTags() requires class as argument");
        return 0;
    }
    lua_pushnumber(L, luaClass->_classTag);
    lua_pushnumber(L, luaClass->_luaIsOwnerTag);
    lua_pushnumber(L, luaClass->_cxxIsOwnerTag);
    return 3;
}

/* A bool array takes any number but 0 as true. */
template <>
int NumberArray<bool>::settable(lua_State *L)
{
    igLuaGlue::Class *clss = (igLuaGlue::Class *)lua_touserdata(L, -1);
    if (lua_type(L, 2) != LUA_TNUMBER) {
        igLuaState::reportError("%s: Non-number array access", clss->_name);
        return 0;
    }
    bool *array = (bool *)lua_touserdata(L, 1);
    int n = (int)lua_tonumber(L, 2);
    if (lua_type(L, 3) != LUA_TNUMBER) {
        igLuaState::reportError("Value to set must be number");
        return 0;
    }
    array[n] = lua_tonumber(L, 3) != 0;
    return 0;
}

/* Creates the array classes and every class a registrar names, those of the first pass first, lets each create its
 * methods and fields, then links the methods that share a name. */
void igLuaGlue::initialize()
{
    if (_MemPool == 0) {
        _MemPool = ((MemoryContextPools *)Memory_GetCurrentContextAlias())->getPool(16);
        ((igObject *)_MemPool)->ref();
        g_luaArrayClasses[kChar] = new (_MemPool) NumberArray<char>("igCharArray");
        g_luaArrayClasses[kUnsignedChar] = new (_MemPool) NumberArray<unsigned char>("igUnsignedCharArray");
        g_luaArrayClasses[kShort] = new (_MemPool) NumberArray<short>("igShortArray");
        g_luaArrayClasses[kUnsignedShort] = new (_MemPool) NumberArray<unsigned short>("igUnsignedShortArray");
        g_luaArrayClasses[kInt] = new (_MemPool) NumberArray<int>("igIntArray");
        g_luaArrayClasses[kUnsignedInt] = new (_MemPool) NumberArray<unsigned int>("igUnsignedIntArray");
        g_luaArrayClasses[kLong] = new (_MemPool) NumberArray<long long>("igLongArray");
        g_luaArrayClasses[kUnsignedLong] = new (_MemPool) NumberArray<unsigned long long>("igUnsignedLongArray");
        g_luaArrayClasses[kBool] = new (_MemPool) NumberArray<bool>("igBoolArray");
        g_luaArrayClasses[kFloat] = new (_MemPool) NumberArray<float>("igFloatArray");
        g_luaArrayClasses[kDouble] = new (_MemPool) NumberArray<double>("igDoubleArray");
        g_luaArrayClasses[kEnum] = g_luaArrayClasses[kInt];
        if (g_luaObjectTags == 0)
            g_luaObjectTags = igIntList::_instantiateFromPool(_MemPool);
        Registrar *registrar;
        for (registrar = Registrar::_First; registrar != 0; registrar = registrar->_next) {
            if (registrar->_pass == Registrar::kFirstPass)
                registrar->_lwrapper = registrar->_initFunc();
        }
        for (registrar = Registrar::_First; registrar != 0; registrar = registrar->_next) {
            if (registrar->_pass == Registrar::kSecondPass)
                registrar->_lwrapper = registrar->_initFunc();
        }
        for (registrar = Registrar::_First; registrar != 0; registrar = registrar->_next) {
            registrar->_lwrapper->registerMethods();
            registrar->_lwrapper->registerFields();
        }
        Registrar::_First = 0;
        Method::updateUniqueness();
    }
}

/* Forgets every reflected field the classes exposed. */
static inline void deleteMetaFields() {
    MetaFieldEntry::AllIterator it;
    while (it) {
        MetaFieldEntry *entry = it;
        it++;
        delete entry;
    }
}

/* Undoes initialize: empties the binding's tables, freeing what they own, and drops the
 * tag list and the pool. */
void igLuaGlue::shutdown() {
    Enum::Value::deleteValues();
    Enum::deleteEnums();
    Field::deleteFields();
    Method::deleteMethods();
    Class::deleteClasses();
    g_luaObjectTags->release();
    deleteMetaFields();
    igObject::release((igObject *)_MemPool);
}

/* Opens the binding in a state: makes the binding's tags (the first state keeps them), sets the
 * tag methods of undefined globals and of the object tags, adds the script functions `new`, `cast`
 * and `getClassTags`, registers every class and the bound functions, then collects garbage. */
void igLuaGlue::initializeLuaState(lua_State *L) {
    int nilTag;

    if (g_luaObjectTag == LUA_UNMADETAG) {
        g_luaObjectTag = lua_newtag(L);
        g_luaMetaObjectTag = lua_newtag(L);
        g_luaReservedTag = lua_newtag(L);
    } else {
        lua_newtag(L);
        lua_newtag(L);
        lua_newtag(L);
    }
    lua_pushnil(L);
    nilTag = lua_tag(L, -1);
    lua_settop(L, -2);
    lua_pushcclosure(L, getglobal, 0);
    lua_settagmethod(L, nilTag, "getglobal");
    lua_pushcclosure(L, setglobal, 0);
    lua_settagmethod(L, nilTag, "setglobal");
    lua_pushcclosure(L, igObject_gettable, 0);
    lua_settagmethod(L, g_luaObjectTag, "gettable");
    lua_pushcclosure(L, igObject_settable, 0);
    lua_settagmethod(L, g_luaObjectTag, "settable");
    lua_pushcclosure(L, igObject_gc, 0);
    lua_settagmethod(L, g_luaObjectTag, "gc");
    lua_pushcclosure(L, igObject_constructor, 0);
    lua_settagmethod(L, g_luaMetaObjectTag, "function");
    lua_pushcclosure(L, newPeer, 0);
    lua_setglobal(L, "new");
    lua_pushcclosure(L, cast, 0);
    lua_setglobal(L, "cast");
    lua_pushcclosure(L, getClassTags, 0);
    lua_setglobal(L, "getClassTags");
    for (Class::AllIterator it; it; it++) {
        ((Class *)it)->registerWithLua(L);
    }
    Method::registerWithLua(L);
    lua_dostring(L, "collectgarbage()");
}

/* The C++ object a script table stands for, in its `peer` field. */
void *igLuaGlue::isPeer(lua_State *L, int index) {
    void *peer;

    if (lua_type(L, index) != LUA_TTABLE) {
        return 0;
    }
    lua_pushstring(L, "peer");
    lua_rawget(L, index);
    peer = lua_touserdata(L, -1);
    lua_settop(L, -2);
    return peer;
}

/* The script function `new(table)`: follows the `base` fields to the class the table derives
 * from, runs its peer constructor (else its constructor) and links the new object's table to
 * the argument as its base. */
int igLuaGlue::newPeer(lua_State *L) {
    Class *luaClass;
    char *peerName;
    lua_CFunction construct;

    if (LUA_TTABLE != lua_type(L, 1)) {
        igLuaState::reportError("function new() requires base class table as argument!");
    }
    do {
        lua_pushstring(L, "base");
        lua_rawget(L, -2);
    } while (lua_type(L, -1) == LUA_TTABLE);
    luaClass = (Class *)lua_touserdata(L, -1);
    if (0 == luaClass) {
        igLuaState::reportError("new() requires that root table in table hierarchy have variable 'base = SomeC++Class'");
        return 0;
    }
    peerName = new char[strlen(luaClass->_name) + 5];
    sprintf(peerName, "%sPeer", luaClass->_name);
    lua_getglobals(L);
    lua_pushstring(L, peerName);
    lua_rawget(L, -2);
    construct = lua_tocfunction(L, -1);
    delete[] peerName;
    if (construct == 0) {
        lua_settop(L, -2);
        lua_pushstring(L, luaClass->_name);
        lua_rawget(L, -2);
        construct = lua_tocfunction(L, -1);
        if (!construct) {
            igLuaState::reportError("new() Cannot find peer constructor %s()", luaClass->_name);
            return 0;
        }
    }
    construct(L);
    lua_pushstring(L, "base");
    lua_pushvalue(L, 1);
    lua_rawset(L, -3);
    return 1;
}

/* The script function `cast(className, object)`: the object as userdata of the named class, when
 * that class derives from the object's. Both tests compare the same way round. */
int igLuaGlue::cast(lua_State *L) {
    const char *className;
    Class *from;
    Class *to;
    void *object;
    bool derived;
    Class *c;

    if (lua_type(L, 1) != LUA_TSTRING) {
        igLuaState::reportError("function cast() requires classname as first arg");
    }
    if (lua_type(L, 2) != LUA_TUSERDATA) {
        igLuaState::reportError("function cast() requires userdata object as second arg");
    }
    className = lua_tostring(L, 1);
    from = Class::findClass(lua_tag(L, 2));
    if (from == 0) {
        return 0;
    }
    to = Class::findClass(className);
    if (to == 0) {
        return 0;
    }
    object = lua_touserdata(L, 2);
    derived = false;
    for (c = to; c != 0; c = c->_parent) {
        if (c == from) {
            derived = true;
        }
    }
    if (!derived) {
        for (c = to; c != 0; c = c->_parent) {
            if (c == from) {
                derived = true;
            }
        }
    }
    if (!derived) {
        return 0;
    }
    lua_pushusertag(L, object, from->_luaIsOwnerTag != 0 ? to->_luaIsOwnerTag : to->_cxxIsOwnerTag);
    return 1;
}
}
}
#pragma pop
