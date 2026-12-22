#ifndef DW4_CORE_IGINTMETAFIELD_H
#define DW4_CORE_IGINTMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 52 bytes */
class igIntMetaField : public igMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igIntMetaField)
    IG_METAFIELD_SETUP(igIntMetaField)
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(int def);
    virtual int computeRequiredAlignment();
    inline void set(igObject *obj, int val) const { *(int *)((char *)obj + _offset) = val; }
    inline int get(igObject *obj) const { return *(int *)((char *)obj + _offset); }
};
}
}

#endif
