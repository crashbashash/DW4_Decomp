#ifndef DW4_SCENEGRAPH_IGTRANSIENTSHADERDATA_H
#define DW4_SCENEGRAPH_IGTRANSIENTSHADERDATA_H

#include "dw4/scenegraph/igShaderData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* 24 bytes */
class igTransientShaderData : public igShaderData {
public:
    IG_OBJECT_DEFINE(igTransientShaderData)
protected:
    static igMetaField *k_attrPushLists;
    static igMetaField *k_attrPopLists;
    static igMetaField *k_dataPumps;
    static igMetaField *k_childLists;
};
}
}

#endif
