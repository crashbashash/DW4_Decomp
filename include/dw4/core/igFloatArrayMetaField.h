#ifndef DW4_CORE_IGFLOATARRAYMETAFIELD_H
#define DW4_CORE_IGFLOATARRAYMETAFIELD_H

#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igFloatArrayMetaField : public igFloatMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igFloatArrayMetaField)
    IG_METAFIELD_SETUP(igFloatArrayMetaField)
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
