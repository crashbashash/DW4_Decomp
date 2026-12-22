#ifndef DW4_GAME_NDMW_BENDMWLOADSAVEPLWORKLIST_H
#define DW4_GAME_NDMW_BENDMWLOADSAVEPLWORKLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWLoadSavePlWorkList : public Core::igTObjectList<beNDMWLoadSavePlWork> {
public:
    IG_OBJECT_DEFINE(beNDMWLoadSavePlWorkList)
};
}
}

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
