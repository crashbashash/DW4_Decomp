#ifndef DW4_COLLISION_IGCOLLISIONGRID_H
#define DW4_COLLISION_IGCOLLISIONGRID_H

#include "dw4/core/igObject.h"
#include "dw4/collision/igCollisionCellList.h"
#include "dw4/collision/igCollisionGroupList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABox.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Collision {
/* A box divided into cells, so that only things in the same cell are tested for a collision. 76 bytes. */
class igCollisionGrid : public igObject {
public:
    igSmartPointer<igCollisionCellList> _cells;    /* +8 */
    igSmartPointer<igCollisionCellList> _activeCells; /* +12 */
    int _sizeX;                                    /* +16 */
    int _sizeY;                                    /* +20 */
    int _sizeZ;                                    /* +24 */
    float _maxRadius;                              /* +28 */
    int _maxPriority;                              /* +32 */
    igSmartPointer<igCollisionCellList> _processedCells; /* +36 */
    igSmartPointer<igCollisionGroupList> _checkedGroups; /* +40 */
    igSmartPointer<igCollisionGroupList> _dynamicCollisions; /* +44 */
    igSmartPointer<igCollisionGroupList> _staticCollisions; /* +48 */
    igSmartPointer<igCollisionGroupList> _lostGroups; /* +52 */
    igSmartPointer<igAABox> _bound;                /* +56 */
    igVec3f _deltas;                               /* +60 */
    int _rate;                                     /* +72 */
    IG_OBJECT_DEFINE(igCollisionGrid)
private:
    static igMetaField *k_cells;
public:
    static igMetaField *k_activeCells;
    static igMetaField *k_processedCells;
    static igMetaField *k_checkedGroups;
    static igMetaField *k_dynamicCollisions;
    static igMetaField *k_staticCollisions;
    static igMetaField *k_lostGroups;
    static igMetaField *k_sizeX;
    static igMetaField *k_sizeY;
    static igMetaField *k_sizeZ;
    static igMetaField *k_maxRadius;
    static igMetaField *k_bound;
    static igMetaField *k_deltas;
    static igMetaField *k_rate;
    static igMetaField *k_maxPriority;
    virtual int resetGroupCollisions(igCollisionGroupList *groups, int start);
    virtual int clearCollisions();
    void setSize(int sizeX, int sizeY, int sizeZ);
    void createCells();
    void getCellIndex(const float *point, int *x, int *y, int *z) const;
    void insertStaticGroup(igCollisionGroup *group);
};
}
}

#endif
