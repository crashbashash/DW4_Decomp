#ifndef DW4_COLLISION_IGCOLLISIONINFO_H
#define DW4_COLLISION_IGCOLLISIONINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/collision/igCollisionGrid.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Collision {
/* The collision grid of a file. 24 bytes. */
class igCollisionInfo : public igInfo {
public:
    igSmartPointer<igCollisionGrid> _grid;         /* +20 */
    IG_OBJECT_DEFINE(igCollisionInfo)
private:
    static igMetaField *k_grid;
public:
    inline void setGrid(igCollisionGrid *gridParam) { _grid = gridParam; }
};
}
}

#endif
