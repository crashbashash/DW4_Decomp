#ifndef DW4_IGFRUSTCULLTRAVERSAL_H
#define DW4_IGFRUSTCULLTRAVERSAL_H

#include "dw4/core/igMemoryPoolType.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Where a box lies: inside the frustum, outside, across an edge the hardware has to clip at, or across one but inside
 * the window the hardware's scissoring covers, or the smaller one of the outer cull scale. */
enum igFrustCullResult {
    FRUST_CULL_INSIDE = 1,
    FRUST_CULL_OUTSIDE = 2,
    FRUST_CULL_CLIPPED = 3,
    FRUST_CULL_INSIDE_SCISSOR_WINDOW = 4,
    FRUST_CULL_INSIDE_WINDOW = 5
};

#ifdef __cplusplus
}
#endif

#include "dw4/scenegraph/igTraversal.h"

namespace Gap {
namespace Sg {

/* The functions of a culling traversal (alchemy-kit_202309 igSg/igFrustCullTraversal.h). */
IG_TRAVERSAL_RETURN igFrustCullNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igFrustCullPlanarShadowShader(igTraversal *traversal, igObject *object);
}
}

#endif
