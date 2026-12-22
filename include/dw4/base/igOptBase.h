#ifndef DW4_IGOPTBASE_H
#define DW4_IGOPTBASE_H

struct CallbackArray;
struct igOptBase;

#ifdef __cplusplus
extern "C" {
#endif
/* igOptBase's destructor: releases the configuration and the registry, then frees the object when deleteFlag > 0. */
void *igOptBase_Destruct(struct igOptBase *self, short deleteFlag);

#ifdef __cplusplus
}
#endif

#endif
