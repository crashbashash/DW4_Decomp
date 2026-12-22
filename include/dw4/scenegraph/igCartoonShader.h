#ifndef DW4_SCENEGRAPH_IGCARTOONSHADER_H
#define DW4_SCENEGRAPH_IGCARTOONSHADER_H

#include "dw4/attrs/igLightAttr.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureCoordSourceAttr.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/scenegraph/igGeometryList.h"
#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/scenegraph/igTraversalFunctionList.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Sg {

/* Alchemy's cartoon shader: the outline and shade textures, the geometries collected with their model-view
 * matrices, the two texture coordinate sets generated for them and the light they are generated from. The game
 * does not register the class; the scene graph keeps its drawing code. */
class igCartoonShader : public igGroup {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igSmartPointer<igTextureBindAttr> _oTex;                                               /* +32 */
    igSmartPointer<igTextureBindAttr> _sTex;                                               /* +36 */
    igSmartPointer<igModelViewMatrixAttrList> _mats;                                       /* +40 */
    igSmartPointer<igGeometryList> _geoms;                                                 /* +44 */
    int _oTexCoordIndex;                                                                   /* +48 */
    int _sTexCoordIndex;                                                                   /* +52 */
    igVec4f _lightPosition;                                                                /* +56 */
    igMatrix44f _m;                                                                        /* +72 */
    igSmartPointer<igLightAttr> _light;                                                    /* +136 */
    igSmartPointer<igTraversalFunctionList> _savedTraversalFunctions;                      /* +140 */
    igSmartPointer<igMetaObjectList> _geometryMetaObjects;                                 /* +144 */
    igSmartPointer<igTextureCoordSourceAttr> _tcs0;                                        /* +148 */
    igSmartPointer<igTextureCoordSourceAttr> _tcs1;                                        /* +152 */
    igSmartPointer<igTransformSource> _ts;                                                 /* +156 */

    virtual void setOutlineTexture(igTextureBindAttr *tb);                                 /* slot 35 */
    virtual void setShadeTexture(igTextureBindAttr *tb);
    virtual void setOutlineTextureCoordIndex(int i);
    virtual void setShadeTextureCoordIndex(int i);
    virtual void appendGeometry(igGeometry *geom, igModelViewMatrixAttr *mvm);             /* slot 39 */

    void updateLightPosition();
    void generateTexCoords(igCommonTraversal *traversal);
    void shade(igCommonTraversal *traversal);
};
}
}

/* The shader whose geometries are being collected. */
extern Gap::Sg::igCartoonShader *g_cartoonShader;
/* The attributes the shader's passes override: every pass, the pass or stage of one texture. */
extern igAttr *g_cartoonPassAttr0;
extern igAttr *g_cartoonPassAttr1;
extern igAttr *g_cartoonPassAttr2;
extern igAttr *g_cartoonShadeStageAttr;
extern igAttr *g_cartoonOutlineStageAttr;
extern igTextureStateAttr *g_cartoonOutlineTextureStateAttr;
extern igAttr *g_cartoonOutlinePassAttr0;
extern igAttr *g_cartoonOutlinePassAttr1;

namespace Gap {
namespace Sg {

IG_TRAVERSAL_RETURN igCartoonTraverseGeometry(igTraversal *traversal, igObject *object);
}
}

#endif
