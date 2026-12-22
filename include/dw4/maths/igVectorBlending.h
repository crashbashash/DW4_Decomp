#ifndef DW4_MATHS_IGVECTORBLENDING_H
#define DW4_MATHS_IGVECTORBLENDING_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* Holds the functions that skin vertices: each moved by several bone matrices, by weight. 8 bytes. */
class igVectorBlending : public igObject {
public:
    IG_OBJECT_DEFINE(igVectorBlending)
protected:
    static igVectorBlendingFunctionPtr _vectorBlendingFunction;
    static igVectorBlendingFunctionPtr _vectorBlendingOneWeightFunction;
    static void userRegister();
private:
    static void arkRegisterUser();
};
}
}

#endif
