#include "src/engine/core/igMemoryMapItem.h"

namespace Gap {
namespace Core {
extern void *igSystemMallocTriggerAddress;

igSystemMemory *igSystemMemoryManager;

igSystemMemory::igSystemMemory() {}

igSystemMemory::~igSystemMemory() {}

igSystemMemoryArenaState *igSystemMemory::_arenaManagers[kIGSystemMemoryArenaCount];

void igSystemMemory::systemMemoryClean() {
    for (unsigned int i = 0; i < kIGSystemMemoryArenaCount; i++) {
        igSystemMemoryArenaState **slot = &_arenaManagers[i];
        igSystemMemoryArenaState *arena = *slot;
        if (arena != 0) {
            localFree(arena);
            *slot = 0;
        }
    }
}

void *igSystemMemory::systemMalloc(unsigned int size) {
    void *block = ::malloc(size);
    if (block == igSystemMallocTriggerAddress) {
        IG_PRINTF(("igSystemMallocTriggerAddress 0x%08x hit.\n", igSystemMallocTriggerAddress));
    }
    return block;
}

void *igSystemMemory::systemMemalign(unsigned int size, unsigned int align) {
    void *block = ::malloc(size);
    if (block == igSystemMallocTriggerAddress) {
        IG_PRINTF(("igSystemMallocTriggerAddress 0x%08x hit.\n", igSystemMallocTriggerAddress));
    }
    return block;
}

void *igSystemMemory::systemCalloc(unsigned int elementCount, unsigned int elementSize) {
    return ::calloc(elementCount, elementSize);
}

void *igSystemMemory::systemRealloc(void *ptr, unsigned int newSize) {
    return ::realloc(ptr, newSize);
}

char *igSystemMemory::systemStrdup(const char *str) {
    if (str == 0) {
        str = "";
    }
    char *copy = (char *)systemMalloc(strlen(str) + 1);
    if (copy != 0) {
        strcpy(copy, str);
    }
    return copy;
}

void igSystemMemory::systemFree(void *mem) {
    ::free(mem);
}

void *igSystemMemory::systemMallocPage(unsigned int size) {
    return systemAllocate(0, size);
}

void igSystemMemory::systemFreePage(void *mem, unsigned int size) {
    igResult result = systemDeallocate(mem, size);
}

void *igSystemMemory::systemReallocPage(void *ptr, unsigned int newSize, unsigned int oldSize) {
    if (newSize < oldSize) {
        igResult freeResult = systemDeallocate((char *)ptr + newSize, oldSize - newSize);
        return ptr;
    }
    if (systemAllocate((char *)ptr + oldSize, newSize - oldSize) != kIGSystemMemoryFailure) {
        return ptr;
    }
    void *moved = systemAllocate(0, newSize);
    if (moved == kIGSystemMemoryFailure) {
        return 0;
    }
    memcpy(moved, ptr, oldSize);
    igResult releaseResult = systemDeallocate(ptr, oldSize);
    return moved;
}

void *igSystemMemory::systemMallocPhysical(unsigned int size) {
    return systemMallocPage(size);
}

void igSystemMemory::systemFreePhysical(void *mem, unsigned int size) {
    systemFreePage(mem, size);
}

void *igSystemMemory::systemReallocPhysical(void *ptr, unsigned int newSize, unsigned int oldSize) {
    return systemReallocPage(ptr, newSize, oldSize);
}

/* sbrk over the page states. */
void *igSystemMemory::systemMemory(int size) {
    if (size > 0) {
        void *address = systemAllocate(getSystemTop(), size);
        if (address == kIGSystemMemoryFailure) {
            address = systemAllocate(0, size);
        }
        return address;
    } else if (size < 0) {
        char *top = (char *)getSystemTop();
        systemDeallocate(top + size, -size);
        return getSystemTop();
    } else {
        return getSystemTop();
    }
}

/* Takes `size` bytes at `address`, or anywhere when it is null: from the pages known to be free, else by raising the
 * top of the heap. */
void *igSystemMemory::systemAllocate(void *address, unsigned int size) {
    char *block = (char *)kIGSystemMemoryFailure;
    if (address == 0) {
        void *fit = findFit(size);
        block = (char *)fit;
        if (fit == kIGSystemMemoryFailure) block = (char *)adjustHeap(size);
    } else if (checkFree(address, size)) {
        block = (char *)address;
    } else {
        char *top = (char *)getSystemTop();
        if (top == address) {
            block = (char *)adjustHeap(size);
            if (block != address) {
                if (block != kIGSystemMemoryFailure) {
                    adjustHeap(-size);
                    block = (char *)kIGSystemMemoryFailure;
                }
            }
        } else {
            char *end = (char *)address + size;
            if (address <= top && top < end && checkFree(address, top - (char *)address)) {
                int missing = end - top;
                block = (char *)adjustHeap(missing);
                if (block != address && block != kIGSystemMemoryFailure) {
                    adjustHeap(-missing);
                    block = (char *)kIGSystemMemoryFailure;
                }
            }
        }
    }
    if (block != kIGSystemMemoryFailure) {
        igResult committed = commit(block, size, true);
        igResult marked = setSystemMemoryInfo(kIGSystemMemoryArenaStateBlockAccessible | kIGSystemMemoryArenaStateBlockInUse, block, size);
    }
    return block;
}

igResult igSystemMemory::systemDeallocate(void *address, unsigned int size) {
    void *top = getSystemTop();
    if (top == (char *)address + size) {
        void *start = adjustHeap(-size);
        if (start != kIGSystemMemoryFailure) {
            setSystemMemoryInfo(0, start, size);
            return g_resultSuccess;
        }
    } else {
        return release(address, size);
    }
    return g_resultFailure;
}

void *igSystemMemory::getSystemTop() {
    void *top = adjustHeap(0);
    if (top == 0) {
        top = kIGSystemMemoryFailure;
    }
    return top;
}

void *igSystemMemory::_lowestAddress = kIGSystemMemoryFailure;

void *igSystemMemory::getSystemBase() {
    void *base = _lowestAddress;
    if (base == kIGSystemMemoryFailure) {
        base = 0;
    }
    return base;
}

int igSystemMemory::getPageSize() {
    return kIGSystemMemoryPageSize;
}

/* The unit the system reserves addresses in, 64 KB unless a platform says otherwise. Nothing in the game calls it. */
int igSystemMemory::getRegionSize() {
    return 0x10000;
}

void *igSystemMemory::getLowestAddress() {
    return _lowestAddress;
}

void *igSystemMemory::_highestAddress;
/* A block at this address is reported when it is handed out. */
void *igSystemMallocTriggerAddress;

void *igSystemMemory::getHighestAddress() {
    return _highestAddress;
}

void igSystemMemory::getSystemMemoryStatistics(igSystemMemoryStatistics &statistics) {
    unsigned int counts[1 << kIGSystemMemoryArenaStateBitCount];
    unsigned int i;
    void *top = getSystemTop();
    if (top == kIGSystemMemoryFailure) {
        top = _highestAddress;
    }
    memset(counts, 0, sizeof(counts));
    for (i = 0; i < kIGSystemMemoryArenaCount; i++) {
        igSystemMemoryArenaState *arena = _arenaManagers[i];
        if (arena != 0) {
            arena->getStateCounts(counts);
        }
    }
    memset(&statistics, 0xFF, sizeof(statistics));
    statistics.totalSystemMemorySize = -1;
    statistics.allocationSpan = (char *)top - (char *)_lowestAddress;
    statistics.maximumSpan = (char *)_highestAddress - (char *)_lowestAddress;
    statistics.allocatedAndInUse = counts[kIGSystemMemoryArenaStateBlockAccessible | kIGSystemMemoryArenaStateBlockInUse] * kIGSystemMemoryPageSize;
    statistics.allocatedAndAvailable = counts[kIGSystemMemoryArenaStateBlockAccessible] * kIGSystemMemoryPageSize;
    statistics.freeFromTop = -1;
}

unsigned int igSystemMemory::getSystemMallocOverhead(void *mem) {
    return 0;
}

igResult igSystemMemory::setSystemMemoryInfo(unsigned int state, void *address, unsigned int size) {
    unsigned int start = (unsigned int)address;
    unsigned int end = start + size;
    unsigned int firstArena = start / kIGSystemMemoryArenaByteCount;
    unsigned int lastArena = end / kIGSystemMemoryArenaByteCount;
    unsigned int firstPage = start % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    unsigned int lastPage = end % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    for (unsigned int i = firstArena; i <= lastArena; i++) {
        igSystemMemoryArenaState **slot = &_arenaManagers[i];
        igSystemMemoryArenaState *arena = *slot;
        unsigned int from, to;
        if (arena == 0) {
            arena = (igSystemMemoryArenaState *)localAlloc(sizeof(igSystemMemoryArenaState));
            memset(arena, 0, sizeof(igSystemMemoryArenaState));
            *slot = arena;
        }
        from = firstArena < i ? 0 : firstPage;
        to = i < lastArena ? kIGSystemMemoryArenaPageCount : lastPage;
        arena->setBlockRangeState(from, to - from, state);
    }
    if (start < (unsigned int)_lowestAddress) _lowestAddress = address;
    if ((unsigned int)_highestAddress < end) _highestAddress = (void *)end;
    return g_resultSuccess;
}

bool igSystemMemory::checkFree(void *address, unsigned int size) {
    unsigned int end, firstArena, lastArena, i, from, to, run, firstPage, lastPage;
    end = (unsigned int)address + size;
    firstArena = (unsigned int)address / kIGSystemMemoryArenaByteCount;
    lastArena = end / kIGSystemMemoryArenaByteCount;
    firstPage = (unsigned int)address % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    lastPage = end % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    i = firstArena;
    if (size == 0) return false;
    while (i <= lastArena) {
        igSystemMemoryArenaState *arena = _arenaManagers[i];
        if (arena != 0) {
            from = firstPage;
            if (i > firstArena) from = 0;
            to = lastPage;
            if (i < lastArena) to = kIGSystemMemoryArenaPageCount;
            unsigned int state = arena->getBlockState(from);
            if (state != kIGSystemMemoryArenaStateBlockAccessible) break;
            run = arena->getBlockRunSize(from, size, to - from, state);
            if (run >= size) return true;
            size -= run;
        }
        i++;
    }
    return false;
}

/* The first run of free pages that holds `size` bytes, across arenas. */
void *igSystemMemory::findFit(unsigned int size) {
    unsigned int fit;
    unsigned int pages;
    unsigned int i;
    unsigned int page;
    unsigned int found;
    unsigned int firstArena;
    unsigned int lastArena;
    pages = (size + kIGSystemMemoryPageSize - 1) / kIGSystemMemoryPageSize;
    found = 0;
    fit = (unsigned int)_lowestAddress;
    firstArena = fit / kIGSystemMemoryArenaByteCount;
    i = firstArena;
    lastArena = (unsigned int)_highestAddress / kIGSystemMemoryArenaByteCount;
    while (i <= lastArena) {
        page = 0;
        if (i == firstArena) {
            page = (unsigned int)_lowestAddress % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
        }
        unsigned int base = i * kIGSystemMemoryArenaByteCount;
        unsigned int end;
        if (i == lastArena) {
            end = (unsigned int)_highestAddress % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
        } else {
            end = kIGSystemMemoryArenaPageCount;
        }
        igSystemMemoryArenaState *arena = _arenaManagers[i];
        if (arena != 0) {
            while (page < end) {
                unsigned int state = arena->getBlockState(page);
                unsigned int run;
                if (state == kIGSystemMemoryArenaStateBlockAccessible) {
                    run = arena->getBlockRunSize(page, pages, state, kIGSystemMemoryArenaStateBitMask);
                    if (found == 0) {
                        fit = base + page * kIGSystemMemoryPageSize;
                    }
                    found += run;
                    if (found >= pages) {
                        return (void *)fit;
                    }
                } else {
                    run = arena->getBlockRunSize(page, kIGSystemMemoryArenaPageCount, state, kIGSystemMemoryArenaStateBitMask);
                    found = 0;
                }
                page += run;
            }
        }
        i++;
    }
    return kIGSystemMemoryFailure;
}

void *igSystemMemory::mapMemory(void *ptr, int size, int prot, int type, int handle, int arg) {
    return kIGSystemMemoryFailure;
}

int igSystemMemory::unmapMemory(void *ptr, int size) {
    return -1;
}

void igSystemMemory::getInfo(unsigned int *free, unsigned int *reserved, unsigned int *committed) {
    *free = -1;
    *reserved = -1;
    *committed = -1;
}

int igSystemMemory::getCPUInfo(int whole, unsigned int *kernel, unsigned int *user) {
    *kernel = -1;
    *user = -1;
    return 1;
}

/* The pages dump and dumpBlock print on a line, and the address before them. */
enum { kDumpColumns = 64, kDumpAddressLength = 11 };

/* Prints a digit for the state of every page. */
void igSystemMemory::dump() {
    char line[256];
    unsigned int i;
    unsigned int page;
    int pos;
    igSystemMemoryArenaState *arena;

    for (i = 0; i < kIGSystemMemoryArenaCount; i++) {
        arena = _arenaManagers[i];
        if (arena != 0) {
            pos = 0;
            for (page = 0; page < kIGSystemMemoryArenaPageCount; page++) {
                int column = page % kDumpColumns;
                if (column == 0) {
                    sprintf(line, "%08x:  ", i * kIGSystemMemoryArenaByteCount + page * kIGSystemMemoryPageSize);
                    pos = kDumpAddressLength;
                }
                line[pos] = (char)(arena->getBlockState(page) + '0');
                pos += 1;
                if (column == kDumpColumns - 1) {
                    strcpy(line + pos, "\n");
                    IG_PRINTF((line));
                    pos = 0;
                }
            }
        } else {
            IG_PRINTF(("%08x:  (null)\n", i * kIGSystemMemoryArenaByteCount));
        }
    }
    dumpStatistics();
}

/* The same for the pages of a block. A bug of the original: the digits are the states of the arena's first pages, not the
 * block's. Another: a last line that is not full is not printed. */
void igSystemMemory::dumpBlock(void *address, unsigned int size) {
    char line[256];
    unsigned int firstPage, lastPage;
    unsigned int current = (unsigned int)address;
    unsigned int firstArena = current / kIGSystemMemoryArenaByteCount;
    unsigned int end = current + size;
    unsigned int lastArena = end / kIGSystemMemoryArenaByteCount;
    unsigned int i = firstArena;
    unsigned int page = 0;
    unsigned int count = 0;
    int pos = 0;
    firstPage = current % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    lastPage = end % kIGSystemMemoryArenaByteCount / kIGSystemMemoryPageSize;
    if (size == 0) return;
    while (i <= lastArena) {
        igSystemMemoryArenaState *arena = _arenaManagers[i];
        if (arena != 0) {
            unsigned int from, to;
            from = firstArena < i ? 0 : firstPage;
            to = i < lastArena ? kIGSystemMemoryArenaPageCount : lastPage;
            for (page = from; page < to; ) {
                arena->getBlockState(page);
                if (count % kDumpColumns == 0) {
                    sprintf(line, "%08x:  ", current);
                    pos = kDumpAddressLength;
                }
                line[pos] = arena->getBlockState(count) + '0';
                pos++;
                if (count % kDumpColumns == kDumpColumns - 1) {
                    strcpy(line + pos, "\n");
                    IG_PRINTF((line));
                    pos = 0;
                }
                page++;
                count++;
                current += kIGSystemMemoryPageSize;
            }
        }
        i++;
    }
    if (count % kDumpColumns == 0) {
        strcpy(line + pos, "\n");
        IG_PRINTF((line));
    }
}

void igSystemMemory::dumpStatistics() {
    igSystemMemoryStatistics stats;
    getSystemMemoryStatistics(stats);
    IG_PRINTF(("System memory statistics:\n"));
    IG_PRINTF(("    totalSystemMemorySize     %d (0x%x)\n", stats.totalSystemMemorySize, stats.totalSystemMemorySize));
    IG_PRINTF(("    allocationSpan            %d (0x%x)\n", stats.allocationSpan, stats.allocationSpan));
    IG_PRINTF(("    maximumSpan               %d (0x%x)\n", stats.maximumSpan, stats.maximumSpan));
    IG_PRINTF(("    allocatedAndInUse         %d (0x%x)\n", stats.allocatedAndInUse, stats.allocatedAndInUse));
    IG_PRINTF(("    allocatedAndAvailable     %d (0x%x)\n", stats.allocatedAndAvailable, stats.allocatedAndAvailable));
    IG_PRINTF(("    freeFromTop               %d (0x%x)\n", stats.freeFromTop, stats.freeFromTop));
    IG_PRINTF(("    codeStart                 %d (0x%x)\n", stats.codeStart, stats.codeStart));
    IG_PRINTF(("    codeSize                  %d (0x%x)\n", stats.codeSize, stats.codeSize));
    IG_PRINTF(("    dataStart                 %d (0x%x)\n", stats.dataStart, stats.dataStart));
    IG_PRINTF(("    dataSize                  %d (0x%x)\n", stats.dataSize, stats.dataSize));
    IG_PRINTF(("    initializedStart          %d (0x%x)\n", stats.initializedStart, stats.initializedStart));
    IG_PRINTF(("    initializedSize           %d (0x%x)\n", stats.initializedSize, stats.initializedSize));
    IG_PRINTF(("    uninitializedStart        %d (0x%x)\n", stats.uninitializedStart, stats.uninitializedStart));
    IG_PRINTF(("    uninitializedSize         %d (0x%x)\n", stats.uninitializedSize, stats.uninitializedSize));
    IG_PRINTF(("    stackStart                %d (0x%x)\n", stats.stackStart, stats.stackStart));
    IG_PRINTF(("    stackSize                 %d (0x%x)\n", stats.stackSize, stats.stackSize));
    IG_PRINTF(("    fastStart                 %d (0x%x)\n", stats.fastStart, stats.fastStart));
    IG_PRINTF(("    fastSize                  %d (0x%x)\n", stats.fastSize, stats.fastSize));
    IG_PRINTF(("    virtualStart              %d (0x%x)\n", stats.virtualStart, stats.virtualStart));
    IG_PRINTF(("    virtualSize               %d (0x%x)\n", stats.virtualSize, stats.virtualSize));
    IG_PRINTF(("    heapTop                   %d (0x%x)\n", stats.heapTop, stats.heapTop));
}

igMemoryMapItem::igMemoryMapItem() {
    memset(this, 0, sizeof(igMemoryMapItem));
}

igMemoryMapItem::~igMemoryMapItem() {}

void igMemoryMapItem::setAnnotation(const char *value) {
    strncpy(_annotation, value, sizeof(_annotation) - 1);
    _annotation[sizeof(_annotation) - 1] = 0;
}

void igMemoryMapItem::setPoolName(const char *value) {
    strncpy(_poolName, value, sizeof(_poolName) - 1);
    _poolName[sizeof(_poolName) - 1] = 0;
}

void *igMemoryMapItem::operator new(unsigned int size) {
    return igGetMemoryPool(kIGMemoryPoolHandleNonTracked)->malloc(size);
}

void igMemoryMapItem::operator delete(void *p) {
    igGetMemoryPool(kIGMemoryPoolHandleNonTracked)->free(p);
}

int igMemoryMapItemCompareFunction(const void *argument1, const void *argument2) {
    return (*(igMemoryMapItem *const *)argument1)->_start - (*(igMemoryMapItem *const *)argument2)->_start;
}

/* Prints the regions the four loaders list, by address, and writes them to an event tracker's file when one is named. */
void igSystemMemory::dumpMemoryMap(const char *label, const char *eventTrackerFileName, bool platformMap, bool sectionMap,
                                   bool systemMap, bool poolMap) {
    igSystemMemoryStatistics stats;
    int i;
    if (label == 0) {
        label = "Memory Map";
    }
    IG_PRINTF(("%s:\n\n", label));
    getSystemMemoryStatistics(stats);
    igSmartPointer<igPointerList> memoryMap = igPointerList::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleNonTracked));
    memoryMap->setCapacity(1024);
    if (platformMap) {
        loadPlatformMemoryMap(memoryMap);
    }
    if (sectionMap) {
        loadSectionMemoryMap(memoryMap);
    }
    if (systemMap) {
        loadSystemMemoryMap(memoryMap);
    }
    if (poolMap) {
        loadPoolMemoryMap(memoryMap);
    }
    int count = memoryMap->_count;
    if (eventTrackerFileName != 0 && count != 0) {
        igSmartPointer<igEventTracker> tracker = igEventTracker::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleNonTracked));
        tracker->setCapacity(memoryMap->_count);
        tracker->setColorItems(true);
        tracker->setMemoryFieldFilterFlags(~igEventTracker::kHasCallStackOffset);
        tracker->activate();
        for (i = 0; i < count; i++) {
            igMemoryMapItem *item = (igMemoryMapItem *)memoryMap->get(i);
            igEventData eventData(igEventTracker::kMemoryAllocation, (igMemory *)item->_start, item->_size, 0,
                                  0, 0, 0, item->_annotation, 0, 0, item->_poolName);
            tracker->recordEvent(&eventData, 0);
        }
        tracker->writeToFile(eventTrackerFileName);
        tracker->deactivate();
    }
    IG_PRINTF(("    %10s %10s %10s %-14s %s \n\n", "Start", "End", "Size", "Pool Name", "Annotation"));
    for (i = 0; i < count; i++) {
        igMemoryMapItem *item = (igMemoryMapItem *)memoryMap->get(i);
        IG_PRINTF(("    0x%08x 0x%08x 0x%08x %-14s %s\n", item->_start, item->_start + item->_size, item->_size, item->_poolName, item->_annotation));
        delete item;
    }
    IG_PRINTF(("\n"));
}

