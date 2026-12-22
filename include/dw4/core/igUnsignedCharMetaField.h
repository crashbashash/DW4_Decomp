#ifndef DW4_IGUNSIGNEDCHARMETAFIELD_H
#define DW4_IGUNSIGNEDCHARMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igUnsignedCharMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedCharMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
