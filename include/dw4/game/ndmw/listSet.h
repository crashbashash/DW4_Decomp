#ifndef DW4_GAME_NDMW_LISTSET_H
#define DW4_GAME_NDMW_LISTSET_H

/* The list's inline `set`: stores `value` at `index` when the index is inside the list. The value is
   a `const T &`, so a constant argument (0, false, 0.0f) becomes an unnamed `.data`/`.sdata` temporary
   (the retail zero data) instead of a named global. `List` is any list class with `_count` and `_data`. */
template <class List, class T> static inline void ListSet(List *list, int index, const T &value) {
    if (list->_count != 0 && index >= 0 && index < list->_count) ((T *)list->_data)[index] = value;
}

#endif
