#ifndef DW4_IGSTRUCTMETAFIELD_H
#define DW4_IGSTRUCTMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igStructMetaField: the metafield class's factory. */
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igStructMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
