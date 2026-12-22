#ifndef DW4_CORE_IGUNSIGNEDLONGARRAYMETAFIELD_H
#define DW4_CORE_IGUNSIGNEDLONGARRAYMETAFIELD_H

#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igUnsignedLongArrayMetaField : public igUnsignedLongMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igUnsignedLongArrayMetaField)
    IG_METAFIELD_SETUP(igUnsignedLongArrayMetaField)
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
