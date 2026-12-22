#ifndef DW4_GAME_BELUA_H
#define DW4_GAME_BELUA_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoList.h"
#include "dw4/game/beLuaState.h"
#include "dw4/lua/igLuaGlue.h"

namespace Gap {
namespace Bec {
/* Runs the scripts of a stage, by name, from the loaded files or from the disc. 32 bytes. */
class beLua : public igInfoManager {
public:
    beSystem *_system;                             /* +16 */
    igSmartPointer<beBaseInfoList> _infoList;      /* +20 */
    igSmartPointer<beLuaState> _luaState;          /* +24 */
    igSmartPointer<Gap::Lua::igLuaGlue> _luaGlue;  /* +28 */
    IG_OBJECT_DEFINE(beLua)
    static igMetaField *k_system;
    static igMetaField *k_infoList;
    static igMetaField *k_luaState;
    static igMetaField *k_luaGlue;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    int runNamedChunk(const char *name, const char *directory);
    void resetLuaState();
};
}
}

#endif
