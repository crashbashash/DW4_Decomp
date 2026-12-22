#ifndef DW4_IGMEMORYMAPITEM_H
#define DW4_IGMEMORYMAPITEM_H

#include "dw4/core/igSystemMemory.h"

namespace Gap {
namespace Core {

/* A region for the memory map; addItem says what it holds and enters it, in address order. */
static inline void newItem(igMemoryMapItem *&item, unsigned int start, unsigned int size) {
    igMemoryMapItem *created = new igMemoryMapItem;
    item = created;
    created->_start = start;
    item->_size = size;
}

static inline void addItem(igPointerList *memoryMap, igMemoryMapItem *&item, const char *annotation, const char *poolName) {
    item->setAnnotation(annotation);
    item->setPoolName(poolName);
    memoryMap->sortedAdd(item, igMemoryMapItemCompareFunction);
}
}
}

#endif
