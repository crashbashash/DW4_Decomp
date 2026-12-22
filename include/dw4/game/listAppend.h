#ifndef DW4_GAME_LISTAPPEND_H
#define DW4_GAME_LISTAPPEND_H
#include "dw4/core/igTDataList.h"

/* igTDataList::append for the game's lists of bytes, longs, vectors and matrices: there retail adds to the count it
 * already read, where the lists of words read the count again. The engine's lists read it again for every element type.
 * None of fourteen spellings of append gave both; `_count++`, the kit's, gives this one. */
template <class List, class T> static inline void appendTo(List *list, const T &item) {
    const int count = list->_count;
    if (count < list->_capacity) {
        list->_count = count + 1;
    } else {
        list->resizeAndSetCount(count + 1, sizeof(T));
    }
    ((T *)list->_data)[count] = item;
}

#endif
