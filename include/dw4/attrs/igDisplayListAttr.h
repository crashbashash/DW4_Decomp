#ifndef DW4_ATTRS_IGDISPLAYLISTATTR_H
#define DW4_ATTRS_IGDISPLAYLISTATTR_H

#include "dw4/attrs/igAttr.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* Attributes applied one after the other, geometry among them: what a sorted scene ends up as. 16 bytes. */
class igDisplayListAttr : public igAttr {
public:
    igSmartPointer<igNonRefCountedAttrList> _contents; /* +12 */
    IG_OBJECT_DEFINE(igDisplayListAttr)
protected:
    static igMetaField *k_contents;
public:
    inline igNonRefCountedAttrList *getAttrs() { return _contents; }
    inline int append(igAttr *attr) { const int ret = _contents->getCount(); _contents->append(attr); return ret; }
    inline void append(igAttr *const *al, int nA) { _contents->append(nA, al); }
    inline void set(int idx, igAttr *attr) { _contents->set(idx, attr); }
    inline igAttr *get(int idx) { return _contents->get(idx); }
    inline int getCount() const { return _contents->getCount(); }
    inline void setCount(int n) { _contents->setCount(n); }
    virtual void apply(igVisualContext *rc);
    virtual void synchronizeDefault(igVisualContext *vc);
    inline virtual void reset() { _contents->_count = 0; }
    virtual void setup(igVisualContext *vc);
};
}
}

#endif
