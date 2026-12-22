#ifndef DW4_SCENEGRAPH_IGINTERSECTTRAVERSAL_H
#define DW4_SCENEGRAPH_IGINTERSECTTRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igMatrixStack.h"
#include "dw4/maths/igRay.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVolumeList.h"
#include "dw4/scenegraph/igNodeList.h"
#include "dw4/scenegraph/igProbe.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/maths/igMatrix44f.h"

class igVec3f;
struct igMatrix44f;
namespace Gap {
namespace Sg {
/* Tests rays and shapes against everything below a node and calls a function for each hit. 64 bytes. */
class igIntersectTraversal : public igTraversal {
public:
    enum ISECT_TRAVERSAL_MODE { START_BIT = 0, VOLUME_VOLUME = 1, RAYS_VOLUME = 2, RAYS_POLYGON = 4, HIT_NORMAL = 16, END_BIT = 16 };
    igSmartPointer<igMatrixStack> _matStack;       /* +32 */
    igSmartPointer<igNodeList> _nodeStack;         /* +36 */
    igSmartPointer<igProbe> _probe;                /* +40 */
    int _mode;                                     /* +44 */
    igHitFunction *_hitProc;                       /* +48 */
    igSmartPointer<igVolumeList> _volumes;         /* +52 */
    igSmartPointer<igRay> _ray;                    /* +56 */
    char _pad60[4];
    IG_OBJECT_DEFINE(igIntersectTraversal)
private:
    static igMetaField *k_matStack;
public:
    static igMetaField *k_nodeStack;
    static igMetaField *k_probe;
    static igMetaField *k_mode;
    static igMetaField *k_hitProc;
    static igMetaField *k_volumes;
    static igMetaField *k_ray;
    static igTraversalFunctionList *travProcs;
    static void registerClass(igMetaObject *meta);
protected:
    void cacheTravProcs() { _travProcs = travProcs; }
public:
    static void _registerClass(igTraversalFunctionList *tpl, igMetaObject *meta);
    inline static igTraversalFunctionList *_getTraversalFunctions() { return travProcs; }
    inline static void _setTraversalFunctions(igTraversalFunctionList *list) { travProcs = list; }
    static void userRegister();
    static void userUnregister();
    virtual void userInstantiate(bool fromPersistentObject);
protected:
    virtual void userRelease();
public:
    virtual void userResetFields(bool resetPersistent);
private:
    static void arkRegisterUser();
public:
    inline void setProbe(igProbe *probeParam) { _probe = probeParam; }
    inline void setMode(int mask) { _mode |= mask; }
    void reset();
    IG_TRAVERSAL_RETURN intersect(igNode *node);
    inline const igMatrix44f &getTopMatrix() const { return _matStack->getTop(); }
    inline void setHitFunction(igHitFunction *hp) { _hitProc = hp; }
protected:
    bool intersectRay(igAttr *geoAttr, const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, igRay::ISET_SIDES whichFaces, bool findNextIntersection);
    virtual void begin(igNode *root);
public:
    virtual void end(igNode *root);
private:
    static void _classDestructor();
};
}
}

namespace Gap {
namespace Sg {

/* The functions of an intersection traversal (alchemy-kit_202309 igSg/igIntersectTraversal.h). */
IG_TRAVERSAL_RETURN igIntersectNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectGroup(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igIntersectGeometry(igTraversal *traversal, igObject *object);
}
}

#endif
