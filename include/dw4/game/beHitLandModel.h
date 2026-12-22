#ifndef DW4_GAME_BEHITLANDMODEL_H
#define DW4_GAME_BEHITLANDMODEL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beHitLandModelOrder.h"
#include "dw4/game/beHitLandModelTraversal.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/scenegraph/igProbe.h"
#include "dw4/scenegraph/igSg.h"

class igHit;

namespace Gap {
namespace Bec {
/* Knows the walls and floors of a stage and finds what a model touches. 112 bytes. */
class beHitLandModel : public beBaseInfoManager {
public:
    enum Message { CHECKWALL, CHECKWALLFULL, CHECKLAND, ONHIT, OFFHIT };
    igSmartPointer<beHitLandModelOrder> _order;    /* +32 */
    igSmartPointer<beHitLandModelTraversal> _hitTraversal; /* +36 */
    igSmartPointer<igProbe> _probe;                /* +40 */
    bool _isHitWall;                               /* +44 */
    char _pad45[3];
    igMatrix44f _mat90;                            /* +48 */
    IG_OBJECT_DEFINE(beHitLandModel)
    static igMetaField *k_order;
    static igMetaField *k_hitTraversal;
    static igMetaField *k_probe;
    static igMetaField *k_isHitWall;
    static igMetaField *k_mat90;
    static igMetaEnum *getMessageMetaEnum();
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    static igMetaEnum *Message_Meta;
public:
    void checkWall();
    void checkWallFull();
    void findLand();
    void traceOrder(beHitLandModelOrder *order);
    void updateBound(float *bound, float *value, int isMin);
    bool boundsOverlapXZ(float *boundMax, float *rayMax, float *boundMin, float *rayMin);
    static Gap::Sg::IG_TRAVERSAL_RETURN hitProc(igTraversal *traversal, igNode *node, igHit *hit);
};
}
}

#endif
