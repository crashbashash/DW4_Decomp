#ifndef DW4_ATTRS_IGBLENDFUNCTIONATTR_H
#define DW4_ATTRS_IGBLENDFUNCTIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igBlendEquationExt.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* How a pixel is blended with the one behind it. 52 bytes. */
class igBlendFunctionAttr : public igVisualAttribute {
public:
    enum BLENDING_FUNCTION_COLOR_PSX2 { IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_ZERO };
    enum BLENDING_FUNCTION_ALPHA_PSX2 { IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_ALPHA_FIX };
    IG_GFX_BLENDING_FUNCTION _src;                 /* +12 */
    IG_GFX_BLENDING_FUNCTION _dst;                 /* +16 */
    int _eq;                                       /* +20 */
    igSmartPointer<igBlendEquationExt> _blendEquationExt; /* +24 */
    unsigned char _blendConstant;                  /* +28 */
    char _pad29[1];
    short _blendStage;                             /* +30 */
    float _blendConstantFloat;                     /* +32 */
    BLENDING_FUNCTION_COLOR_PSX2 _blendA;          /* +36 */
    BLENDING_FUNCTION_COLOR_PSX2 _blendB;          /* +40 */
    BLENDING_FUNCTION_ALPHA_PSX2 _blendC;          /* +44 */
    BLENDING_FUNCTION_COLOR_PSX2 _blendD;          /* +48 */
    IG_OBJECT_DEFINE(igBlendFunctionAttr)
private:
    static igMetaField *k_src;
    static igMetaField *k_dst;
    static igMetaField *k_eq;
    static igMetaField *k_blendEquationExt;
    static igMetaField *k_blendConstant;
    static igMetaField *k_blendStage;
    static igMetaField *k_blendConstantFloat;
public:
    static igMetaEnum *getBLENDING_FUNCTION_COLOR_PSX2MetaEnum();
private:
    static igMetaEnum *BLENDING_FUNCTION_COLOR_PSX2_Meta;
public:
    static igMetaEnum *getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum();
private:
    static igMetaEnum *BLENDING_FUNCTION_ALPHA_PSX2_Meta;
    static void synchronizeCachedUnitID(igObject *obj);
protected:
    static igMetaField *k_blendA;
    static igMetaField *k_blendB;
    static igMetaField *k_blendC;
    static igMetaField *k_blendD;
private:
    static void constantChanged(igObject *obj);
public:
    inline BLENDING_FUNCTION_COLOR_PSX2 getBlendA() const { return _blendA; }
    inline BLENDING_FUNCTION_COLOR_PSX2 getBlendB() const { return _blendB; }
    inline BLENDING_FUNCTION_ALPHA_PSX2 getBlendC() const { return _blendC; }
    inline BLENDING_FUNCTION_COLOR_PSX2 getBlendD() const { return _blendD; }
private:
    static igBlendEquationExt *_extension;
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    virtual void setSource(IG_GFX_BLENDING_FUNCTION s);
    inline IG_GFX_BLENDING_FUNCTION getSource() const { return (IG_GFX_BLENDING_FUNCTION)(igEnum)_src; }
    virtual void setDestination(IG_GFX_BLENDING_FUNCTION d);
    inline IG_GFX_BLENDING_FUNCTION getDestination() const { return (IG_GFX_BLENDING_FUNCTION)(igEnum)_dst; }
    virtual void postFileRead();
    inline short getNonCachedUnitID() const { return _blendStage; }
    virtual void setUnitID(short id);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual int getUnitCount(igCapabilityManager *capabilityManager);
};
}
}

#endif
