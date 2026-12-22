#ifndef DW4_LUA_LIBRARY_H
#define DW4_LUA_LIBRARY_H

#include "dw4/lua/lua.h"
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/lua/igLuaGlue.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/StringPool.h"
#include "dw4/support/ClassRegistration.h"
#include "src/third_party/libc/stdarg.h"
#include <string.h>

/* The library front: the registration latch. */
extern "C" void LuaLibrary_MarkRegistered(void);

/* Stock Lua's internals and the C runtime's, which only the library uses. */
enum { SEEK_SET = 0, SEEK_END = 2 };
void *luaM_realloc(lua_State *L, void *block, unsigned int size);
void lua_setglobal(lua_State *L, const char *name);
extern "C" int sprintf(char *buffer, const char *format, ...);
extern "C" int vsprintf(char *buffer, const char *format, va_list args);

enum { LUA_ANYTAG = -1 };
/* The binding's tags until the first state opens the library and makes them. */
enum { LUA_UNMADETAG = -9999 };

extern "C" {
extern Gap::Core::igIntList *g_luaObjectTags; /* the tags of userdata that are Alchemy objects, sorted */
extern igLuaGlue::Class *g_luaArrayClasses[igLuaGlue::kNumTypeEnums];
extern igLuaGlue::Class *g_luaGlobalClass; /* the class of no name: global functions and variables */
extern int g_luaClassesAwaitingBase;       /* classes made before the parent they name */
extern int g_luaObjectTag;
extern int g_luaMetaObjectTag;
extern int g_luaReservedTag;
extern const char *g_luaOperatorEvents[];
extern Gap::Lua::igLuaState *g_currentLuaState;
extern int g_luaStateSlot;
extern int g_threadLocalNextSlot;
extern Gap::Core::igSemaphore *g_threadLocalSemaphore;
}

inline void *operator new(unsigned int, void *memory) {
    return memory;
}

inline void *operator new(unsigned int size, igMemoryPoolView *pool) {
    return Memory_AllocateBufferDirect(size, pool);
}

namespace Gap {
namespace Lua {

/* A reflected field scripts can reach by its class and name. */
class MetaFieldEntry : public Hashed<MetaFieldEntry, 10> {
public:
    ::igMetaObject *_meta;
    ::igMetaField *_field;

    MetaFieldEntry(::igMetaObject *meta, ::igMetaField *field)
        : Hashed<MetaFieldEntry, 10>(hashVoidString(meta, (const char *)field->_fieldName)) {
        _meta = meta;
        _field = field;
    }
    void operator delete(void *memory) { Memory_FreeBufferWithAllocator(memory, igLuaGlue::_MemPool); }
};

/* A plain C array of numbers a script makes, indexes and frees: the array is the userdata, the class the upvalue. */
template <class T>
class NumberArray : public igLuaGlue::Class {
public:
    NumberArray(const char *name) : igLuaGlue::Class(name, 0, &gc, 0, &gettable, &settable, &constructor) {}

    static int gc(lua_State *L) {
        delete[] (T *)lua_touserdata(L, 1);
        return 0;
    }
    static int gettable(lua_State *L) {
        igLuaGlue::Class *clss = (igLuaGlue::Class *)lua_touserdata(L, -1);
        if (lua_type(L, 2) != LUA_TNUMBER) {
            igLuaState::reportError("%s: Non-number array access", clss->_name);
            return 0;
        }
        T *array = (T *)lua_touserdata(L, 1);
        lua_pushnumber(L, array[(int)lua_tonumber(L, 2)]);
        return 1;
    }
    static int settable(lua_State *L) {
        igLuaGlue::Class *clss = (igLuaGlue::Class *)lua_touserdata(L, -1);
        if (lua_type(L, 2) != LUA_TNUMBER) {
            igLuaState::reportError("%s: Non-number array access", clss->_name);
            return 0;
        }
        T *array = (T *)lua_touserdata(L, 1);
        int n = (int)lua_tonumber(L, 2);
        if (lua_type(L, 3) != LUA_TNUMBER) {
            igLuaState::reportError("Value to set must be number");
            return 0;
        }
        array[n] = (T)lua_tonumber(L, 3);
        return 0;
    }
    static int constructor(lua_State *L) {
        int n;
        if (lua_gettop(L) != 0)
            n = (int)lua_tonumber(L, -2);
        else
            n = 1;
        T *array = new T[n];
        lua_pushusertag(L, array, ((igLuaGlue::Class *)lua_touserdata(L, -1))->_luaIsOwnerTag);
        return 1;
    }
};
template <> int NumberArray<bool>::settable(lua_State *L);

int getClassTags(lua_State *L);

/* A thread's value of a slot, hashed by the two words xored. */
class ThreadLocalEntry : public Hashed<ThreadLocalEntry, 4> {
public:
    int _slot;
    void *_value;
    void *_thread;

    static inline unsigned int hash(void *thread, int slot) { return (unsigned int)thread ^ slot; }
    ThreadLocalEntry(void *thread, int slot, void *value);
    ~ThreadLocalEntry();
};

void setThreadLocal(int slot, void *value);
void setThreadLocal(void *thread, int slot, void *value);
int newThreadLocal(void *value);
void deleteThreadLocal(int slot);

/* Holds the semaphore for its lifetime. */
struct SemaphoreLock {
    igSemaphore *_semaphore;

    SemaphoreLock(igSemaphore *semaphore) {
        _semaphore = semaphore;
        _semaphore->obtainResource(true);
    }
    ~SemaphoreLock() { _semaphore->releaseResource(); }
};
}
}

#endif
