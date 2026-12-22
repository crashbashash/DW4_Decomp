#ifndef DW4_CORE_IGENUMMETAFIELD_H
#define DW4_CORE_IGENUMMETAFIELD_H

#include "dw4/core/igMetaField.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igEnumMetaField : public igMetaField {
public:
    igGetMetaEnumFunction *_getMetaEnumFunction;   /* +52 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igEnumMetaField)
    IG_METAFIELD_SETUP(igEnumMetaField)
private:
    static igMetaField *k_getMetaEnumFunction;
public:
    virtual unsigned short computeSize();
    virtual int setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir);
    virtual igStringRef getStringFromMemory(const void *srcMem, igDirectory *dir);
    void setDefault(const int &def);
    virtual int computeRequiredAlignment();
    inline const igMetaEnum *getMetaEnum() const { return (*_getMetaEnumFunction)(); }
    inline void set(igObject *obj, int val) const { *(int *)((char *)obj + _offset) = val; }
    inline int get(igObject *obj) const { return *(int *)((char *)obj + _offset); }
};
}
}

#endif
