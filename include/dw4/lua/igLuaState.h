#ifndef DW4_IGLUASTATE_H
#define DW4_IGLUASTATE_H
#include "dw4/lua/lua.h"
#include "dw4/lua/LuaBinding.h"

struct CallbackArray;
namespace Gap { namespace Lua { class igLuaState; } }

extern "C" {

extern Gap::Lua::igLuaState *g_currentLuaState;
extern int g_luaStateSlot;
extern int g_threadLocalNextSlot;
extern Gap::Core::igSemaphore *g_threadLocalSemaphore;
void ThreadLocal_Set(int slot, void *value);
void ThreadLocal_SetForThread(void *thread, int slot, void *value);
int ThreadLocal_NewSlot(void *value);
void ThreadLocal_FreeSlot(int slot);

}

#endif
