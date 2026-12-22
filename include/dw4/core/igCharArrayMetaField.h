#ifndef DW4_IGCHARARRAYMETAFIELD_H
#define DW4_IGCHARARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif
struct igMetaField *igCharArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
