#ifndef DW4_IGOBJECT_H
#define DW4_IGOBJECT_H

#include "dw4/support/gap_classes.h"

/* igObject services. igObject_InitHeader is Gap::Core::igObject's constructor under its retail name: it writes
 * an object's igObject header (vtable and a reference count of 1), and a class not converted yet
 * calls it by that name for the stack probe its GetVTable runs. The slot defaults declared here by their retail
 * names are Gap::Core::igObject's virtual functions, called directly (never through the vtable) by the
 * overrides of classes not yet converted. The storage calls allocate from and free to the pool the object came
 * from. */
/* igObject::traverseFields' callback: (object, field or 0 for the object itself, the walk's data); a 1 for the object
 * ends the walk, a 1 for a field skips that field's elements. */
#ifdef __cplusplus
namespace Gap {
namespace Core {
typedef int (*igVisitMetaFieldFuncRef)(igObject *obj, igMetaField *mf, void *travData);
}
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct igObject *igObject_InitHeader(struct igObject *p);
void igObject_Destroy(struct igObject *object);
/* Class-membership test: 1 when `kind` is the object's own class or one of its ancestors, else 0. */

/* igObject's virtual-slot defaults, which derived classes' vtables share. */



#ifdef __cplusplus
}
#endif

#endif
