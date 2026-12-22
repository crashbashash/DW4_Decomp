#ifndef DW4_ATTRS_IGTEXTUREBINDATTR_H
#define DW4_ATTRS_IGTEXTUREBINDATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* Puts a texture on a texture stage. 20 bytes. */
class igTextureBindAttr : public igVisualAttribute {
public:
    igSmartPointer<igTextureAttr> _texture;        /* +12 */
    int _unitID;                                   /* +16 */
    IG_OBJECT_DEFINE(igTextureBindAttr)
protected:
    static igMetaField *k_texture;
    static igMetaField *k_unitID;
private:
    static void synchronizeCachedUnitID(igObject *obj);
public:
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    virtual void reset();
    virtual void setup(igVisualContext *context);
    virtual void apply(igVisualContext *vc);
    virtual void applyFast(igVisualContext *vc);
    inline virtual void setTexture(igTextureAttr *tex) { _texture = tex; }
    inline igTextureAttr *getTexture() const { return _texture; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
    static void setFastApply(int enable); /* our name */
};
}
}

#endif
