#ifndef DW4_IGINTARRAYMETAFIELD_H
#define DW4_IGINTARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igIntArrayMetaField: the metafield class's factory and default setter. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igIntArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
