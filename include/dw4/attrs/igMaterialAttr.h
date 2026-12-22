#ifndef DW4_ATTRS_IGMATERIALATTR_H
#define DW4_ATTRS_IGMATERIALATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Attrs {
/* 84 bytes */
class igMaterialAttr : public igVisualAttribute {
public:
    float _shininess;                              /* +12 */
    igVec4f _diffuse;                              /* +16 */
    igVec4f _ambient;                              /* +32 */
    igVec4f _emission;                             /* +48 */
    igVec4f _specular;                             /* +64 */
    unsigned int _flags;                           /* +80 */
    IG_OBJECT_DEFINE(igMaterialAttr)
private:
    static igMetaField *k_shininess;
    static igMetaField *k_diffuse;
    static igMetaField *k_ambient;
    static igMetaField *k_emission;
    static igMetaField *k_specular;
    static igMetaField *k_flags;
public:
    virtual void apply(igVisualContext *rc);
    virtual void setShininess(float sh);
    inline float getShininess() const { return _shininess; }
    virtual void setDiffuse(const igVec4f &d);
    virtual void setEmissive(const igVec4f &e);
    virtual void setAmbient(const igVec4f &a);
    virtual void setSpecular(const igVec4f &s);
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