void igSystemMemory::loadPlatformMemoryMap(igPointerList *memoryMap) {}

/* Adds a section of the program to the map, unless its start is -1, which the platform does not know.
 * matching construct: `item` is the caller's, one for all sections, and is set through `created`. */
static inline void addSection(igPointerList *memoryMap, igMemoryMapItem *&item, const unsigned int &start,
                              const unsigned int &size, const char *annotation) {
    if (start != -1) {
        igMemoryMapItem *created = new igMemoryMapItem;
        item = created;
        created->_start = start;
        item->_size = size;
        addItem(memoryMap, item, annotation, "Program");
    }
}

void igSystemMemory::loadSectionMemoryMap(igPointerList *memoryMap) {
    igMemoryMapItem *item;
    igSystemMemoryStatistics stats;
    getSystemMemoryStatistics(stats);
    addSection(memoryMap, item, stats.codeStart, stats.codeSize, "Section Code");
    addSection(memoryMap, item, stats.dataStart, stats.dataSize, "Section Data");
    addSection(memoryMap, item, stats.initializedStart, stats.initializedSize, "Section Initialized Data");
    addSection(memoryMap, item, stats.uninitializedStart, stats.uninitializedSize, "Section Uninitialized Data");
    addSection(memoryMap, item, stats.stackStart, stats.stackSize, "Section Stack Data");
}

