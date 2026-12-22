#ifndef DW4_SCENEGRAPH_IGSWITCH_H
#define DW4_SCENEGRAPH_IGSWITCH_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igBitMask.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* A group that shows some of its children. 36 bytes. */
class igSwitch : public igGroup {
public:
    igSmartPointer<igBitMask> _childMask;          /* +32 */
    IG_OBJECT_DEFINE(igSwitch)
private:
    static igMetaField *k_childMask;
public:
    void activateChild(unsigned int index);
    void activateAllChildren();
    void deactivateChild(unsigned int index);
    void deactivateAllChildren();
    int appendChild(igNode *child);
    virtual bool insertChild(int index, igNode *child);
    igNode *removeChild(int index);
    inline igBitMask *getChildMask() const { return _childMask; }
    inline virtual bool isChildrenOrdered() const { return true; }
};
}
}

#endif
