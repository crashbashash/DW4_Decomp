#ifndef DW4_SCENEGRAPH_IGENVIRONMENTMAPSHADER2LIST_H
#define DW4_SCENEGRAPH_IGENVIRONMENTMAPSHADER2LIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igEnvironmentMapShader2.h"

namespace Gap {
namespace Sg {
/* 20 bytes */
class igEnvironmentMapShader2List : public Core::igTObjectList<igEnvironmentMapShader2> {
public:
    IG_OBJECT_DEFINE(igEnvironmentMapShader2List)
};
}
}

#endif
