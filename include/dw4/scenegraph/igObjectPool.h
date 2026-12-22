#ifndef DW4_SCENEGRAPH_IGOBJECTPOOL_H
#define DW4_SCENEGRAPH_IGOBJECTPOOL_H

#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* Objects that are used anew each frame instead of being made and released. 32 bytes. */
class igObjectPool : public igObjectList {
public:
    int _freeIndex;                                /* +20 */
    int _capabilityIncrease;                       /* +24 */
    bool _resetMode;                               /* +28 */
    char _pad29[3];
    IG_OBJECT_DEFINE(igObjectPool)
    static igMetaField *k_freeIndex;
    static igMetaField *k_capabilityIncrease;
    static igMetaField *k_resetMode;
    void grow(igObject *(*create)(igMemoryPool *pool)); /* our name */
    void deallocate(igObject *obj);
    inline void reset() { _freeIndex = 0; }
};
}
}

#endif
