#ifndef DW4_SCENEGRAPH_IGTRANSFORMLIST_H
#define DW4_SCENEGRAPH_IGTRANSFORMLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igTransformList : public Core::igTObjectList<igTransform> {
public:
    IG_OBJECT_DEFINE(igTransformList)
};
}
}

#endif
