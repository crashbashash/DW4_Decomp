/* The players' work records of the start and save screens. */
#ifndef DW4_BENDMWLOADSAVEPLWORK_H
#define DW4_BENDMWLOADSAVEPLWORK_H

#include "dw4/support/reflected.h"

/* Whether every player who has entered is also ready. */
static inline int AllEntriesReady(const beNDMWLoadSavePlWorkList *works) {
    int entryCount = 0;
    int readyCount = 0;
    int index;
    for (index = 0; index < works->getCount(); index++) {
        if (works->get(index)->getIsEntry() == 1) {
            entryCount += 1;
        }
        if (works->get(index)->getIsRdy() == 1) {
            readyCount += 1;
        }
    }
    return entryCount == readyCount;
}

/* Takes the pad away from every player. */
static inline void BlockPads(const beNDMWLoadSavePlWorkList *works) {
    int index;
    for (index = 0; index < works->getCount(); index++) {
        works->get(index)->setIsCtrl(false);
    }
}

#endif
