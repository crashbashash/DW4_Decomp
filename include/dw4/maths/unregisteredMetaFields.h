#ifndef DW4_UNREGISTEREDMETAFIELDS_H
#define DW4_UNREGISTEREDMETAFIELDS_H
#include "dw4/support/reflected.h"

/* The maths library's metafields that DW4 never registers, so reflected.h has no struct for them and their handles
 * stay null. */
namespace Gap {
namespace Math {
/* Four doubles */
class igVec4dMetaField : public Gap::Core::igMetaField {
public:
    IG_OBJECT_DEFINE(igVec4dMetaField)
};
/* Three bytes */
class igVec3ucMetaField : public Gap::Core::igMetaField {
public:
    IG_OBJECT_DEFINE(igVec3ucMetaField)
};
/* Three doubles */
class igVec3dMetaField : public Gap::Core::igMetaField {
public:
    IG_OBJECT_DEFINE(igVec3dMetaField)
};
/* Two doubles */
class igVec2dMetaField : public Gap::Core::igMetaField {
public:
    IG_OBJECT_DEFINE(igVec2dMetaField)
};
/* A 4x4 matrix of doubles */
class igMatrix44dMetaField : public Gap::Core::igMetaField {
public:
    IG_OBJECT_DEFINE(igMatrix44dMetaField)
};
}
}

#endif
