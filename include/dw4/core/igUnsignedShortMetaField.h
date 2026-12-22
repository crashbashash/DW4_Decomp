#ifndef DW4_IGUNSIGNEDSHORTMETAFIELD_H
#define DW4_IGUNSIGNEDSHORTMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedShortMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedShortMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
