#ifndef DW4_IGDATALISTS_H
#define DW4_IGDATALISTS_H

#include "dw4/core/igTDataList.h"
struct igDataList;
struct igIntList;
struct igStringRefList;
struct igObjectList;
struct igObject;
struct igMetaField;
struct igMetaObject;
struct CallbackArray;

#ifdef __cplusplus
extern "C" {
#endif

struct igIntList *igIntList_Create(int allocator);
struct igStringRefList *igStringRefList_Create(int allocator);
/* Removes the word-sized element at `index`, moving the later ones down. */
void List_RemoveWordAt(struct igDataList *list, int index);
void List_InsertWords(struct igDataList *list, int index, int count, const void *src);
/* Binary searches over a sorted list: the index of the element equal to `*key`, or where it would go. */
int List_BinarySearchWords(struct igDataList *list, const void *key, int (*compare)(const void *, const void *));
int List_BinarySearch(struct igDataList *list, const void *key, int (*compare)(const void *, const void *), int elementSize);
int List_LowerBound(struct igDataList *list, void *key, int (*compare)(int *, void *));
/* Retains `object` (reference count +1) and appends it. */
extern struct igMetaObject *g_igDataList_metaObject;
void List_InsertBytes(struct igDataList *list, int index, int count, const void *src, int stride);
void List_RemoveAt(struct igDataList *l, int i, int sz);
int igDataList_GetCount(struct igDataList *list);
struct igMetaObject *igDataList_GetOrCreateMetaObject(void);

#ifdef __cplusplus
}

/* Inserts word at index of list, which takes its own reference (HeldWord, igSmartPointer.h). */
template <class Word> static inline void insertHeld(void *list, int index, const Word &word) {
    word.retain();
    List_InsertWords((struct igDataList *)list, index, 1, &word);
}
#endif

#endif
