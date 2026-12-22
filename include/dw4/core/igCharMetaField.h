#ifndef DW4_CORE_IGCHARMETAFIELD_H
#define DW4_CORE_IGCHARMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igCharMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igCharMetaField)
    IG_METAFIELD_SETUP(igCharMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(char def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, char val) const { *(char *)((char *)obj + _offset) = val; }
    inline char get(igObject *obj) const { return *(char *)((char *)obj + _offset); }
};
}
}

#endif
