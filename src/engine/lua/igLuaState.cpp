#include "src/engine/lua/LuaLibrary.h"

#pragma push
#pragma readonly_strings on
namespace Gap {
namespace Lua {

const char *igLuaState::errorTypes[] = {"NONE", "LUA_ERRRUN", "LUA_ERRFILE", "LUA_ERRSYNTAX", "LUA_ERRMEM", "LUA_ERRERR"};
igLuaState::ErrorHandler igLuaState::_ErrorHandler;
void *igLuaState::_ErrorHandlerData;
}
}
Gap::Lua::igLuaState *g_currentLuaState;
namespace Gap {
namespace Lua {

bool igLuaState::_Multithread;
}
}
int g_luaStateSlot;
int g_threadLocalNextSlot;
Gap::Core::igSemaphore *g_threadLocalSemaphore;

namespace Gap {
namespace Lua {

ThreadLocalEntry::ThreadLocalEntry(void *thread, int slot, void *value)
    : Hashed<ThreadLocalEntry, 4>(hash(thread, slot))
{
    _slot = slot;
    _value = value;
    _thread = thread;
}

ThreadLocalEntry::~ThreadLocalEntry()
{
}

/* Sets the calling thread's value of a slot. */
void setThreadLocal(int slot, void *value)
{
    setThreadLocal(Gap::Core::igThreadManager::getThreadManager()->getCallingThread(), slot, value);
}

/* Sets a thread's value of a slot, when the thread has taken it. */
void setThreadLocal(void *thread, int slot, void *value)
{
    SemaphoreLock lock(g_threadLocalSemaphore);

    for (ThreadLocalEntry::Iterator it(ThreadLocalEntry::hash(thread, slot)); it; it++) {
        ThreadLocalEntry *entry = it;
        if (entry->_slot == slot && entry->_thread == thread) {
            entry->_value = value;
            return;
        }
    }
}

/* Takes the next slot, giving it `value` on the calling thread. */
int newThreadLocal(void *value)
{
    if (g_threadLocalSemaphore == 0) {
        igSemaphore *semaphore = igSemaphore::_instantiateFromPool(0);
        g_threadLocalSemaphore = semaphore;
        semaphore->activate();
    } else {
        g_threadLocalSemaphore->ref();
    }
    SemaphoreLock lock(g_threadLocalSemaphore);
    new ThreadLocalEntry(Gap::Core::igThreadManager::getThreadManager()->getCallingThread(), g_threadLocalNextSlot++, value);
    return g_threadLocalNextSlot - 1;
}

/* Frees a slot: deletes every thread's entry for it, dropping one semaphore reference with each, and destroys the
 * semaphore when only this call's own reference is left. */
void deleteThreadLocal(int slot)
{
    g_threadLocalSemaphore->ref();
    {
        SemaphoreLock lock(g_threadLocalSemaphore);
        ThreadLocalEntry::AllIterator it;
        while (it) {
            ThreadLocalEntry *entry = it;
            it++;
            if (entry->_slot == slot) {
                delete entry;
                g_threadLocalSemaphore->release();
            }
        }
    }
    if (g_threadLocalSemaphore->getRefCount() == 1) {
        g_threadLocalSemaphore->deactivate();
        g_threadLocalSemaphore->release();
        g_threadLocalSemaphore = 0;
    } else {
        g_threadLocalSemaphore->release();
    }
}

/* Makes a state the one the bindings run in: per thread, or for every thread. */
void igLuaState::setThreadLuaState(igLuaState *state) {
    if (_Multithread) {
        setThreadLocal(g_luaStateSlot, state);
        return;
    }
    g_currentLuaState = state;
}

/* Opens the Lua state in the object's memory pool with the standard libraries and the glue's. */
void igLuaState::userConstruct(int flag) {
    igMemoryPool *pool;
    lua_State *L;

    pool = (igMemoryPool *)getMemoryPool();
    pool = g_useOwnerAllocator != 0 ? pool : (igMemoryPool *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleLevel);
    _memPool = pool;
    _luaState = lua_open(0, (igMemoryPoolView *)_memPool.get());
    if (!_Multithread) {
        setThreadLuaState(this);
    }
    g_luaStateSlot = newThreadLocal(_luaState);
    L = _luaState;
    lua_baselibopen(L);
    lua_strlibopen(L);
    lua_mathlibopen(L);
    igLuaGlue::initializeLuaState(L);
}

void igLuaState::userDestruct() {
    lua_close(_luaState);
    deleteThreadLocal(g_luaStateSlot);
}

int igLuaState::runString(const char *source) {
    int status = lua_dostring(_luaState, source);
    if (status != 0) {
        reportError("igLuaState::runString() failed - reason %s", errorTypes[status]);
    }
    return status;
}

int igLuaState::runFile(const char *path) {
    int status = lua_dofile(_luaState, path);
    if (status != 0) {
        reportError("igLuaState::runFile(%s) failed - reason %s", path, errorTypes[status]);
    }
    return status;
}

int igLuaState::runBuffer(const char *buffer, unsigned int size, const char *name) {
    int status = lua_dobuffer(_luaState, buffer, size, name);
    if (status != 0) {
        reportError("igLuaState::runBuffer(%s) failed - reason %s", name, errorTypes[status]);
    }
    return status;
}

void igLuaState::setErrorHandler(ErrorHandler handler, void *data)
{
    _ErrorHandler = handler;
    _ErrorHandlerData = data;
}

igLuaState::ErrorHandler igLuaState::getErrorHandler(void **data)
{
    if (data) {
        *data = _ErrorHandlerData;
    }
    return _ErrorHandler;
}

/* Formats a binding error and hands it to the registered handler. */
void igLuaState::reportError(const char *format, ...) {
    char message[4096];
    va_list args;

    va_start(args, format);
    vsprintf(message, format, args);
    if (_ErrorHandler != 0) {
        _ErrorHandler(message, _ErrorHandlerData);
    }
}
}
}
#pragma pop
