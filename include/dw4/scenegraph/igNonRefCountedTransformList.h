#ifndef DW4_SCENEGRAPH_IGNONREFCOUNTEDTRANSFORMLIST_H
#define DW4_SCENEGRAPH_IGNONREFCOUNTEDTRANSFORMLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igNonRefCountedTransformList : public Core::igTNonRefCountedObjectList<igTransform> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedTransformList)
};
}
}

#endif
