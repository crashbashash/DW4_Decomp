#ifndef DW4_ATTRS_IGMODELVIEWMATRIXATTR_H
#define DW4_ATTRS_IGMODELVIEWMATRIXATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Attrs {
/* 76 bytes */
class igModelViewMatrixAttr : public igVisualAttribute {
public:
    igMatrix44f _m;                                /* +12 */
    IG_OBJECT_DEFINE(igModelViewMatrixAttr)
private:
    static igMetaField *k_m;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMatrix(const igMatrix44f &matrix);
    inline igMatrix44f *getMatrix() { return &_m; }
    virtual void synchronizeDefault(igVisualContext *vc);
    static void userRegister();
    static void userUnregister();
    static igModelViewMatrixAttr *getIdentityAttr();
private:
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

#endif
