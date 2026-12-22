#ifndef DW4_GAME_BECOPYMODELCTRL2_H
#define DW4_GAME_BECOPYMODELCTRL2_H

#include "dw4/scenegraph/igTransform.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Draws its children where another model stands, and by that model's clock. 112 bytes. */
class beCopyModelCtrl2 : public igTransform {
public:
    igSmartPointer<beModelCtrlNode2> _srcNode;     /* +108 */
    IG_OBJECT_DEFINE(beCopyModelCtrl2)
    static igMetaField *k_srcNode;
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
