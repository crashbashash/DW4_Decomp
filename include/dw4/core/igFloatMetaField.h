#ifndef DW4_IGFLOATMETAFIELD_H
#define DW4_IGFLOATMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igFloatMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igFloatMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