/* Adds the system's heap to the map: in every arena each run of pages with the same state, then what is left above the
 * heap's top. */
void igSystemMemory::loadSystemMemoryMap(igPointerList *memoryMap) {
    igMemoryMapItem *item;
    igSystemMemoryStatistics stats;
    unsigned int i;
    unsigned int page;
    int state;
    int run;
    getSystemMemoryStatistics(stats);
    for (i = 0; i < kIGSystemMemoryArenaCount; i++) {
        igSystemMemoryArenaState *arena = _arenaManagers[i];
        if (arena != 0) for (page = 0; page < kIGSystemMemoryArenaPageCount; page += run) { /* a run of pages */
            state = arena->getBlockState(page);
            run = arena->getBlockRunSize(page, kIGSystemMemoryArenaPageCount - page, state, kIGSystemMemoryArenaStateBitMask);
            igMemoryMapItem *created = new igMemoryMapItem;
            item = created;
            created->_start = i * kIGSystemMemoryArenaByteCount + page * kIGSystemMemoryPageSize;
            item->_size = run * kIGSystemMemoryPageSize;
            switch (state) {
            case 0:
                item->setAnnotation("Heap Unknown");
                item->setPoolName("SystemHeap");
                break;
            case kIGSystemMemoryArenaStateBlockAccessible:
                item->setAnnotation("Heap Free");
                item->setPoolName("SystemHeap");
                break;
            case kIGSystemMemoryArenaStateBlockInUse:
                item->setAnnotation("Heap Blocked");
                item->setPoolName("SystemHeap");
                break;
            case kIGSystemMemoryArenaStateBlockAccessible | kIGSystemMemoryArenaStateBlockInUse:
                item->setAnnotation("Heap Allocated");
                item->setPoolName("SystemHeap");
                break;
            }
            memoryMap->sortedAdd(item, igMemoryMapItemCompareFunction);
        }
    }
    if (stats.heapTop != -1 && stats.freeFromTop != -1) {
        igMemoryMapItem *created = new igMemoryMapItem;
        item = created;
        created->_start = stats.heapTop;
        item->_size = stats.freeFromTop;
        addItem(memoryMap, item, "Heap Free from top", "SystemHeap");
    }
}

