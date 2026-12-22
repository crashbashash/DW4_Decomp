#ifndef DW4_CORE_IGCHARARRAYMETAFIELD_H
#define DW4_CORE_IGCHARARRAYMETAFIELD_H

#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igCharArrayMetaField : public igCharMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igCharArrayMetaField)
    IG_METAFIELD_SETUP(igCharArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    void setDefault(unsigned int index, char val);
};
}
}

#endif
