#ifndef DW4_IGCHARMETAFIELD_H
#define DW4_IGCHARMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igCharMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igCharMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
