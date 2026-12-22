#ifndef DW4_SCENEGRAPH_IGRENDERPACKAGEPOOL_H
#define DW4_SCENEGRAPH_IGRENDERPACKAGEPOOL_H

#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igRenderPackage.h"

namespace Gap {
namespace Sg {
/* 32 bytes */
class igRenderPackagePool : public Sg::igTObjectPool<igRenderPackage> {
public:
    IG_OBJECT_DEFINE(igRenderPackagePool)
};
}
}

#endif
