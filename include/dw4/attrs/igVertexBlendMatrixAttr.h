#ifndef DW4_ATTRS_IGVERTEXBLENDMATRIXATTR_H
#define DW4_ATTRS_IGVERTEXBLENDMATRIXATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* One of the matrices for vertex blending, by its number. 80 bytes. */
class igVertexBlendMatrixAttr : public igVisualAttribute {
public:
    igMatrix44f _m;                                /* +12 */
    unsigned short _blendMatID;                    /* +76 */
    char _pad78[2];
    IG_OBJECT_DEFINE(igVertexBlendMatrixAttr)
private:
    static igMetaField *k_m;
    static igMetaField *k_blendMatID;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMatrix(const igMatrix44f &matrix);
    inline igMatrix44f *getMatrix() { return (igMatrix44f *)((char *)this + k_m->_offset); }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_blendMatID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
