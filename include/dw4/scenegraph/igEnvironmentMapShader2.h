#ifndef DW4_SCENEGRAPH_IGENVIRONMENTMAPSHADER2_H
#define DW4_SCENEGRAPH_IGENVIRONMENTMAPSHADER2_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/attrs/igAttrListList.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureCoordSourceAttr.h"
#include "dw4/attrs/igTextureCubeAttr.h"
#include "dw4/attrs/igTextureFunctionAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

class igVec3f;

namespace Gap {
namespace Sg {
/* Draws its children with a texture and, over it, the reflection of an environment map. 112 bytes. */
class igEnvironmentMapShader2 : public igGroup {
public:
    igSmartPointer<igTextureCubeAttr> _envMapTexture; /* +32 */
    igSmartPointer<igTextureBindAttr> _diffuseTextureBind; /* +36 */
    int _diffuseTextureCoordIndex;                 /* +40 */
    float _reflectionAmount;                       /* +44 */
    bool _isTransparent;                           /* +48 */
    char _pad49[3];
    igSmartPointer<igTextureAttr> _glossMapTexture; /* +52 */
    int _glossTextureCoordIndex;                   /* +56 */
    bool _configured;                              /* +60 */
    char _pad61[3];
    igSmartPointer<igAttrListList> _attrPushLists; /* +64 */
    igSmartPointer<igAttrListList> _attrPopLists;  /* +68 */
    bool _useRenderPackage;                        /* +72 */
    bool _discardUnusedImages;                     /* +73 */
    char _pad74[2];
    igSmartPointer<igTextureBindAttr> _envMapTextureBind; /* +76 */
    igSmartPointer<igTextureCoordSourceAttr> _envMapCoordSource; /* +80 */
    igSmartPointer<igTextureFunctionAttr> _envMapTextureFunc; /* +84 */
    igSmartPointer<igTextureCoordSourceAttr> _diffuseCoordSource; /* +88 */
    igSmartPointer<igTextureFunctionAttr> _diffuseTextureFunc; /* +92 */
    igSmartPointer<igBlendStateAttr> _diffuseBlendState; /* +96 */
    igSmartPointer<igTextureBindAttr> _glossMapTextureBind; /* +100 */
    igSmartPointer<igTextureCoordSourceAttr> _glossMapCoordSource; /* +104 */
    igSmartPointer<igTextureFunctionAttr> _glossMapTextureFunc; /* +108 */
    IG_ABSTRACT_OBJECT_DEFINE(igEnvironmentMapShader2)
protected:
    static igMetaField *k_envMapTexture;
    static igMetaField *k_diffuseTextureBind;
    static igMetaField *k_diffuseTextureCoordIndex;
    static igMetaField *k_reflectionAmount;
    static igMetaField *k_isTransparent;
    static igMetaField *k_glossMapTexture;
    static igMetaField *k_glossTextureCoordIndex;
    static igMetaField *k_configured;
    static igMetaField *k_attrPushLists;
    static igMetaField *k_attrPopLists;
    static igMetaField *k_useRenderPackage;
    static igMetaField *k_discardUnusedImages;
    static igMetaField *k_envMapTextureBind;
    static igMetaField *k_envMapCoordSource;
    static igMetaField *k_envMapTextureFunc;
    static igMetaField *k_diffuseCoordSource;
    static igMetaField *k_diffuseTextureFunc;
    static igMetaField *k_diffuseBlendState;
    static igMetaField *k_glossMapTextureBind;
    static igMetaField *k_glossMapCoordSource;
    static igMetaField *k_glossMapTextureFunc;
public:
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void setEnvironmentMapTexture(igTextureCubeAttr *envMapTexture);
    virtual void setDiffuseTexture(igTextureBindAttr *tex);
    virtual void setDiffuseTextureCoordIndex(int index);
    virtual void setGlossMapTexture(igTextureAttr *glossMapTexture);
    virtual void setGlossTextureCoordIndex(int index);
    virtual void setReflectionAmount(float amount);
    virtual void setTransparencyState(bool enabled);
    virtual void shade(igCommonTraversal *ct);
    inline virtual void update(igCommonTraversal *ct) {}
    virtual void setRenderPackageState(bool enable);
    inline virtual bool getRenderPackageState() { return false; }
    inline virtual void reset() { _configured = false; }
    virtual void configure(igCapabilityManager *capabilityManager);
    virtual void initStaticAttrs(igCapabilityManager *capabilityManager);
    virtual void destroyStaticAttrs();
    virtual void initAttrs(igCapabilityManager *capabilityManager);
    virtual void destroyAttrs();
    inline virtual bool isTransformable() const { return false; }
protected:
    static igTextureStateAttr *_texEnableStage0;
public:
    static igBlendStateAttr *_blendingEnable;
    static igBlendStateAttr *_blendingDisable;
    static igSmartPointer<igAlphaStateAttr> _alphaTestDisable;
    static void GenerateSphereMapData(int sphereWidth, int sphereHeight, int numComponents, igImage *imagePosX, igImage *imageNegX, igImage *imagePosY, igImage *imageNegY, igImage *imagePosZ, igImage *imageNegZ, unsigned char *outputData);
protected:
    static void GetSpherePixel(igVec3f &ray, igImage *image, int &faceIndex, unsigned char *result);
public:
    static int GetFaceID(igVec3f &ray);
};
}
}

#endif
