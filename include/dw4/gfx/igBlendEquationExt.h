#ifndef DW4_GFX_IGBLENDEQUATIONEXT_H
#define DW4_GFX_IGBLENDEQUATIONEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* How the two colours of a blend are joined: added, or one subtracted from the other. 24 bytes. */
class igBlendEquationExt : public igContextExt {
public:
    enum BLEND_EQUATION { ADD = 0, SUBTRACT = 1, REVERSE_SUBTRACT = 2, BLEND_EQUATION_COUNT = 3, BLEND_CUSTOM_PSX2 = 4 };
    int _equation;                                 /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(igBlendEquationExt)
private:
    static igMetaField *k_equation;
public:
    inline void setEquation(int equationParam) { _equation = equationParam; }
    inline int getEquation() const { return _equation; }
    virtual void applyEquation() = 0;
};
}
}

#endif
