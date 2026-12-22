#ifndef DW4_SCENEGRAPH_IGSG_H
#define DW4_SCENEGRAPH_IGSG_H

#include "dw4/support/gap_classes.h"

namespace Gap {
namespace Attrs {
class igGeometryAttr2;
}
namespace Sg {
class igSimpleShader;

/* What a traversal function returns (alchemy-kit_202309 igSg/igSg.h). */
enum IG_TRAVERSAL_RETURN {
    IG_TRAVERSAL_CONTINUE,
    IG_TRAVERSAL_PRUNE,
    IG_TRAVERSAL_STOP
};

/* What a node select function returns: go into the node, skip it, or go on with its children. */
enum IG_TRAVERSAL_SELECT_NODE_RETURN {
    IG_SELECT_NODE_TRAVERSE,
    IG_SELECT_NODE_IGNORE,
    IG_SELECT_NODE_PASS_THROUGH
};
}
}

/* What a traversal calls for an object of one class: an igTraversalFunctionList holds one per class. */
typedef Gap::Sg::IG_TRAVERSAL_RETURN igTraversalFunction(igTraversal *traversal, igObject *object);
typedef igTraversalFunction *igTraversalFunctionPtr;

/* What a traversal calls to select a node. */
typedef Gap::Sg::IG_TRAVERSAL_SELECT_NODE_RETURN igTravNodeSelectFunction(igTraversal *traversal, igNode *node);

struct igHit;
/* What an intersection traversal calls for each hit; a result other than 0 ends the test. */
typedef Gap::Sg::IG_TRAVERSAL_RETURN igHitFunction(igTraversal *traversal, igNode *node, igHit *hit);

#endif
