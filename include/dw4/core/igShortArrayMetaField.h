#ifndef DW4_IGSHORTARRAYMETAFIELD_H
#define DW4_IGSHORTARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igShortArrayMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igShortArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
