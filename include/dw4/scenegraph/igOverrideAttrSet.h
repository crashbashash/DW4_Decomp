#ifndef DW4_SCENEGRAPH_IGOVERRIDEATTRSET_H
#define DW4_SCENEGRAPH_IGOVERRIDEATTRSET_H

#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* A group whose attributes win over the ones that nodes below it set. 40 bytes. */
class igOverrideAttrSet : public igAttrSet {
public:
    IG_OBJECT_DEFINE(igOverrideAttrSet)
};
}
}

#endif
