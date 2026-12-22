#ifndef DW4_BASE_IGITERATEGRAPH_H
#define DW4_BASE_IGITERATEGRAPH_H

#include "dw4/base/igIterator.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/scenegraph/igNonRefCountedNodeList.h"

namespace Gap {
namespace Opt {
/* Goes through the nodes of a scene graph and knows the path to the current one. 20 bytes. */
class igIterateGraph : public igIterator {
public:
    bool _actorSkinIterationState;                 /* +8 */
    char _pad9[3];
    igSmartPointer<igNonRefCountedNodeList> _currentPath; /* +12 */
    igSmartPointer<igIntList> _currentIndices;     /* +16 */
    IG_OBJECT_DEFINE(igIterateGraph)
private:
    static igMetaField *k_currentPath;
public:
    static igMetaField *k_currentIndices;
    static igMetaField *k_actorSkinIterationState;
    igNode *begin(igNode *node);
    igNode *beginOfType(igNode *node, igMetaObject *meta);
    igNode *getCurrent();
    igMatrix44f evaluateModelViewMatrix();
    bool next();
    bool isNotLast();
    igNode *getNextOfType(igMetaObject *meta);
    igNode *getNext();
};
}
}

#endif
