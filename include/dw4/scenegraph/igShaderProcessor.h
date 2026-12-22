#ifndef DW4_SCENEGRAPH_IGSHADERPROCESSOR_H
#define DW4_SCENEGRAPH_IGSHADERPROCESSOR_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap { namespace Sg { class igSimpleShader; } }

namespace Gap {
namespace Sg {
/* What a shader does: configured once for the hardware, updated and drawn each frame. 8 bytes. */
class igShaderProcessor : public igObject {
public:
    IG_OBJECT_DEFINE(igShaderProcessor)
    inline virtual bool configureRequired(igSimpleShader *shader) { return false; }
    virtual bool configure(igSimpleShader *shader, igCapabilityManager *capabilityManager);
    virtual void update(igSimpleShader *shader, igCommonTraversal *ct);
    virtual IG_TRAVERSAL_RETURN shade(igSimpleShader *shader, igCommonTraversal *ct);
};
}
}

#endif
