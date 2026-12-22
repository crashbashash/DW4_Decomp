#ifndef DW4_IGMEMORYREFMETAFIELD_H
#define DW4_IGMEMORYREFMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igMemoryRefMetaField: the metafield class's metaobject and descriptor calls. */
struct igMemoryRefMetaField;
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igMemoryRefMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
