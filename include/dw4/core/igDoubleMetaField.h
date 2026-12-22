#ifndef DW4_IGDOUBLEMETAFIELD_H
#define DW4_IGDOUBLEMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igDoubleMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

extern struct igMetaObject *g_igDoubleMetaField_metaObject;
struct igMetaField *igDoubleMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
