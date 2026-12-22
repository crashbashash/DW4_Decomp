#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINERLIST_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igAnimationCombiner.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igAnimationCombinerList : public Core::igTObjectList<igAnimationCombiner> {
public:
    IG_OBJECT_DEFINE(igAnimationCombinerList)
};
}
}

#endif
