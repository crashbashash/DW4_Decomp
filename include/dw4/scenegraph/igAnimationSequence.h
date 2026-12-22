#ifndef DW4_SCENEGRAPH_IGANIMATIONSEQUENCE_H
#define DW4_SCENEGRAPH_IGANIMATIONSEQUENCE_H

#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 8 bytes */
class igAnimationSequence : public igTransformSource {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igAnimationSequence)
};
}
}

#endif
