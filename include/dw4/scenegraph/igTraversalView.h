#ifndef DW4_IGTRAVERSALVIEW_H
#define DW4_IGTRAVERSALVIEW_H

#include "dw4/support/reflected.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igCommonTraversalDispatchView.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/attrs/igTimeAttr.h"

/* The scene-graph traversal calls the game's node callbacks make (beCopyModelCtrl2, beCopyTransform,
 * beMeterCtrlNode, beModelCtrlNode2): the attribute-stack helpers, and the pop of the attribute a
 * callback pushed. */

typedef void (*AttrPopProc)(void *attr, int data);

/* Pops the top attribute of the attribute stack at `index`, through the stack's pop procedure. */
static inline void PopAttr(igAttrStackManager *attrs, int index) {
    igAttrStack *top = ((igAttrStack **)((igObjectList *)attrs->_attrStacks)->_data)[index];
    int last = top->_count - 1;
    AttrPopProc pop = (AttrPopProc)top->_popProc;
    void *popped = ((void **)top->_data)[last];
    if (pop != 0) {
        pop(popped, attrs->_popProcData);
    }
    top->_count = top->_count - 1;
    igAttrStackManager_MarkStackChanged(attrs, top, index);
}

#endif
