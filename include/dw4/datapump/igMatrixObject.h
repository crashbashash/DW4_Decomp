#ifndef DW4_DATAPUMP_IGMATRIXOBJECT_H
#define DW4_DATAPUMP_IGMATRIXOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Utils {
/* 72 bytes */
class igMatrixObject : public igObject {
public:
    igMatrix44f _m;                                /* +8 */
    IG_OBJECT_DEFINE(igMatrixObject)
private:
    static igMetaField *k_m;
public:
    inline igMatrix44f *getMatrix() { return (igMatrix44f *)((char *)this + k_m->_offset); }
};
}
}

extern "C" {
/* The meta field of igMatrixObject's matrix `_m`; its _offset locates the matrix in an instance. */
extern igMetaField *g_igMatrixObject_mMetaField;

}

#endif
