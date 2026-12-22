#ifndef DW4_SCENEGRAPH_IGATTRSET_H
#define DW4_SCENEGRAPH_IGATTRSET_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Sg {
/* A group whose attributes are in force for everything below it: texture, colour, blending. 40 bytes. */
class igAttrSet : public igGroup {
public:
    igSmartPointer<igAttrList> _attributes;        /* +32 */
    bool _trigger;                                 /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(igAttrSet)
    inline void appendAttr(igAttr *attr) { _attributes->append(attr); }
    inline void removeAttr(igAttr *attr) { _attributes->removeByValue(attr, 0); }
protected:
    static igMetaField *k_attributes;
public:
    static igMetaField *k_trigger;
    inline igAttrList *getAttrs() { return _attributes; }
    inline virtual void setAttrs(igAttrList *attributeList) { _attributes = attributeList; }
    inline bool getTriggerState() const { return _trigger; }
    inline virtual void setTriggerState(bool enable) { _trigger = enable; }
    virtual void reset();
};
}
}

#endif
