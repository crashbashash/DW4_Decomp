#ifndef DW4_IGMETAOBJECTLIST_H
#define DW4_IGMETAOBJECTLIST_H

/* igMetaObjectList: the list class's registration. */
struct igMetaObject;

#ifdef __cplusplus
#include "dw4/support/reflected.h"

/* igMetaObject is not a converted class: its meta object is the C datum, so the list's element meta is
 * spelled out here instead of through `igMetaObject::getClassMeta()`. */
extern "C" struct igMetaObject *g_igMetaObject_metaObject;
namespace Gap {
namespace Core {
template <> inline igMetaObject *igTObjectList< ::igMetaObject>::getElementMeta() const {
    return g_igMetaObject_metaObject;
}
}
}

extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif
