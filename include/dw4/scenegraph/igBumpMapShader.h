#ifndef DW4_IGBUMPMAPSHADER_H
#define DW4_IGBUMPMAPSHADER_H

#include "dw4/support/reflected.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Sg {

/* Alchemy's emboss bump-map shader. The game does not register the class; the scene graph keeps its drawing code. */
class igBumpMapShader : public Gap::Sg::igGroup {
public:
    igSmartPointer<igTextureBindAttr> _bumpTex;                                            /* +32 */
    igSmartPointer<igTextureBindAttr> _invBumpTex;                                         /* +36 */
    igSmartPointer<igModelViewMatrixAttrList> _mats;                                       /* +40 */
    igSmartPointer<igGeometryList> _geoms;                                                 /* +44 */
    int _bumpTexCoordIndex;                                                                /* +48 */
    int _reservedTexCoordIndex;                                                            /* +52 */
    igSmartPointer< ::igVec3fList> _lightPositions;                                        /* +56 */
    igSmartPointer<igFloatList> _lightIntensities;                                         /* +60 */
    unsigned char _lightMask;                                                              /* +64 */
    float _strength;                                                                       /* +68 */
    unsigned char _ambient;                                                                /* +72 */
    float _diffuse;                                                                        /* +76 */
    igMatrix44f _m;                                                                        /* +80 */
    igSmartPointer<igLightList> _lights;                                                   /* +144 */
    igVec3f _diffuseMaterial;                                                              /* +148 */
    igSmartPointer<igImage> _bumpTexImage;                                                 /* +160 */
    igSmartPointer<igTextureBindAttr> _bumpTex1;                                           /* +164 */
    igSmartPointer<igTextureBindAttr> _unused;                                             /* +168 */
    igSmartPointer<igTextureBindAttr> _materialTex;                                        /* +172 */
    igSmartPointer<igTextureCoordSourceAttr> _bumpTextureCoordSource;                      /* +176 */
    igSmartPointer<igTextureCoordSourceAttr> _shiftedTextureCoordSource;                   /* +180 */
    igSmartPointer<igBitMask> _geomHasTexture;                                             /* +184 */
    igSmartPointer<igTextureBindAttr> _bumpTex2;                                           /* +188 */
    igSmartPointer<igTextureBindAttr> _normalTexture;                                      /* +192 */
    igSmartPointer<igTransformSource> _ts;                                                 /* +196 */

    virtual void setBumpTexture(igTextureBindAttr *tb);                                    /* slot 35 */
    virtual void setBumpTextureCoordIndex(int idx);
    virtual void setReservedTextureCoordIndex(int idx);
    virtual void setInverseBumpTexture(igTextureBindAttr *tb);
    virtual void appendGeometry(igGeometry *geom, igModelViewMatrixAttr *mvm);             /* slot 39 */

    inline const igVec3f &getLightPosition(int i) { return ((igVec3f *)_lightPositions->_data)[i]; }
    void setLightState(int i, bool enable);
    unsigned char getLightState(int i);
    unsigned char getLightStates();
    /* Whether there is a lit light, a light position and an alpha bump image; finds the image on first use. */
    bool isDrawable();
    void updateLightStates(igCommonTraversal *traversal);
    void collectGeometry(igCommonTraversal *traversal);
    void generateEmboss(igCommonTraversal *traversal);
    void drawPasses(igCommonTraversal *traversal);
    void shade(igCommonTraversal *traversal);
};
}
}

/* The shader whose geometries are being collected. */
extern Gap::Sg::igBumpMapShader *g_bumpMapShader;
/* The attributes the shader's passes override: the whole drawing, every pass, the passes that draw the bump
 * texture, the passes that add up the light, the last pass, and one of each pass. */
extern Gap::Attrs::igAttr *g_bumpMapAttr0;
extern Gap::Attrs::igAttr *g_bumpMapAttr1;
extern Gap::Attrs::igAttr *g_bumpMapEveryPassAttr;
extern Gap::Attrs::igAttr *g_bumpMapBumpTextureAttr;
extern Gap::Attrs::igAttr *g_bumpMapLightPassAttr;
extern Gap::Attrs::igAttr *g_bumpMapLastPassAttr;
extern Gap::Attrs::igAttr *g_bumpMapPass1Attr;
extern Gap::Attrs::igAttr *g_bumpMapPass2Attr;
extern Gap::Attrs::igAttr *g_bumpMapPass3Attr;
extern Gap::Attrs::igAttr *g_bumpMapPass4Attr;
extern Gap::Attrs::igAttr *g_bumpMapPass5Attr;

namespace Gap {
namespace Sg {

IG_TRAVERSAL_RETURN igBumpMapTraverseGeometry(igTraversal *traversal, igObject *object);
}
}

#endif
