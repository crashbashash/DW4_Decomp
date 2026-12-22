#ifndef DW4_ATTRS_IGTEXTURECOORDSOURCEATTR_H
#define DW4_ATTRS_IGTEXTURECOORDSOURCEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* Where a texture stage takes its coordinates from: a set in the vertices, or computed. 24 bytes. */
class igTextureCoordSourceAttr : public igVisualAttribute {
public:
    IG_GFX_TEXTURE_COORD_SOURCE _mode;             /* +12 */
    int _texCoordIndex;                            /* +16 */
    int _unitID;                                   /* +20 */
    IG_OBJECT_DEFINE(igTextureCoordSourceAttr)
private:
    static igMetaField *k_mode;
    static igMetaField *k_texCoordIndex;
    static igMetaField *k_unitID;
    static void synchronizeCachedUnitID(igObject *obj);
public:
    virtual void apply(igVisualContext *vc);
    inline virtual void setMode(IG_GFX_TEXTURE_COORD_SOURCE mode) { _mode = mode; }
    inline IG_GFX_TEXTURE_COORD_SOURCE getMode() const { return (IG_GFX_TEXTURE_COORD_SOURCE)(igEnum)_mode; }
    inline virtual void setCoordIndex(int index) { _texCoordIndex = index; }
    inline int getCoordIndex() const { return _texCoordIndex; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
