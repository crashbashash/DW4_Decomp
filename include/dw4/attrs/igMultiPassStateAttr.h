#ifndef DW4_ATTRS_IGMULTIPASSSTATEATTR_H
#define DW4_ATTRS_IGMULTIPASSSTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* In how many passes the next geometry is drawn. 16 bytes. */
class igMultiPassStateAttr : public igVisualAttribute {
public:
    int _numPasses;                                /* +12 */
    IG_OBJECT_DEFINE(igMultiPassStateAttr)
private:
    static igMetaField *k_numPasses;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setNumPasses(int num);
    inline int getNumPasses() const { return _numPasses; }
    virtual void synchronizeDefault(igVisualContext *visualContext);
};
}
}

#endif
