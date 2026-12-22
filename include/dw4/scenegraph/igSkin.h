#ifndef DW4_SCENEGRAPH_IGSKIN_H
#define DW4_SCENEGRAPH_IGSKIN_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABox.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Sg {
/* The mesh that a skeleton moves. 20 bytes. */
class igSkin : public igNamedObject {
public:
    igSmartPointer<igNode> _skinnedGraph;          /* +12 */
    igSmartPointer<igAABox> _bound;                /* +16 */
    IG_OBJECT_DEFINE(igSkin)
protected:
    static igMetaField *k_skinnedGraph;
public:
    static igMetaField *k_bound;
    inline void setSkinnedGraph(igNode *skinnedGraphParam) { _skinnedGraph = skinnedGraphParam; }
    inline void setBound(igAABox *boundParam) { _bound = boundParam; }
    inline igAABox *getBound() const { return _bound; }
    IG_TRAVERSAL_RETURN traverse(igTraversal *traversal);
    inline igNode *getSkinnedGraph() { return _skinnedGraph; }
};
}
}

#endif
