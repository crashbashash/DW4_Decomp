#ifndef DW4_ATTRS_IGRENDERDESTINATIONATTR_H
#define DW4_ATTRS_IGRENDERDESTINATIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Attrs {
/* A buffer to draw into, of its own or in a texture. 68 bytes. */
class igRenderDestinationAttr : public igVisualAttribute {
public:
    enum RENDERDESTINATION_CREATE_MODE { RENDERDESTINATION_CREATE_MODE_INHERIT = 0, RENDERDESTINATION_CREATE_MODE_AUTONOMOUS = 1, RENDERDESTINATION_CREATE_MODE_USE_DEFAULT = 2 };
    enum RENDERDESTINATION_TEXTURE_CREATE_MODE { RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE = 0, RENDERDESTINATION_TEXTURE_CREATE_MODE_USE_SPECIFIED = 1 };
    RENDERDESTINATION_CREATE_MODE _iCreateMode;    /* +12 */
    RENDERDESTINATION_TEXTURE_CREATE_MODE _iTexCreateMode; /* +16 */
    int _iRDHandle;                                /* +20 */
    bool _bEnabled;                                /* +24 */
    char _pad25[3];
    int _iPrevRDHandle;                            /* +28 */
    igSmartPointer<igTextureAttr> _pTex;           /* +32 */
    IG_GFX_RENDERDESTINATION_TYPE _iType;          /* +36 */
    int _iSizeX;                                   /* +40 */
    int _iSizeY;                                   /* +44 */
    int _iColorBitCount;                           /* +48 */
    int _iAlphaBitCount;                           /* +52 */
    int _iDepthBitCount;                           /* +56 */
    int _iStencilBitCount;                         /* +60 */
    igSmartPointer<igVisualContext> _vc;           /* +64 */
    IG_OBJECT_DEFINE(igRenderDestinationAttr)
private:
    static igMetaField *k_iCreateMode;
    static igMetaField *k_iTexCreateMode;
    static igMetaField *k_iRDHandle;
    static igMetaField *k_bEnabled;
    static igMetaField *k_iPrevRDHandle;
    static igMetaField *k_pTex;
    static igMetaField *k_iType;
    static igMetaField *k_iSizeX;
    static igMetaField *k_iSizeY;
    static igMetaField *k_iColorBitCount;
    static igMetaField *k_iAlphaBitCount;
    static igMetaField *k_iDepthBitCount;
    static igMetaField *k_iStencilBitCount;
    static igMetaField *k_vc;
public:
    static igMetaEnum *getRENDERDESTINATION_CREATE_MODEMetaEnum();
private:
    static igMetaEnum *RENDERDESTINATION_CREATE_MODE_Meta;
public:
    static igMetaEnum *getRENDERDESTINATION_TEXTURE_CREATE_MODEMetaEnum();
private:
    static igMetaEnum *RENDERDESTINATION_TEXTURE_CREATE_MODE_Meta;
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    inline void setState(bool bEnable) { _bEnabled = bEnable; }
    inline void setType(IG_GFX_RENDERDESTINATION_TYPE iType) { _iType = iType; }
    inline IG_GFX_RENDERDESTINATION_TYPE getType(void) const { return (IG_GFX_RENDERDESTINATION_TYPE)(igEnum)_iType; }
    inline void setCreateMode(RENDERDESTINATION_CREATE_MODE iMode) { _iCreateMode = iMode; }
    inline RENDERDESTINATION_CREATE_MODE getCreateMode(void) { return (RENDERDESTINATION_CREATE_MODE)(igEnum)_iCreateMode; }
    inline void setHandle(int iRDHandle) { _iRDHandle = iRDHandle; }
    inline int getHandle(void) { return _iRDHandle; }
    inline void setSize(int w, int h) { _iSizeX = w; _iSizeY = h; }
    inline void setTexture(igTextureAttr *pTexture) { _pTex = pTexture; }
    inline igTextureAttr *getTexture(void) { return _pTex; }
    inline void setTextureCreateMode(RENDERDESTINATION_TEXTURE_CREATE_MODE iMode) { _iTexCreateMode = iMode; }
    inline RENDERDESTINATION_TEXTURE_CREATE_MODE getTextureCreateMode(void) { return (RENDERDESTINATION_TEXTURE_CREATE_MODE)(igEnum)_iTexCreateMode; }
    inline void setDepthBitsPerPixel(int iBits) { _iDepthBitCount = iBits; }
    inline void setStencilBitsPerPixel(int iBits) { _iStencilBitCount = iBits; }
    virtual void synchronizeDefault(igVisualContext *pVC);
    virtual void reset();
};
}
}

#endif
