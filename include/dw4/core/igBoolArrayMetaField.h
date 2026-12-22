#ifndef DW4_IGBOOLARRAYMETAFIELD_H
#define DW4_IGBOOLARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igBoolArrayMetaField: the metafield class's factory and default setter. */
struct igBoolArrayMetaField;
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igBoolArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
