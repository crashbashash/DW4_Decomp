#ifndef DW4_IGFLOATARRAYMETAFIELD_H
#define DW4_IGFLOATARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igFloatArrayMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igFloatArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
