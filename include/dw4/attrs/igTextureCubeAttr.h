#ifndef DW4_ATTRS_IGTEXTURECUBEATTR_H
#define DW4_ATTRS_IGTEXTURECUBEATTR_H

#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igImage.h"

namespace Gap {
namespace Attrs {
/* A texture of six sides, for reflections. 104 bytes. */
class igTextureCubeAttr : public igTextureAttr {
public:
    enum CubeFaceID { FACE_NEG_X = 0, FACE_POS_X, FACE_NEG_Y, FACE_POS_Y, FACE_NEG_Z, FACE_POS_Z };
    enum ApplyType { NOT_SET = 0, CUBE_MAP, SPHERE_MAP };
    igSmartPointer<igImage> _cubeImage[6];         /* +72 */
    ApplyType _applyType;                          /* +96 */
    int _unused;                                   /* +100 */
    IG_OBJECT_DEFINE(igTextureCubeAttr)
private:
    static igMetaField *k_cubeImage;
    static igMetaField *k_applyType;
    static igMetaField *k_unused;
public:
    static igMetaEnum *getApplyTypeMetaEnum();
private:
    static igMetaEnum *ApplyType_Meta;
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    inline void setCubeImage(igImage *image, CubeFaceID faceIndex) { _cubeImage[faceIndex] = image; }
    inline igImage *getCubeImage(CubeFaceID faceIndex) { return _cubeImage[faceIndex]; }
    inline void setApplyType(ApplyType type) { _applyType = type; }
    inline ApplyType getApplyType() { return (ApplyType)(igEnum)_applyType; }
    void releaseImage(ApplyType type);
    inline int doesSphereMapExist() { return getImage(0) != 0; }
};
}
}

#endif
