#ifndef DW4_CORE_IGLIBRARY_H
#define DW4_CORE_IGLIBRARY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* A loaded library, by the function that registers its classes. 12 bytes. */
class igLibrary : public igObject {
public:
    igRegisterFunctionPtr _registerFunction;       /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igLibrary)
private:
    static igMetaField *k_registerFunction;
public:
    inline void setRegisterFunction(igRegisterFunction *registerFunctionParam) { _registerFunction = registerFunctionParam; }
    inline igRegisterFunction *getRegisterFunction() const { return _registerFunction; }
};
}
}

#endif
