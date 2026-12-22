#ifndef DW4_SCENEGRAPH_IGSKELETONBONEINFO_H
#define DW4_SCENEGRAPH_IGSKELETONBONEINFO_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* One bone: its parent and the number of its matrix. 24 bytes. */
class igSkeletonBoneInfo : public igNamedObject {
public:
    int _parentIdx;                                /* +12 */
    int _bmIdx;                                    /* +16 */
    int _flags;                                    /* +20 */
    IG_OBJECT_DEFINE(igSkeletonBoneInfo)
    static igMetaField *k_parentIdx;
    static igMetaField *k_bmIdx;
    static igMetaField *k_flags;
    inline int getBmIdx() const { return _bmIdx; }
    inline int getFlags() const { return _flags; }
};
}
}

#endif
