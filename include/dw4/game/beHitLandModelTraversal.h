#ifndef DW4_GAME_BEHITLANDMODELTRAVERSAL_H
#define DW4_GAME_BEHITLANDMODELTRAVERSAL_H

#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beHitLandModelOrder.h"

namespace Gap {
namespace Bec {
/* Walks through the walls and floors with the rays of an order. 72 bytes. */
class beHitLandModelTraversal : public igIntersectTraversal {
public:
    igSmartPointer<beHitLandModelOrder> _order;    /* +64 */
    char _pad68[4];
    IG_OBJECT_DEFINE(beHitLandModelTraversal)
    static igMetaField *k_order;
    inline void setOrder(beHitLandModelOrder *order) { _order = order; }
};
}
}

#endif
