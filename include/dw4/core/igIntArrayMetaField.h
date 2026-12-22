#ifndef DW4_CORE_IGINTARRAYMETAFIELD_H
#define DW4_CORE_IGINTARRAYMETAFIELD_H

#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igIntArrayMetaField : public igIntMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igIntArrayMetaField)
    IG_METAFIELD_SETUP(igIntArrayMetaField)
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
