#ifndef DW4_LUA_IGLUASTATE_H
#define DW4_LUA_IGLUASTATE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

struct lua_State;

namespace Gap {
namespace Lua {
/* A Lua interpreter that runs scripts from text and files. 20 bytes. */
class igLuaState : public igNamedObject {
public:
    typedef void (*ErrorHandler)(const char *message, void *data);
    lua_State *_luaState;                          /* +12 */
    igSmartPointer<igMemoryPool> _memPool;         /* +16 */
    IG_OBJECT_DEFINE(igLuaState)
private:
    static igMetaField *k_luaState;
public:
    static igMetaField *k_memPool;
protected:
    static ErrorHandler _ErrorHandler;
public:
    static void *_ErrorHandlerData;
    static bool _Multithread;
    static const char *errorTypes[];
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    static void setThreadLuaState(igLuaState *lstate);
    virtual int runString(const char *script);
    virtual int runFile(const char *fileName);
    virtual int runBuffer(const char *buf, unsigned int size, const char *name);
    static void setErrorHandler(ErrorHandler handler, void *data = 0);
    static ErrorHandler getErrorHandler(void **data = 0);
    static void reportError(const char *format, ...);
};
}
}

#endif
