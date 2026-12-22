#ifndef DW4_IGUNSIGNEDSHORTARRAYMETAFIELD_H
#define DW4_IGUNSIGNEDSHORTARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedShortArrayMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedShortArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
