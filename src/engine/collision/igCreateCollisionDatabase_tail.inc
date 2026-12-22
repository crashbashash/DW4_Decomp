#include "dw4/core/igMetaObject.h"
#include "dw4/maths/igVolume.h"
#include "dw4/support/emptyString.h"
#include "dw4/base/igIterateGraph.h"
static inline Gap::Math::igAABox *asAABox(igObject *o) {
    if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(Gap::Math::igAABox::getClassMeta()) != 0) return (Gap::Math::igAABox *)o;
    return 0;
}

static inline void assignObject(int &slot, igObject *object) {
    if (object != 0) object->_refCount = object->_refCount + 1;
    igObject::release((igObject *)slot);
    slot = (int)object;
}

static inline void setBound(igCollisionGroup *group, igObject *bound) {
    if (bound != 0) bound->_refCount = bound->_refCount + 1;
    igObject::release((igObject *)group->_bound);
    group->_bound = (int)bound;
}

extern "C" void igCreateCollisionDatabase_WriteDatabase(igCreateCollisionDatabase *self);
/* Writes the grid to an IGB file as the grid of an igCollisionInfo. */
void igCreateCollisionDatabase_WriteDatabase(igCreateCollisionDatabase *self) {
    igSmartPointer<Gap::Core::igIGBFile> file = Gap::Core::igIGBFile::_instantiateRef();
    file->setDirectoryName((const char *)self->_fileName);
    igSmartPointer<Gap::Collision::igCollisionInfo> info = Gap::Collision::igCollisionInfo::_instantiateRef();
    info->setGrid((Gap::Collision::igCollisionGrid *)self->_grid);
    file->appendInfo(info);
    file->writeFile((const char *)self->_fileName);
}

/* Builds the collision grid over `root`: sized to the scene's bound, with one static collision group
 * per collidable geometry, each bounded by its sphere in world space; writes the database when named. */
extern "C" int igCreateCollisionDatabase_Apply(igCreateCollisionDatabase *self, igNode **root);
int igCreateCollisionDatabase_Apply(igCreateCollisionDatabase *self, igNode **root) {
    if (*root == 0) return 0;
    Gap::Math::igAABox *bound = asAABox((igObject *)(*root)->_bound);
    if (bound == 0) return 0;
    if (self->_staticGroupType == 0 || igMetaObject_IsOfType((igMetaObject *)self->_staticGroupType, Gap::Collision::igCollisionGroup::getClassTypeSafe()) == 0) {
        assignObject(self->_staticGroupType, (igObject *)Gap::Collision::igCollisionGroup::getClassTypeSafe());
    }
    if (self->_gridType != 0 && igMetaObject_IsOfType((igMetaObject *)self->_gridType, Gap::Collision::igCollisionGrid::getClassTypeSafe()) != 0) {
        igSmartPointer<igObject> grid = igMetaObject_CreateInstanceDefaultRef((igMetaObject *)self->_gridType);
        assignObject(self->_grid, grid.get());
    } else {
        (igSmartPointer<Gap::Collision::igCollisionGrid> &)self->_grid = Gap::Collision::igCollisionGrid::_instantiateRef();
    }
    if (self->_sizeX <= 0) self->_sizeX = 1;
    if (self->_sizeY <= 0) self->_sizeY = 1;
    if (self->_sizeZ <= 0) self->_sizeZ = 1;
    ((Gap::Collision::igCollisionGrid *)self->_grid)->setSize(self->_sizeX, self->_sizeY, self->_sizeZ);
    Gap::Collision::igCollisionGrid *grid = (Gap::Collision::igCollisionGrid *)self->_grid;
    Gap::Math::igAABox *gridBound = grid->_bound;
    float *max = &gridBound->_min.vec[0] + 3;
    gridBound->_min.vec[0] = gridBound->_min.vec[1] = gridBound->_min.vec[2] = 3.402823466e+38f;
    max[0] = max[1] = max[2] = -3.402823466e+38f;
    grid->_bound->extendBy(bound);
    ((Gap::Collision::igCollisionGrid *)self->_grid)->createCells();
    igMetaObject *geometryMeta = Gap::Sg::igGeometry::getClassMeta();
    igSmartPointer<Gap::Opt::igIterateGraph> iterator = Gap::Opt::igIterateGraph::_instantiateRefFromPool(((Gap::Core::igObject *)self)->getMemoryPool());
    for (iterator->beginOfType((Gap::Sg::igNode *)*root, geometryMeta); iterator->getCurrent() != 0; iterator->getNextOfType(geometryMeta)) {
        igNode *geometry = (igNode *)iterator->getCurrent();
        if ((geometry->_flags & 0x10) == 0) continue;
        igSmartPointer<igObject> sphere;
        {
            igSmartPointer<Gap::Collision::igBoundingSphereMaker> maker = Gap::Collision::igBoundingSphereMaker::_instantiateRef();
            sphere = maker->createBoundingSphere((Gap::Sg::igNode *)geometry);
        }
        if (sphere.get() != 0) {
            float world[16];
            igIterateGraph_EvaluateModelViewMatrix(world, iterator);
            ((Gap::Math::igSphere *)(sphere.get()))->transform(*(const igMatrix44f *)world);
            igSmartPointer<igCollisionGroup> group = igMetaObject_CreateInstanceDefaultRef((igMetaObject *)self->_staticGroupType);
            const char *name = (const char *)geometry->_name;
            ((Gap::Core::igNamedObject *)(group.get()))->setName(name != 0 ? name : emptyString);
            setBound(group.get(), sphere.get());
            ((Gap::Collision::igCollisionGroup *)(group.get()))->resetPositions();
            ((Gap::Collision::igCollisionGrid *)self->_grid)->insertStaticGroup((Gap::Collision::igCollisionGroup *)group.get());
        }
    }
    if (self->_fileName != 0) igCreateCollisionDatabase_WriteDatabase(self);
    return 1;
}

int Gap__igCreateCollisionDatabase__vfunc_31(void) {
    return 1;
}

int Gap__igCreateCollisionDatabase__vfunc_33(void) {
    return 1;
}
