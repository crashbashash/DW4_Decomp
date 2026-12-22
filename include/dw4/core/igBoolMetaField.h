#ifndef DW4_IGBOOLMETAFIELD_H
#define DW4_IGBOOLMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igBoolMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igBoolMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
