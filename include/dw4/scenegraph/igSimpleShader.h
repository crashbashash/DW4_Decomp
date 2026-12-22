#ifndef DW4_IGSIMPLESHADER_H
#define DW4_IGSIMPLESHADER_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igShader.h"

namespace Gap {
namespace Sg {

/* A shader that a processor configures and draws from the shader data (alchemy-kit_202309 igSg/igSimpleShader.h). DW4
 * does not register the class, yet its shader factories and processors work on one. */
class igSimpleShader : public igShader2 {
public:
    igSmartPointer<igShaderData> _shaderData;               /* +36 */
    igSmartPointer<igShaderProcessor> _processor;
    igSmartPointer<Gap::Core::igBitMask> _passMask;         /* the passes that are drawn */
    igSmartPointer<Gap::Utils::igDataPumpManager> _dataPumpManager;

    virtual bool configureRequired() { return igShader2::configureRequired() || _processor->configureRequired(this); }
    virtual bool configure(igCapabilityManager *capabilityManager);
    virtual void update(igCommonTraversal *ct);
    virtual IG_TRAVERSAL_RETURN shade(igCommonTraversal *ct);
    void setPassState(int pass, bool enable);
    virtual void setShaderData(igShaderData *data);
    virtual void setShaderProcessor(igShaderProcessor *processor);
    virtual void setTransparentState(bool enabled) { _isTransparent = enabled; }
};
}
}

#endif
