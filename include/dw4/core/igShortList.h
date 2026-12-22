#ifndef DW4_IGSHORTLIST_H
#define DW4_IGSHORTLIST_H

#include "dw4/core/igMemoryPoolType.h"

/* igShortList: the list class's metaobject. */
struct igMetaObject;

#ifdef __cplusplus
extern "C" {
#endif
extern struct igMetaObject *g_igShortList_metaObject;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
template <class T> class igTDataList;
extern "C" igTDataList<short> *igShortList_Create(igMemoryPoolView *pool);
#endif

#endif
