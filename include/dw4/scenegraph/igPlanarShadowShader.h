#ifndef DW4_SCENEGRAPH_IGPLANARSHADOWSHADER_H
#define DW4_SCENEGRAPH_IGPLANARSHADOWSHADER_H

#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igLightList.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/attrs/igStencilStateAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/maths/igVolume.h"
#include "dw4/scenegraph/igGeometryList.h"

namespace Gap {
namespace Sg {
/* Draws its children again for each light, flattened onto a plane in the colour of a shadow. 112 bytes. */
class igPlanarShadowShader : public igAttrSet {
public:
    igSmartPointer<igLightList> _lights;           /* +40 */
    igSmartPointer<igModelViewMatrixAttrList> _mvmList; /* +44 */
    igVec4f _shadowPlane;                          /* +48 */
    igVec4f _shadowColor;                          /* +64 */
    igSmartPointer<igModelViewMatrixAttrList> _mats; /* +80 */
    igSmartPointer<igGeometryList> _geoms;         /* +84 */
    igSmartPointer<igAttrList> _blendmats;         /* +88 */
    igSmartPointer<igVolume> _savedBounds;         /* +92 */
    igSmartPointer<igVolume> _unused;              /* +96 */
    igSmartPointer<igColorAttr> _shadowColorAttr;  /* +100 */
    igSmartPointer<igStencilStateAttr> _stencilState; /* +104 */
    bool _shadowUseBlend;                          /* +108 */
    bool _shadowUseStencil;                        /* +109 */
    char _pad110[2];
    IG_OBJECT_DEFINE(igPlanarShadowShader)
private:
    static igMetaField *k_lights;
    static igMetaField *k_mvmList;
    static igMetaField *k_shadowPlane;
    static igMetaField *k_shadowColor;
    static igMetaField *k_mats;
    static igMetaField *k_geoms;
    static igMetaField *k_blendmats;
    static igMetaField *k_savedBounds;
    static igMetaField *k_unused;
    static igMetaField *k_shadowColorAttr;
    static igMetaField *k_stencilState;
protected:
    static igMetaField *k_shadowUseBlend;
    static igMetaField *k_shadowUseStencil;
private:
    static igBlendFunctionAttr *bf_blend;
    static igBlendFunctionAttr *bf_black;
    static igBlendStateAttr *blendEnable0;
    static igLightingStateAttr *lightDisable0;
    static igTextureStateAttr *textureDisable0;
    static igGeometryMaskAttr *gm;
    static igAlphaStateAttr *alphaDisable;
    static igStencilFunctionAttr *sf;
    static igCullFaceAttr *cullingDisable;
public:
    void shade(igCommonTraversal *ct);
    void computeProjectionMatrices(igCommonTraversal *ct);
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    inline virtual void reset() {
        _mats->removeAll();
        _geoms->removeAll();
        _blendmats->removeAll();
        _savedBounds = 0;
        _unused = 0;
    }
    virtual void appendGeometry(igGeometry *geom, igModelViewMatrixAttr *mvm, igAttr *blend);
};
}
}

#endif
