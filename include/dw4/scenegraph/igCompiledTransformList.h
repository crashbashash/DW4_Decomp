#ifndef DW4_SCENEGRAPH_IGCOMPILEDTRANSFORMLIST_H
#define DW4_SCENEGRAPH_IGCOMPILEDTRANSFORMLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igCompiledTransform.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igCompiledTransformList : public Core::igTObjectList<igCompiledTransform> {
public:
    IG_OBJECT_DEFINE(igCompiledTransformList)
};
}
}

#endif
