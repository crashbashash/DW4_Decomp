#ifndef DW4_IGUNSIGNEDINTMETAFIELD_H
#define DW4_IGUNSIGNEDINTMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedIntMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedIntMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
