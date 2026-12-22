#ifndef DW4_ATTRS_IGTEXGENMATRIXATTR_H
#define DW4_ATTRS_IGTEXGENMATRIXATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* The matrix by which a texture stage makes its coordinates. 80 bytes. */
class igTexGenMatrixAttr : public igVisualAttribute {
public:
    igMatrix44f m;                                 /* +12 */
    int _unitID;                                   /* +76 */
    IG_OBJECT_DEFINE(igTexGenMatrixAttr)
private:
    static igMetaField *kM;
    static igMetaField *k_unitID;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    inline virtual void setMatrix(const igMatrix44f &matrix) { m = matrix; }
    inline igMatrix44f *getMatrix() { return (igMatrix44f *)((char *)this + kM->_offset); }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
