#ifndef DW4_ATTRS_IGTEXTUREUNLOADATTR_H
#define DW4_ATTRS_IGTEXTUREUNLOADATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* Takes a texture out of the video memory. 20 bytes. */
class igTextureUnloadAttr : public igVisualAttribute {
public:
    igTextureAttr *_texture;                       /* +12 */
    int _unitID;                                   /* +16 */
    IG_OBJECT_DEFINE(igTextureUnloadAttr)
private:
    static igMetaField *k_texture;
    static igMetaField *k_unitID;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    inline virtual void setTexture(igTextureAttr *tex) { _texture = tex; }
    inline igTextureAttr *getTexture() const { return _texture; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
