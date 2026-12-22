#ifndef DW4_CORE_IGDATALISTS_H
#define DW4_CORE_IGDATALISTS_H

#include "dw4/support/gap_classes.h"
#include "dw4/core/igTDataList.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Removes the word-sized element at `index`, moving the later ones down. */
void List_RemoveWordAt(igDataList *list, int index);
void List_InsertWords(igDataList *list, int index, int count, const void *src);
/* Where `*key` is in a sorted list, or where it would go. */
extern igMetaObject *g_igDataList_metaObject;

#ifdef __cplusplus
}

/* Inserts word at index of list, which takes its own reference (HeldWord, igSmartPointer.h). */
template <class Word> static inline void insertHeld(void *list, int index, const Word &word) {
    word.retain();
    List_InsertWords((igDataList *)list, index, 1, &word);
}
#endif

#endif
