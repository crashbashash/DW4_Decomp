#ifndef DW4_IGOBJECTREFMETAFIELD_H
#define DW4_IGOBJECTREFMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igObjectRefMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igObject;
struct igObjectRefMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

extern struct igMetaObject *g_igObjectRefMetaField_metaObject;
struct igMetaField *igObjectRefMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
