#ifndef DW4_IGENUMMETAFIELD_H
#define DW4_IGENUMMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igEnumMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

struct igMetaField *igEnumMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

/* The default arrives by reference, which only C++ can declare. */

#endif
