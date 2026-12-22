#ifndef DW4_CORE_IGDOUBLEARRAYMETAFIELD_H
#define DW4_CORE_IGDOUBLEARRAYMETAFIELD_H

#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igDoubleArrayMetaField : public igDoubleMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igDoubleArrayMetaField)
    IG_METAFIELD_SETUP(igDoubleArrayMetaField)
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
