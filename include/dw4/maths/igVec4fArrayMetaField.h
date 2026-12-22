#ifndef DW4_MATHS_IGVEC4FARRAYMETAFIELD_H
#define DW4_MATHS_IGVEC4FARRAYMETAFIELD_H

#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/core/igObjectMacros.h"

class igVec4f;

namespace Gap {
namespace Math {
/* 56 bytes */
class igVec4fArrayMetaField : public igVec4fMetaField {
public:
    int _num;                                      /* +52 */
    IG_OBJECT_DEFINE(igVec4fArrayMetaField)
    IG_METAFIELD_SETUP(igVec4fArrayMetaField)
private:
    static igMetaField *k_num;
public:
    inline void setNum(int numParam) { _num = numParam; }
    inline int getNum() const { return _num; }
    virtual unsigned short computeSize();
    virtual void endianSwapMemory(void *mem, int num) const;
    void setDefault(unsigned int index, const igVec4f &val);
};
}
}

#endif
