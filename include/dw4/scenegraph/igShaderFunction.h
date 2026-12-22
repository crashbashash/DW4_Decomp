#ifndef DW4_SCENEGRAPH_IGSHADERFUNCTION_H
#define DW4_SCENEGRAPH_IGSHADERFUNCTION_H

#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* igShaderFunction, an object that computes another object for a shader: the `.function` value of an ini shader's
 * field names one. Abstract, and DW4's image registers neither it nor a subclass, so its handle stays null and
 * reflection has no record of it. */
class igShaderFunction : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igShaderFunction)
    virtual igSmartPointer<igObject> apply() = 0;
};
}
}

#endif
