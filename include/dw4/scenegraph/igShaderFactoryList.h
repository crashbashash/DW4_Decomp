#ifndef DW4_SCENEGRAPH_IGSHADERFACTORYLIST_H
#define DW4_SCENEGRAPH_IGSHADERFACTORYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igShaderFactory.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igShaderFactoryList : public Core::igTObjectList<igShaderFactory> {
public:
    IG_OBJECT_DEFINE(igShaderFactoryList)
};
}
}

#endif
