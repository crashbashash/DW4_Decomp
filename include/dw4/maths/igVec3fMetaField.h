#ifndef DW4_MATHS_IGVEC3FMETAFIELD_H
#define DW4_MATHS_IGVEC3FMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Math {
/* 52 bytes */
class igVec3fMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec3fMetaField)
    IG_METAFIELD_SETUP(igVec3fMetaField)
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(const igVec3f &def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, const igVec3f &val) const { *(igVec3f *)((char *)obj + _offset) = val; }
    inline const igVec3f &get(const igObject *obj) const { return *(const igVec3f *)((char *)obj + _offset); }
};
}
}

#endif
