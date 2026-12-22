#ifndef DW4_IGUNSIGNEDCHARARRAYMETAFIELD_H
#define DW4_IGUNSIGNEDCHARARRAYMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igUnsignedCharArrayMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
