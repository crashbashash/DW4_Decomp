#ifndef DW4_GAME_BEMODELCTRLAIMAP_H
#define DW4_GAME_BEMODELCTRLAIMAP_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beModelCtrlAIDataList.h"

namespace Gap {
namespace Bec {
/* A way for an enemy to behave: four distances from its target, each with what it may do there. 52 bytes. */
class beModelCtrlAIMap : public igNamedObject {
public:
    float _x1Square;                               /* +12 */
    float _x2Square;                               /* +16 */
    float _x3Square;                               /* +20 */
    float _rotLimiter;                             /* +24 */
    igSmartPointer<beModelCtrlAIDataList> _zoneA;  /* +28 */
    igSmartPointer<beModelCtrlAIDataList> _zoneB;  /* +32 */
    igSmartPointer<beModelCtrlAIDataList> _zoneC;  /* +36 */
    igSmartPointer<beModelCtrlAIDataList> _zoneD;  /* +40 */
    igStringRef _targetType;                       /* +44 */
    igStringRef _targetMode;                       /* +48 */
    IG_OBJECT_DEFINE(beModelCtrlAIMap)
private:
    static igMetaField *k_x1Square;
public:
    static igMetaField *k_x2Square;
    static igMetaField *k_x3Square;
    static igMetaField *k_rotLimiter;
    static igMetaField *k_zoneA;
    static igMetaField *k_zoneB;
    static igMetaField *k_zoneC;
    static igMetaField *k_zoneD;
    static igMetaField *k_targetType;
    static igMetaField *k_targetMode;
    inline void setTargetType(const char *targetTypeParam) { _targetType = targetTypeParam; }
};
}
}

#endif
