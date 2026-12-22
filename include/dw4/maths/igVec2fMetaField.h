#ifndef DW4_MATHS_IGVEC2FMETAFIELD_H
#define DW4_MATHS_IGVEC2FMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Math {
/* 52 bytes */
class igVec2fMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igVec2fMetaField)
    IG_METAFIELD_SETUP(igVec2fMetaField)
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(const igVec2f &def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, const igVec2f &val) const { *(igVec2f *)((char *)obj + _offset) = val; }
    inline const igVec2f &get(const igObject *obj) const { return *(const igVec2f *)((char *)obj + _offset); }
};
}
}

#endif
