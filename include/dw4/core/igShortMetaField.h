#ifndef DW4_CORE_IGSHORTMETAFIELD_H
#define DW4_CORE_IGSHORTMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igShortMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igShortMetaField)
    IG_METAFIELD_SETUP(igShortMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(short def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, short val) const { *(short *)((char *)obj + _offset) = val; }
    inline short get(const igObject *obj) const { return *(short *)((char *)obj + _offset); }
};
}
}

#endif
