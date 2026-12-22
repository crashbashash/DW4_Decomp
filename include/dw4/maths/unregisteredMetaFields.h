#ifndef DW4_MATHS_UNREGISTEREDMETAFIELDS_H
#define DW4_MATHS_UNREGISTEREDMETAFIELDS_H
#include "dw4/core/igMetaField.h"
#include "dw4/maths/igMatrix44d.h"
#include "dw4/maths/igVec2d.h"
#include "dw4/maths/igVec3d.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4d.h"

/* The maths library's metafields that DW4 never registers, so reflection has no record of them and their handles
 * stay null. */
namespace Gap {
namespace Math {
/* Four doubles */
class igVec4dMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec4dMetaField)
    inline void set(igObject *obj, const igVec4d &val) const { *(igVec4d *)((char *)obj + _offset) = val; }
    inline const igVec4d &get(const igObject *obj) const { return *(const igVec4d *)((char *)obj + _offset); }
};
/* Three bytes */
class igVec3ucMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec3ucMetaField)
    inline void set(igObject *obj, const igVec3uc &val) const { *(igVec3uc *)((char *)obj + _offset) = val; }
    inline const igVec3uc &get(const igObject *obj) const { return *(const igVec3uc *)((char *)obj + _offset); }
};
/* Three doubles */
class igVec3dMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec3dMetaField)
    inline void set(igObject *obj, const igVec3d &val) const { *(igVec3d *)((char *)obj + _offset) = val; }
    inline const igVec3d &get(const igObject *obj) const { return *(const igVec3d *)((char *)obj + _offset); }
};
/* Two doubles */
class igVec2dMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec2dMetaField)
    inline void set(igObject *obj, const igVec2d &val) const { *(igVec2d *)((char *)obj + _offset) = val; }
    inline const igVec2d &get(const igObject *obj) const { return *(const igVec2d *)((char *)obj + _offset); }
};
/* A 4x4 matrix of doubles */
class igMatrix44dMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igMatrix44dMetaField)
    inline void set(igObject *obj, const igMatrix44d &val) const { *(igMatrix44d *)((char *)obj + _offset) = val; }
    inline const igMatrix44d &get(igObject *obj) const { return *(const igMatrix44d *)((char *)obj + _offset); }
};
}
}

#endif
