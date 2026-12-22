#ifndef DW4_SCENEGRAPH_IGSEGMENT_H
#define DW4_SCENEGRAPH_IGSEGMENT_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* A named part of a figure, which an appearance can replace. 32 bytes. */
class igSegment : public igGroup {
public:
    IG_OBJECT_DEFINE(igSegment)
    inline virtual bool isTransformable() const { return false; }
};
}
}

#endif
