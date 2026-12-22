#ifndef DW4_GFX_IGPSX2DISABLEEXT_H
#define DW4_GFX_IGPSX2DISABLEEXT_H

#include "dw4/gfx/igDisableExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 24 bytes */
class igPsx2DisableExt : public igDisableExt {
public:
    igPsx2VisualContext *_context;                 /* +20 */
    IG_OBJECT_DEFINE(igPsx2DisableExt)
protected:
    static igMetaField *k_context;
public:
    virtual void setContext(igContext *context);
    virtual int getDisableCapability(IG_GFX_DISABLE_STATE state);
    virtual void setDisableCapability(IG_GFX_DISABLE_STATE state, bool force);
};
}
}

#endif
