#ifndef DW4_SCENEGRAPH_IGGROUP_H
#define DW4_SCENEGRAPH_IGGROUP_H

#include "dw4/scenegraph/igNode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igNodeList.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A node that holds other nodes. 32 bytes. */
class igGroup : public igNode {
public:
    igSmartPointer<igNodeList> _childList;         /* +28 */
    IG_OBJECT_DEFINE(igGroup)
protected:
    static igMetaField *k_childList;
public:
    virtual void userRelease();
    virtual void postFileRead();
    inline int getChildCount() const { if (_childList != 0) { return _childList->getCount(); } return 0; }
    inline igNode *getChild(int i) const { return _childList->get(i); }
    inline int getChild(const igNode *child) const { return _childList->find(child, 0); }
    inline igNodeList *getChildList() { return _childList; }
    int appendChild(igNode *child);
    virtual bool insertChild(int i, igNode *child);
    igSmartPointer<igNode> removeChild(int i);
    int removeChild(igNode *child);
    void removeFlagsUp(unsigned int flags);
    inline virtual bool hasChildren() { return getChildCount() > 0; }
    inline virtual bool isChildrenOrdered() const { return false; }
    virtual bool isTransformable() const;
    virtual void transform(const igMatrix44f &matrix);
};
}
}

#endif
