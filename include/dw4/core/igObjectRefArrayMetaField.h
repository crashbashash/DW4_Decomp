#ifndef DW4_IGOBJECTREFARRAYMETAFIELD_H
#define DW4_IGOBJECTREFARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igObjectRefArrayMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igObjectRefArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
