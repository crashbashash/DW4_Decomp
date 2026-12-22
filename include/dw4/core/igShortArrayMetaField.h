#ifndef DW4_CORE_IGSHORTARRAYMETAFIELD_H
#define DW4_CORE_IGSHORTARRAYMETAFIELD_H

#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igShortArrayMetaField : public igShortMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igShortArrayMetaField)
    IG_METAFIELD_SETUP(igShortArrayMetaField)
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
