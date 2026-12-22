#ifndef DW4_CORE_IGLONGMETAFIELD_H
#define DW4_CORE_IGLONGMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igLongMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igLongMetaField)
    IG_METAFIELD_SETUP(igLongMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(long long def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, long long val) const { *(long long *)((char *)obj + _offset) = val; }
    inline long long get(igObject *obj) const { return *(long long *)((char *)obj + _offset); }
};
}
}

#endif
