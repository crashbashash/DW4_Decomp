#ifndef DW4_IGMETAFIELD_H
#define DW4_IGMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igMetaField, the base of every metafield type: initialising and naming a field, and the registered descriptor list. */
#ifdef __cplusplus
#include "dw4/core/igResult.h"
#endif
struct igMemoryRefMetaField;
struct igMetaField;
struct igMetaObject;
struct __internalObjectList;
struct CallbackArray;
struct igMetaFieldView;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
/* Allocates `count` elements of the memory field for `object` from a pool; elements that are references start zeroed. */
igResult igMetaField_AllocateArray(struct igMemoryRefMetaField *field, void *object, int count, igMemoryPoolView *allocator);
#endif

#ifdef __cplusplus
}
#endif

#endif
