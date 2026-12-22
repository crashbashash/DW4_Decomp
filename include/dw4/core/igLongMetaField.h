#ifndef DW4_IGLONGMETAFIELD_H
#define DW4_IGLONGMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igLongMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

extern struct igMetaObject *g_igLongMetaField_metaObject;
struct igMetaField *igLongMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
