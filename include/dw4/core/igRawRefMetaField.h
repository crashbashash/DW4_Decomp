#ifndef DW4_IGRAWREFMETAFIELD_H
#define DW4_IGRAWREFMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igRawRefMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igRawRefMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
