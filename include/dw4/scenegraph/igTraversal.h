#ifndef DW4_IGTRAVERSAL_H
#define DW4_IGTRAVERSAL_H

#include "dw4/scenegraph/igSg.h"

#ifdef __cplusplus
namespace Gap {
namespace Core {
class igObject;
}
namespace Sg {
using Gap::Core::igObject;
class igTraversal;
class igNode;

/* The functions of a plain traversal for a node and for a group (alchemy-kit_202309 igSg/igTraversal.h). */
IG_TRAVERSAL_RETURN igTraverseNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igTraverseGroup(igTraversal *traversal, igObject *object);
}
}
/* What a traversal calls for an object of one class: an igTraversalFunctionList holds one per class. */
typedef Gap::Sg::IG_TRAVERSAL_RETURN igTraversalFunction(Gap::Sg::igTraversal *traversal, Gap::Core::igObject *object);
typedef igTraversalFunction *igTraversalFunctionPtr;

/* What a traversal calls to select a node. */
typedef Gap::Sg::IG_TRAVERSAL_SELECT_NODE_RETURN igTravNodeSelectFunction(Gap::Sg::igTraversal *traversal, Gap::Sg::igNode *node);

struct igHit;
/* What an intersection traversal calls for each hit; a result other than 0 ends the test. */
typedef Gap::Sg::IG_TRAVERSAL_RETURN igHitFunction(Gap::Sg::igTraversal *traversal, Gap::Sg::igNode *node, igHit *hit);

#endif

#endif
