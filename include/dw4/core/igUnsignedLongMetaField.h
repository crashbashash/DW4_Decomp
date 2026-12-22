#ifndef DW4_IGUNSIGNEDLONGMETAFIELD_H
#define DW4_IGUNSIGNEDLONGMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedLongMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedLongMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
