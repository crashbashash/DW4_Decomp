#ifndef DW4_GAME_BETARGETOBJ_H
#define DW4_GAME_BETARGETOBJ_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec3fList.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* Finds the player or enemy nearest to a model or most nearly ahead of it, and the middle of the players.
 * 28 bytes. */
class beTargetObj : public igInfoManager {
public:
    igSmartPointer<igVec3fList> _playerPosList;    /* +16 */
    igSmartPointer<igIntList> _playerRamNoList;    /* +20 */
    igSmartPointer<igVec3fList> _enemyPosList;     /* +24 */
    IG_OBJECT_DEFINE(beTargetObj)
    static igMetaField *k_playerPosList;
    static igMetaField *k_playerRamNoList;
    static igMetaField *k_enemyPosList;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    float getOriginHeading();
    static float getTargetBearing(float offset);
    static float getTargetDistanceSq();
    static igVec3f *getOrigin();
    static igVec3f *getTargetPosition();
    static bool getPlayerCentre(igVec3f &out);
    static int getTargetRamNo();
    static bool selectTarget(const igMatrix44f &matrix, const char *group, const char *mode);
    static bool setTarget(const igMatrix44f &matrix, const igVec3f &position);
    bool targetEnemy(igVec3f from, int nearest);
    bool targetPlayer(igVec3f from, int nearest);
    void findFacing(igVec3fList *positions, igIntList *ramNos, igVec3f from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo);
    void findNearest(igVec3fList *positions, igIntList *ramNos, igVec3f from, igVec3f *outPosition, float *outDistanceSq, int *outRamNo);
    void gatherPositions(igVec3fList *positions, igIntList *ramNos, char *group, char *message);
};
}
}

#endif
