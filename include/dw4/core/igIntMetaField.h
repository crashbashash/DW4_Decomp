#ifndef DW4_IGINTMETAFIELD_H
#define DW4_IGINTMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igIntMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igIntMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
