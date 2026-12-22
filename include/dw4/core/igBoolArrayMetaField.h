#ifndef DW4_CORE_IGBOOLARRAYMETAFIELD_H
#define DW4_CORE_IGBOOLARRAYMETAFIELD_H

#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igBoolArrayMetaField : public igBoolMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igBoolArrayMetaField)
    IG_METAFIELD_SETUP(igBoolArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    void setDefault(bool val);
};
}
}

#endif
