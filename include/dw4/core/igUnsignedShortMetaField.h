#ifndef DW4_CORE_IGUNSIGNEDSHORTMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDSHORTMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igUnsignedShortMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igUnsignedShortMetaField)
    IG_METAFIELD_SETUP(igUnsignedShortMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(unsigned short def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, unsigned short val) const { *(unsigned short *)((char *)obj + _offset) = val; }
    inline unsigned short get(const igObject *obj) const { return *(unsigned short *)((char *)obj + _offset); }
};
}
}

#endif
