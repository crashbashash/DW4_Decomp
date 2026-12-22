#ifndef DW4_MATHS_IGVECTORMORPHING_H
#define DW4_MATHS_IGVECTORMORPHING_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* Holds the function that morphs vertices: each moved towards several targets, by weight. 8 bytes. */
class igVectorMorphing : public igObject {
public:
    IG_OBJECT_DEFINE(igVectorMorphing)
protected:
    static igVectorMorphingFunctionPtr _vectorMorphingFunction;
    static igVectorMorphingFunctionPtr _vectorMorphingAlignedFunction;
    static void userRegister();
private:
    static void arkRegisterUser();
};
}
}

#endif
