#ifndef DW4_GAME_BESHADOW01_H
#define DW4_GAME_BESHADOW01_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beShadow01InfoList.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* Casts the shadows of a stage from a light that stands above the middle of the players. 48 bytes. */
class beShadow01 : public beBaseInfoManager {
public:
    igSmartPointer<beShadow01InfoList> _svInfoList; /* +32 */
    igVec3f _savePos;                              /* +36 */
    IG_OBJECT_DEFINE(beShadow01)
    static igMetaField *k_svInfoList;
    static igMetaField *k_savePos;
    inline const igVec3f &getSavePos() const { return _savePos; }
    virtual bool appendInfo(igInfo *info);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
private:
    void attachPendingInfos(beShadow01Info *info);
};
}
}

#endif
