#ifndef DW4_SCENEGRAPH_IGRENDERPACKAGE_H
#define DW4_SCENEGRAPH_IGRENDERPACKAGE_H

#include "dw4/core/igObject.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igRenderPackageList.h"

namespace Gap {
namespace Sg {
/* One thing to draw while the scene is sorted: its geometry, the state it needs, and what it is sorted by. 32 bytes. */
class igRenderPackage : public igObject {
public:
    igSmartPointer<igNonRefCountedAttrList> _stateAttrs; /* +8 */
    igNonRefCountedAttrList *_cachedStateAttrs;    /* +12 */
    igSmartPointer<igNonRefCountedAttrList> _geomAttrs; /* +16 */
    void *_sortingCache;                           /* +20 */
    float _distance;                               /* +24 */
    igSmartPointer<igRenderPackageList> _theMass;  /* +28 */
    IG_OBJECT_DEFINE(igRenderPackage)
    static igMetaField *k_stateAttrs;
    static igMetaField *k_cachedStateAttrs;
    static igMetaField *k_geomAttrs;
    static igMetaField *k_sortingCache;
    static igMetaField *k_distance;
    static igMetaField *k_theMass;
    void build(igGeometry *geom, igAttrStackManager *amgr);
};
}
}

#endif
