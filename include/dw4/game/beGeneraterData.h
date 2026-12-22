#ifndef DW4_GAME_BEGENERATERDATA_H
#define DW4_GAME_BEGENERATERDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beGeneraterPlayerDataList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec3fList.h"

namespace Gap {
namespace Bec {
/* One group of enemies: which kind, where, when it starts, how it fills up again, and the script to run when all
 * are beaten. 68 bytes. */
class beGeneraterData : public igNamedObject {
public:
    igVec3f _pos;                                  /* +12 */
    bool _genePosIsGlobal;                         /* +24 */
    char _pad25[3];
    igSmartPointer<igVec3fList> _genePosList;      /* +28 */
    igSmartPointer<igFloatList> _geneRotYRadianList; /* +32 */
    int _geneEnemyId;                              /* +36 */
    igStringRef _geneEnemySeq;                     /* +40 */
    igStringRef _startModeStr;                     /* +44 */
    float _startData;                              /* +48 */
    igStringRef _fillModeStr;                      /* +52 */
    float _fillData;                               /* +56 */
    igStringRef _callLua;                          /* +60 */
    igSmartPointer<beGeneraterPlayerDataList> _playerDataList; /* +64 */
    IG_OBJECT_DEFINE(beGeneraterData)
private:
    static igMetaField *k_pos;
public:
    static igMetaField *k_genePosIsGlobal;
    static igMetaField *k_genePosList;
    static igMetaField *k_geneRotYRadianList;
    static igMetaField *k_geneEnemyId;
    static igMetaField *k_geneEnemySeq;
    static igMetaField *k_startModeStr;
    static igMetaField *k_startData;
    static igMetaField *k_fillModeStr;
    static igMetaField *k_fillData;
    static igMetaField *k_callLua;
    static igMetaField *k_playerDataList;
    inline const igVec3f &getPos() const { return _pos; }
};
}
}

#endif
