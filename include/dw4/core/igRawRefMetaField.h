#ifndef DW4_CORE_IGRAWREFMETAFIELD_H
#define DW4_CORE_IGRAWREFMETAFIELD_H

#include "dw4/core/igRefMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igRawRefMetaField : public igRefMetaField {
public:
    IG_BOOTSTRAP_OBJECT_DEFINE(igRawRefMetaField)
    IG_METAFIELD_SETUP(igRawRefMetaField)
    virtual unsigned short computeSize();
    virtual void print(const igObject *src, unsigned int deep, const char *indent);
    virtual int addToDirectory(igObject *obj, igDirectory *dir);
    inline void set(igObject *obj, void *val) const { *(void **)((char *)obj + _offset) = val; }
    inline void *get(const igObject *obj) const { return *(void **)((char *)obj + _offset); }
};
}
}

#endif
