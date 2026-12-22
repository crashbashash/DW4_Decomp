#ifndef DW4_IGSHORTMETAFIELD_H
#define DW4_IGSHORTMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igShortMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igShortMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
