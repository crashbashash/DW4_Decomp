#ifndef DW4_CORE_IGENUMARRAYMETAFIELD_H
#define DW4_CORE_IGENUMARRAYMETAFIELD_H

#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 60 bytes */
class igEnumArrayMetaField : public igEnumMetaField {
public:
    int _num;                                      /* +56 */
    IG_OBJECT_DEFINE(igEnumArrayMetaField)
    IG_METAFIELD_SETUP(igEnumArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    void setDefault(int val);
};
}
}

#endif
