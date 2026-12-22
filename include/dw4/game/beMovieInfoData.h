#ifndef DW4_GAME_BEMOVIEINFODATA_H
#define DW4_GAME_BEMOVIEINFODATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/scenegraph/igSceneInfo.h"

namespace Gap {
namespace Bec {
/* 28 bytes */
class beMovieInfoData : public beBaseInfoData {
public:
    igStringRef _parentLayer;                      /* +16 */
    igStringRef _callLuaName;                      /* +20 */
    igSmartPointer<igSceneInfo> _sceneInfo;        /* +24 */
    IG_OBJECT_DEFINE(beMovieInfoData)
private:
    static igMetaField *k_parentLayer;
public:
    static igMetaField *k_callLuaName;
    static igMetaField *k_sceneInfo;
};
}
}

#endif
