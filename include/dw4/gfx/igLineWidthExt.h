#ifndef DW4_GFX_IGLINEWIDTHEXT_H
#define DW4_GFX_IGLINEWIDTHEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 24 bytes */
class igLineWidthExt : public igContextExt {
public:
    float _fWidth;                                 /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(igLineWidthExt)
protected:
    static igMetaField *k_fWidth;
public:
    virtual void setContext(igContext *context) = 0;
    virtual void setLineWidth(float fWidth) = 0;
    virtual float getLineWidth() = 0;
};
}
}

#endif
