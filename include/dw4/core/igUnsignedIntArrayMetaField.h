#ifndef DW4_IGUNSIGNEDINTARRAYMETAFIELD_H
#define DW4_IGUNSIGNEDINTARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedIntArrayMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedIntArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
