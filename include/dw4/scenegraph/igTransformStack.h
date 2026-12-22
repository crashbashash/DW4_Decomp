#ifndef DW4_SCENEGRAPH_IGTRANSFORMSTACK_H
#define DW4_SCENEGRAPH_IGTRANSFORMSTACK_H

#include "dw4/datapump/igNonRefCountedObjectStack.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igTransformStack : public igNonRefCountedObjectStack {
public:
    IG_OBJECT_DEFINE(igTransformStack)
};
}
}

#endif
