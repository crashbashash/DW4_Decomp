#ifndef DW4_IGMATRIXOBJECT_H
#define DW4_IGMATRIXOBJECT_H

#include "dw4/core/igMemoryPoolType.h"


struct igObject;
struct igMetaField;

#ifdef __cplusplus
extern "C" {
#endif
/* The meta field of igMatrixObject's matrix `_m`; its _offset locates the matrix in an instance. */
extern struct igMetaField *g_igMatrixObject_mMetaField;



#ifdef __cplusplus
}
#endif

#endif
