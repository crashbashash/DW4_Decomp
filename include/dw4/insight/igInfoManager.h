#ifndef DW4_IGINFOMANAGER_H
#define DW4_IGINFOMANAGER_H

#include "dw4/support/gap_classes.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_igInfoManager_vtable[4];

/* The destructor: releases the name, and frees the object when `flags` is positive. */
void *igInfoManager_Destroy(igInfoManager *manager, short flags);

#ifdef __cplusplus
}
#endif

#endif
