#ifndef DW4_ATTRS_IGCOPYRENDERDESTINATIONATTR_H
#define DW4_ATTRS_IGCOPYRENDERDESTINATIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igRenderDestinationAttr.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igImage.h"

namespace Gap {
namespace Attrs {
/* Copies a rectangle of what was drawn into an image or a texture. 52 bytes. */
class igCopyRenderDestinationAttr : public igVisualAttribute {
public:
    enum CopyType { NOT_SET, FROM_RENDERDESTINATION_TO_TEXTURE, FROM_RENDERDESTINATION_TO_MEMORY, FROM_RENDERDESTINATION_DEPTH_TO_TEXTURE, FROM_RENDERDESTINATION_DEPTH_TO_MEMORY };
    CopyType _copyType;                            /* +12 */
    igSmartPointer<igRenderDestinationAttr> _pRDAttr; /* +16 */
    igSmartPointer<igImage> _pImage;               /* +20 */
    igSmartPointer<igTextureAttr> _pTextureAttr;   /* +24 */
    int _sourceX;                                  /* +28 */
    int _sourceY;                                  /* +32 */
    int _destinationX;                             /* +36 */
    int _destinationY;                             /* +40 */
    int _sizeW;                                    /* +44 */
    int _sizeH;                                    /* +48 */
    IG_OBJECT_DEFINE(igCopyRenderDestinationAttr)
protected:
    static igMetaField *k_copyType;
    static igMetaField *k_pRDAttr;
    static igMetaField *k_pImage;
    static igMetaField *k_pTextureAttr;
    static igMetaField *k_sourceX;
    static igMetaField *k_sourceY;
    static igMetaField *k_destinationX;
    static igMetaField *k_destinationY;
    static igMetaField *k_sizeW;
    static igMetaField *k_sizeH;
public:
    static igMetaEnum *getCopyTypeMetaEnum();
private:
    static igMetaEnum *CopyType_Meta;
public:
    virtual void apply(igVisualContext *pVC);
    inline void setSourceX(int sourceXParam) { _sourceX = sourceXParam; }
    inline void setSourceY(int sourceYParam) { _sourceY = sourceYParam; }
    inline void setDestinationX(int destinationXParam) { _destinationX = destinationXParam; }
    inline void setDestinationY(int destinationYParam) { _destinationY = destinationYParam; }
    inline void setRenderDestinationAttr(igRenderDestinationAttr *pRDAttr) { _pRDAttr = pRDAttr; }
    inline void setImage(igImage *pImage) { _pImage = pImage; }
    inline void setTexture(igTextureAttr *pTextureAttr) { _pTextureAttr = pTextureAttr; }
    inline void setCopyType(CopyType mode) { _copyType = mode; }
    inline igRenderDestinationAttr *getRenderDestinationAttr(void) { return _pRDAttr; }
    inline igTextureAttr *getTexture(void) { return _pTextureAttr; }
    inline CopyType getCopyType(void) { return _copyType; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
