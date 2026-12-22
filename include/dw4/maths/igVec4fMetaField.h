#ifndef DW4_MATHS_IGVEC4FMETAFIELD_H
#define DW4_MATHS_IGVEC4FMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Math {
/* 52 bytes */
class igVec4fMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec4fMetaField)
    IG_METAFIELD_SETUP(igVec4fMetaField)
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(const igVec4f &def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, const igVec4f &val) const { *(igVec4f *)((char *)obj + _offset) = val; }
    inline const igVec4f &get(const igObject *obj) const { return *(const igVec4f *)((char *)obj + _offset); }
};
}
}

#endif
