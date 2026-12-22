#ifndef DW4_IGENUMARRAYMETAFIELD_H
#define DW4_IGENUMARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igEnumArrayMetaField: the metafield class's factory and default setter. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igEnumArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