void igSystemMemory::loadPoolMemoryMap(igPointerList *memoryMap) {
    igMemoryPool::loadAllPoolMemoryMap(memoryMap);
}

void *igSystemMemory::adjustHeap(int size) {
    return kIGSystemMemoryFailure;
}

igResult igSystemMemory::release(void *address, int size) {
    igResult marked = setSystemMemoryInfo(kIGSystemMemoryArenaStateBlockAccessible, address, size);
    igResult committed = commit(address, size, false);
    return g_resultSuccess;
}

void *igSystemMemory::localAlloc(int size) {
    return systemMalloc(size);
}

void igSystemMemory::localFree(void *address) {
    systemFree(address);
}

igResult igSystemMemory::commit(void *address, int size, bool doCommit) {
    return g_resultSuccess;
}

unsigned int igSystemMemoryArenaState::getBlockState(unsigned int offset) {
    return (_bits[offset / kIGSystemMemoryFlagsPerDWord] >> (offset % kIGSystemMemoryFlagsPerDWord * kIGSystemMemoryArenaStateBitCount)) & kIGSystemMemoryArenaStateBitMask;
}

void igSystemMemoryArenaState::setBlockState(unsigned int offset, unsigned int state) {
    int shift = offset % kIGSystemMemoryFlagsPerDWord * kIGSystemMemoryArenaStateBitCount;
    unsigned int *word = &_bits[offset / kIGSystemMemoryFlagsPerDWord];
    *word = (~(kIGSystemMemoryArenaStateBitMask << shift) & *word) | (state << shift);
}

void igSystemMemoryArenaState::setBlockRangeState(unsigned int offset, unsigned int count, unsigned int state) {
    while (count-- != 0) {
        setBlockState(offset, state);
        offset++;
    }
}

/* How many pages from `offset` on have `state` in the bits of `mask`, up to `maxSize`. */
unsigned int igSystemMemoryArenaState::getBlockRunSize(unsigned int offset, unsigned int maxSize, unsigned int state, unsigned int mask) {
    unsigned int count = 0;
    for (; offset < kIGSystemMemoryArenaPageCount; offset++) {
        if (maxSize-- == 0) return count;
        if (state != (mask & getBlockState(offset))) return count;
        count++;
    }
    return count;
}

void igSystemMemoryArenaState::getStateCounts(unsigned int counts[1 << kIGSystemMemoryArenaStateBitCount]) {
    for (int offset = 0; offset < kIGSystemMemoryArenaPageCount; offset++) {
        counts[getBlockState(offset)]++;
    }
}

void igSystemMemoryStartup() {
    if (igSystemMemoryManager == 0) {
        igSystemMemory::startUp();
    }
}

void igSystemMemoryShutdown() {
    if (igSystemMemoryManager != 0) {
        igSystemMemory::shutDown();
    }
}
}
}
