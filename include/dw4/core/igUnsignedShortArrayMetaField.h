#ifndef DW4_CORE_IGUNSIGNEDSHORTARRAYMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDSHORTARRAYMETAFIELD_H

#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igUnsignedShortArrayMetaField : public igUnsignedShortMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igUnsignedShortArrayMetaField)
    IG_METAFIELD_SETUP(igUnsignedShortArrayMetaField)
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
