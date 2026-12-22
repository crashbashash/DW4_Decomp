#ifndef DW4_GAME_BECOPYTRANSFORM_H
#define DW4_GAME_BECOPYTRANSFORM_H

#include "dw4/scenegraph/igTransform.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* A node that stands where another one stands. 112 bytes. */
class beCopyTransform : public igTransform {
public:
    igSmartPointer<igTransform> _srcTransform;     /* +108 */
    IG_OBJECT_DEFINE(beCopyTransform)
    static igMetaField *k_srcTransform;
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal);
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
    static void userRegister();
};
}
}

#endif
