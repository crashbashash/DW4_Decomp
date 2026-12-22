#ifndef DW4_GAME_BEMODELCTRLSUBCOM_H
#define DW4_GAME_BEMODELCTRLSUBCOM_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* What goes on beside a model's sequence: its hit boxes, effects and sounds, each at its frame. 12 bytes. */
class beModelCtrlSubCom : public igObject {
public:
    igSmartPointer<igObjectList> _comList;         /* +8 */
    IG_OBJECT_DEFINE(beModelCtrlSubCom)
private:
    static igMetaField *k_comList;
public:
    void update(beBaseInfoRam *ram);
    void stopAll(beBaseInfoRam *ram);
    void stopType(beBaseInfoRam *ram, igMetaObject *metaObject);
    void addEffect(const char *modelName, const char *seqName, float startFrame, const igVec3f &offset, igVec3f rotation, bool isSeqDead, bool isPositionLock);
    void addHitBox(beModelCtrlHITBOX *hitBox);
    void addSound(const char *sndName, float startFrame);
};
}
}

#endif
