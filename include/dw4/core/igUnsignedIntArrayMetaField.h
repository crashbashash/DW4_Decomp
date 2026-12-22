#ifndef DW4_CORE_IGUNSIGNEDINTARRAYMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDINTARRAYMETAFIELD_H

#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igUnsignedIntArrayMetaField : public igUnsignedIntMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igUnsignedIntArrayMetaField)
    IG_METAFIELD_SETUP(igUnsignedIntArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
};
}
}

#endif
