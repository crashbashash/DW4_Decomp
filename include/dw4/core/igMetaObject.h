#ifndef DW4_IGMETAOBJECT_H
#define DW4_IGMETAOBJECT_H

#include "dw4/core/igArkCore.h"

namespace Gap {
namespace Core {

/* Runs a class's arkRegisterInternal and then the functions it leaves. */
void igArkRegister(__internalFunctionList *(*registerFunc)());

/* Registers a class: its parent first, then its metaobject with name, size, vtable and fields. Returns the functions to run
 * once the whole chain of registrations is through, ending with `defFuncs` and, the first time, `userFunc`. */
__internalFunctionList *igArkRegister(bool abstract, igMetaObject **metaObjectPtr,
    __internalFunctionList *(*parentRegisterFunc)(), igMetaObject *(*parentMetaFunc)(), igMetaObject *(*metaFunc)(),
    const char *name, int size, void *(*vtable)(), void (*initializeFunc)(), void (*userFunc)(), igDeferredFunctionPtr *defFuncs);

}
using Core::igArkRegister;
}
using Gap::Core::igArkRegister;

#endif
