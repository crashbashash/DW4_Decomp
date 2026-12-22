#ifndef DW4_CORE_IGUNSIGNEDCHARMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDCHARMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igUnsignedCharMetaField : public igMetaField {
public:
    IG_OBJECT_DEFINE(igUnsignedCharMetaField)
    IG_METAFIELD_SETUP(igUnsignedCharMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(unsigned char def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, unsigned char val) const { *(unsigned char *)((char *)obj + _offset) = val; }
    inline unsigned char get(const igObject *obj) const { return *(unsigned char *)((char *)obj + _offset); }
};
}
}

#endif
