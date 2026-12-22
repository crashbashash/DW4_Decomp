#ifndef DW4_GFX_IGDECALEXT_H
#define DW4_GFX_IGDECALEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* Moves the depth of surfaces that lie on others, so that they do not flicker. 24 bytes. */
class igDecalExt : public igContextExt {
public:
    unsigned int _decalOffset;                     /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(igDecalExt)
protected:
    static igMetaField *k_decalOffset;
public:
    virtual void setDecalOffset(unsigned int offset) = 0;
    inline unsigned int getDecalOffset() { return _decalOffset; }
};
}
}

#endif
