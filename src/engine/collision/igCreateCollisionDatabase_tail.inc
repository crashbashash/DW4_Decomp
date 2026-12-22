#include "dw4/maths/igAABox.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/maths/igVolume.h"
#include "dw4/support/emptyString.h"
#include "dw4/base/igIterateGraph.h"
static inline igAABox *asAABox(igObject *o) {
    if (o != 0 && ((Gap::Core::igObject *)o)->isOfType(g_igAABox_metaObject) != 0) return (igAABox *)o;
    return 0;
}

static inline void assignObject(int &slot, igObject *object) {
    if (object != 0) object->_refCount = object->_refCount + 1;
    igObject::release((igObject *)slot);
    slot = (int)object;
}

static inline void createGrid(int &slot) {
    /* matching construct: a tag made inside the inline takes the frame slot below the caller's temporaries */
    AdoptReference tag = AdoptReference();
    igObject::release((igObject *)slot);
    slot = (int)igCollisionGrid_Create(0);
}
static inline igObject *newSphereMaker() {
    /* matching construct: as in createGrid */
    AdoptReference tag = AdoptReference();
    return igBoundingSphereMaker_Create(0);
}

static inline void setBound(igCollisionGroup *group, igObject *bound) {
    if (bound != 0) bound->_refCount = bound->_refCount + 1;
    igObject::release((igObject *)group->_bound);
    group->_bound = (int)bound;
}

/* Builds the collision grid over `root`: sized to the scene's bound, with one static collision group
 * per collidable geometry, each bounded by its sphere in world space; writes the database when named. */
extern "C" int Gap__igCreateCollisionDatabase__vfunc_28(igCreateCollisionDatabase *self, igNode **root);
int Gap__igCreateCollisionDatabase__vfunc_28(igCreateCollisionDatabase *self, igNode **root) {
    if (*root == 0) return 0;
    igAABox *bound = asAABox((igObject *)(*root)->_bound);
    if (bound == 0) return 0;
    if (self->_staticGroupType == 0 || igMetaObject_IsOfType((igMetaObject *)self->_staticGroupType, igCollisionGroup_GetMetaObject()) == 0) {
        assignObject(self->_staticGroupType, (igObject *)igCollisionGroup_GetMetaObject());
    }
    if (self->_gridType != 0 && igMetaObject_IsOfType((igMetaObject *)self->_gridType, igCollisionGrid_GetMetaObject()) != 0) {
        igSmartPointer<igObject> grid = igMetaObject_CreateInstanceDefaultRef((igMetaObject *)self->_gridType);
        assignObject(self->_grid, grid.get());
    } else {
        createGrid(self->_grid);
    }
    if (self->_sizeX <= 0) self->_sizeX = 1;
    if (self->_sizeY <= 0) self->_sizeY = 1;
    if (self->_sizeZ <= 0) self->_sizeZ = 1;
    FUN_0023b410((int *)self->_grid, self->_sizeX, self->_sizeY, self->_sizeZ);
    G *grid = (G *)self->_grid;
    B *box = grid->box;
    float *max = &box->v[0] + 3;
    box->v[0] = box->v[1] = box->v[2] = 3.402823466e+38f;
    max[0] = max[1] = max[2] = -3.402823466e+38f;
    igVolume_ExtendBy((void **)grid->box, (void **)bound);
    FUN_0023b430((igCollisionGrid *)self->_grid);
    igMetaObject *geometryMeta = Gap::Sg::igGeometry::getClassMeta();
    igSmartPointer<igObject> iterator((igObject *)Gap::Opt::igIterateGraph::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
    for (((Gap::Opt::igIterateGraph *)iterator.get())->beginOfType((Gap::Sg::igNode *)*root, geometryMeta); ((Gap::Opt::igIterateGraph *)iterator.get())->getCurrent() != 0; ((Gap::Opt::igIterateGraph *)iterator.get())->getNextOfType(geometryMeta)) {
        igNode *geometry = (igNode *)((Gap::Opt::igIterateGraph *)iterator.get())->getCurrent();
        if ((geometry->_flags & 0x10) == 0) continue;
        igSmartPointer<igObject> sphere;
        {
            igSmartPointer<igObject> maker(newSphereMaker());
            sphere = FUN_0023b270((ObjectSlotOwner *)maker.get(), (int)geometry);
        }
        if (sphere.get() != 0) {
            float world[16];
            igIterateGraph_EvaluateModelViewMatrix(world, (Gap::Opt::igIterateGraph *)iterator.get());
            FUN_0018d630((igSphere *)(sphere.get()), (const float *)world);
            igSmartPointer<igCollisionGroup> group = igMetaObject_CreateInstanceDefaultRef((igMetaObject *)self->_staticGroupType);
            const char *name = (const char *)geometry->_name;
            ((Gap::Core::igNamedObject *)(group.get()))->setName(name != 0 ? name : emptyString);
            setBound(group.get(), sphere.get());
            FUN_0023bc30(group.get());
            FUN_0023b820((Grid *)self->_grid, (Arg1 *)group.get());
        }
    }
    if (self->_fileName != 0) FUN_0023c250((int *)self);
    return 1;
}

int Gap__igCreateCollisionDatabase__vfunc_31(void) {
    return 1;
}

int Gap__igCreateCollisionDatabase__vfunc_33(void) {
    return 1;
}

/* Selects the constructor that takes over the factory's reference. */

void FUN_0023c250(int *arg0) {    igSmartPointer<Rc> a((Rc *)Gap::Core::igIGBFile::_instantiateFromPool(0), AdoptReference());
    ((Gap::Core::igDirectory *)(a.get()))->setDirectoryName((const char *)arg0[13]);
    igSmartPointer<Rc> b(igCollisionInfo_Create(0), AdoptReference());
    {
    Rc *s1 = (Rc *)arg0[14];
    Inst *s0 = (Inst *)b.get();
    if (s1) s1->_refCount = s1->_refCount + 1;
    Rc *t = s0->f20;
    igObject::release(t);
    s0->f20 = s1;
    }
    ((Gap::Core::igDirectory *)(a.get()))->appendInfo((Gap::Core::igInfo *)b.get());
    ((Obj_23c250 *)a.get())->vX(arg0[13]);
}

