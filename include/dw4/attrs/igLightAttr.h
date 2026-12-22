#ifndef DW4_ATTRS_IGLIGHTATTR_H
#define DW4_ATTRS_IGLIGHTATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/core/igCore.h"

namespace Gap {
namespace Attrs {
/* A light: its kind, place, direction, colours and fall-off. 148 bytes. */
class igLightAttr : public igVisualAttribute {
public:
    IG_GFX_LIGHT_TYPE _lightType;                  /* +12 */
    int _lightId;                                  /* +16 */
    igVec3f _position;                             /* +20 */
    igVec4f _ambient;                              /* +32 */
    igVec4f _diffuse;                              /* +48 */
    igVec4f _specular;                             /* +64 */
    igVec3f _direction;                            /* +80 */
    float _falloff;                                /* +92 */
    float _cutoff;                                 /* +96 */
    igVec3f _attenuation;                          /* +100 */
    float _shininess;                              /* +112 */
    igVec3f _cachedPosition;                       /* +116 */
    igVec3f _cachedDirection;                      /* +128 */
    igSmartPointer<igVisualContext> _vc;           /* +140 */
    bool _changed;                                 /* +144 */
    bool _cacheable;                               /* +145 */
    char _pad146[2];
    IG_OBJECT_DEFINE(igLightAttr)
    inline void setType(IG_GFX_LIGHT_TYPE t) { _lightType = t; _changed = true; }
private:
    static igMetaField *k_lightType;
    static igMetaField *k_lightId;
    static igMetaField *k_position;
    static igMetaField *k_ambient;
    static igMetaField *k_diffuse;
    static igMetaField *k_specular;
    static igMetaField *k_direction;
    static igMetaField *k_falloff;
    static igMetaField *k_cutoff;
    static igMetaField *k_attenuation;
    static igMetaField *k_shininess;
    static igMetaField *k_cachedPosition;
    static igMetaField *k_cachedDirection;
    static igMetaField *k_vc;
    static igMetaField *k_changed;
    static igMetaField *k_cacheable;
    static void lightChanged(igObject *obj);
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    inline IG_GFX_LIGHT_TYPE getType() const { return (IG_GFX_LIGHT_TYPE)(igEnum)_lightType; }
    inline int getHandle() const { return _lightId; }
    virtual void setDiffuse(const igVec4f &d);
    virtual void setAmbient(const igVec4f &a);
    virtual void setSpecular(const igVec4f &s);
    virtual void setPosition(const igVec3f &p);
    virtual void setDirection(const igVec3f &d);
    virtual void setCutoffAngle(float c);
    inline float getCutoffAngle() { return _cutoff; }
    virtual void setFalloffRate(float e);
    inline float getFalloffRate() { return _falloff; }
    virtual void setAttenuation(const igVec3f &a);
    virtual void synchronizeDefault(igVisualContext *vc);
    inline virtual void setVisualContext(igVisualContext *vc) { _vc = vc; }
    inline igVisualContext *getVisualContext() { return _vc; }
    virtual void reset();
    friend class igLightSet;
    const igVec3f &getPosition() const;
    const igVec3f &getDirection() const;
};
}
}

extern "C" {

extern igMetaField *g_igLightAttr_directionMetaField;

}

#endif
