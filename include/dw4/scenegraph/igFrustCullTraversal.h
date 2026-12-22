#ifndef DW4_IGFRUSTCULLTRAVERSAL_H
#define DW4_IGFRUSTCULLTRAVERSAL_H

#include "dw4/core/igMemoryPoolType.h"

struct igFrustCullTraversal;
struct igMetaObject;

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

int igFrustCullTraversal_ClassifyBox(const float *boxMin, const float *boxMax, const float *matrix);

#ifdef __cplusplus
}
#endif

#endif
