#ifndef DW4_CORE_IGUNSIGNEDLONGMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDLONGMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igUnsignedLongMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igUnsignedLongMetaField)
    IG_METAFIELD_SETUP(igUnsignedLongMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(unsigned long long def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, unsigned long long val) const { *(unsigned long long *)((char *)obj + _offset) = val; }
    inline unsigned long long get(const igObject *obj) const { return *(unsigned long long *)((char *)obj + _offset); }
};
}
}

#endif
