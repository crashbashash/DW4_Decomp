#ifndef DW4_IGSG_H
#define DW4_IGSG_H

#ifdef __cplusplus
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
#endif

#endif
