#ifndef DW4_GAME_BELUASTATE_H
#define DW4_GAME_BELUASTATE_H

#include "dw4/lua/igLuaState.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The game's Lua interpreter, which reads its scripts through the sound library's file system. 24 bytes. */
class beLuaState : public igLuaState {
public:
    char *_lp;                                     /* +20 */
    IG_OBJECT_DEFINE(beLuaState)
    static igMetaField *k_lp;
    virtual void userRelease();
    virtual int runString(const char *script);
    virtual int runFile(const char *fileName);
    virtual int runBuffer(const char *buf, unsigned int size, const char *name);
};
}
}

#endif
