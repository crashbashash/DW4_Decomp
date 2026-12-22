#ifndef DW4_IGSTRINGMETAFIELD_H
#define DW4_IGSTRINGMETAFIELD_H

#include "dw4/core/igMemoryPoolType.h"

/* igStringMetaField: the metafield class's metaobject and descriptor calls. */
struct igMetaField;
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif

int igStrcasecmp(const char *s1, const char *s2);
struct igMetaField *igStringMetaField_Create(igMemoryPoolView *pool);

#ifdef __cplusplus
}
#endif

#endif
