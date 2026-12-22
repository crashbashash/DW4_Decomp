#ifndef DW4_GAME_BERESETNODE_H
#define DW4_GAME_BERESETNODE_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Draws its children with the camera's rotation and scale, or by the scene's first clock, whatever the nodes above
 * it say. 36 bytes. */
class beResetNode : public igGroup {
public:
    bool _isResetTime;                             /* +32 */
    bool _isResetRotAndScale;                      /* +33 */
    char _pad34[2];
    IG_OBJECT_DEFINE(beResetNode)
    static igMetaField *k_isResetTime;
    static igMetaField *k_isResetRotAndScale;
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
