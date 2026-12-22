#ifndef DW4_CORE_IGLONGARRAYMETAFIELD_H
#define DW4_CORE_IGLONGARRAYMETAFIELD_H

#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igLongArrayMetaField : public igLongMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igLongArrayMetaField)
    IG_METAFIELD_SETUP(igLongArrayMetaField)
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
