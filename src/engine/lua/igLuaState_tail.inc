const char *Gap::Lua::igLuaState::errorTypes[] = {"NONE", "LUA_ERRRUN", "LUA_ERRFILE", "LUA_ERRSYNTAX", "LUA_ERRMEM", "LUA_ERRERR"};
Gap::Lua::igLuaState::ErrorHandler Gap::Lua::igLuaState::_ErrorHandler;
void *Gap::Lua::igLuaState::_ErrorHandlerData;
Gap::Lua::igLuaState *g_currentLuaState;
bool Gap::Lua::igLuaState::_Multithread;
int g_luaStateSlot;
int g_threadLocalNextSlot;
Gap::Core::igSemaphore *g_threadLocalSemaphore;

ThreadLocalEntry::ThreadLocalEntry(void *thread, int slot, void *value) {
    key = (unsigned int)thread ^ slot;
    next = 0;
    prev = 0;
    ThreadLocalTable_Insert(this);
    this->slot = slot;
    this->value = value;
    this->thread = thread;
}

ThreadLocalEntry::~ThreadLocalEntry() {
}

/* Sets the calling thread's value of a slot. */
void ThreadLocal_Set(int slot, void *value) {
    ThreadLocal_SetForThread(g_threadManager->GetCurrentThread(), slot, value);
}

/* Sets a thread's value of a slot, when the thread has taken it. */
void ThreadLocal_SetForThread(void *thread, int slot, void *value) {
    LuaSemaphoreLock lock(g_threadLocalSemaphore);

    for (ThreadLocalIterator it(ThreadLocalTable_Key(thread, slot)); it.isValid(); it++) {
        ThreadLocalEntry *entry = it.get();
        if (entry->slot == slot && entry->thread == thread) {
            entry->value = value;
            return;
        }
    }
}

/* Takes the next slot, giving it `value` on the calling thread. */
int ThreadLocal_NewSlot(void *value) {
    if (g_threadLocalSemaphore == 0) {
        Gap::Core::igSemaphore *semaphore = Gap::Core::igSemaphore::_instantiateFromPool(0);
        g_threadLocalSemaphore = semaphore;
        semaphore->activate();
    } else {
        g_threadLocalSemaphore->ref();
    }
    LuaSemaphoreLock lock(g_threadLocalSemaphore);
    new ThreadLocalEntry(g_threadManager->GetCurrentThread(), g_threadLocalNextSlot++, value);
    return g_threadLocalNextSlot - 1;
}

/* Frees a slot: deletes every thread's entry for it, dropping one semaphore reference with each,
 * and destroys the semaphore when only this call's own reference is left. */
void ThreadLocal_FreeSlot(int slot) {
    g_threadLocalSemaphore->ref();
    {
        LuaSemaphoreLock lock(g_threadLocalSemaphore);
        ThreadLocalWalker it;
        while (it.isValid()) {
            ThreadLocalEntry *entry = it.get();
            it++;
            if (entry->slot == slot) {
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

namespace Gap {
namespace Lua {

/* Makes a state the one the bindings run in: per thread, or for every thread. */
void igLuaState::setThreadLuaState(igLuaState *state) {
    if (_Multithread) {
        ThreadLocal_Set(g_luaStateSlot, state);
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
    g_luaStateSlot = ThreadLocal_NewSlot(_luaState);
    L = _luaState;
    lua_baselibopen(L);
    lua_strlibopen(L);
    lua_mathlibopen(L);
    LuaGlue_OpenLibrary(L);
}

void igLuaState::userDestruct() {
    lua_close(_luaState);
    ThreadLocal_FreeSlot(g_luaStateSlot);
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
