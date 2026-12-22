#ifndef DW4_ATTRS_IGTEXTUREFUNCTIONATTR_H
#define DW4_ATTRS_IGTEXTUREFUNCTIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igMultiTextureExt.h"

namespace Gap {
namespace Attrs {
/* How a texture stage joins its texture with the colour before it. 40 bytes. */
class igTextureFunctionAttr : public igVisualAttribute {
public:
    enum IG_TEXTURE_FUNCTION_ATTR_TYPE { IG_TEXTURE_FUNCTION_ATTR_TYPE_ALL, IG_TEXTURE_FUNCTION_ATTR_TYPE_ARGS, IG_TEXTURE_FUNCTION_ATTR_TYPE_FUNC };
    int _mode;                                     /* +12 */
    int _unitID;                                   /* +16 */
    igMultiTextureExt::TEXTURE_ARGUMENT _arg0;     /* +20 */
    igMultiTextureExt::TEXTURE_ARGUMENT _arg1;     /* +24 */
    igMultiTextureExt::TEXTURE_STAGE_TYPE _type;   /* +28 */
    unsigned char _call_state;                     /* +32 */
    char _pad33[3];
    igMultiTextureExt::TEXTURE_FUNCTION_TYPE _functionType; /* +36 */
    IG_OBJECT_DEFINE(igTextureFunctionAttr)
private:
    static igMetaField *k_mode;
    static igMetaField *k_unitID;
    static igMetaField *k_arg0;
    static igMetaField *k_arg1;
    static igMetaField *k_type;
    static igMetaField *k_call_state;
    static igMetaField *k_functionType;
    static void synchronizeCachedUnitID(igObject *obj);
protected:
    static igMultiTextureExt *_extension;
public:
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    inline void setMode(int mode) { _mode = mode; }
    inline int getMode() const { return _mode; }
    virtual void setStageType(igMultiTextureExt::TEXTURE_STAGE_TYPE type);
    inline virtual igMultiTextureExt::TEXTURE_STAGE_TYPE getStageType() const { return (igMultiTextureExt::TEXTURE_STAGE_TYPE)(igEnum)_type; }
    inline virtual void setFunctionType(igMultiTextureExt::TEXTURE_FUNCTION_TYPE functionType) { _functionType = functionType; }
    inline virtual igMultiTextureExt::TEXTURE_FUNCTION_TYPE getFunctionType() const { return (igMultiTextureExt::TEXTURE_FUNCTION_TYPE)(igEnum)_functionType; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return (short)_unitID; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
    static void userRegister();
private:
    static void arkRegisterUser();
};
}
}

#endif
