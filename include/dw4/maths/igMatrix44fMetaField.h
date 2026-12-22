#ifndef DW4_MATHS_IGMATRIX44FMETAFIELD_H
#define DW4_MATHS_IGMATRIX44FMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Math {
/* 52 bytes */
class igMatrix44fMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igMatrix44fMetaField)
    IG_METAFIELD_SETUP(igMatrix44fMetaField)
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(const igMatrix44f &def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, const igMatrix44f &val) const { *(igMatrix44f *)((char *)obj + _offset) = val; }
    inline const igMatrix44f &get(igObject *obj) const { return *(const igMatrix44f *)((char *)obj + _offset); }
};
}
}

#endif
