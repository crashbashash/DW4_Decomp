#ifndef DW4_ATTRS_IGSTENCILFUNCTIONATTR_H
#define DW4_ATTRS_IGSTENCILFUNCTIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* The stencil test, and what it writes. 40 bytes. */
class igStencilFunctionAttr : public igVisualAttribute {
public:
    unsigned int _refVal;                          /* +12 */
    IG_GFX_STENCIL_FUNCTION _func;                 /* +16 */
    unsigned int _writeMask;                       /* +20 */
    unsigned int _readMask;                        /* +24 */
    IG_GFX_STENCIL_OPERATION _stenFailOp;          /* +28 */
    IG_GFX_STENCIL_OPERATION _stenPassZPassOp;     /* +32 */
    IG_GFX_STENCIL_OPERATION _stenPassZFailOp;     /* +36 */
    IG_OBJECT_DEFINE(igStencilFunctionAttr)
private:
    static igMetaField *k_refVal;
    static igMetaField *k_func;
    static igMetaField *k_writeMask;
    static igMetaField *k_readMask;
    static igMetaField *k_stenFailOp;
    static igMetaField *k_stenPassZPassOp;
    static igMetaField *k_stenPassZFailOp;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setRefVal(unsigned int refVal);
    inline virtual unsigned int getRefVal() const { return _refVal; }
    virtual void setFunction(IG_GFX_STENCIL_FUNCTION func);
    inline IG_GFX_STENCIL_FUNCTION getFunction() const { return (IG_GFX_STENCIL_FUNCTION)(igEnum)_func; }
    inline virtual void setOps(IG_GFX_STENCIL_OPERATION failOp, IG_GFX_STENCIL_OPERATION passZPassOp, IG_GFX_STENCIL_OPERATION passZFailOp) {
        _stenFailOp = failOp;
        _stenPassZPassOp = passZPassOp;
        _stenPassZFailOp = passZFailOp;
    }
    inline virtual void getOps(IG_GFX_STENCIL_OPERATION &failOp, IG_GFX_STENCIL_OPERATION &passZPassOp, IG_GFX_STENCIL_OPERATION &passZFailOp) const {
        failOp = _stenFailOp;
        passZPassOp = _stenPassZPassOp;
        passZFailOp = _stenPassZFailOp;
    }
    inline virtual void setReadMask(unsigned int readMask) { _readMask = readMask; }
    inline unsigned int getReadMask() const { return _readMask; }
    inline virtual void setWriteMask(unsigned int writeMask) { _writeMask = writeMask; }
    inline unsigned int getWriteMask() const { return _writeMask; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
