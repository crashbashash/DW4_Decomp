#include "dw4/runtime/exception.h"
#include "src/engine/core/igMemoryMapItem.h"

/* The linker script's. */
extern "C" char _stack_size[];
extern "C" char __code_start__[];
extern "C" char __code_size__[];
extern "C" char __data_start__[];
extern "C" char __initialized_data_size__[];
extern "C" char __uninitialized_data_start__[];
extern "C" char __uninitialized_data_size__[];
extern "C" char __fast_memory_start__[];
extern "C" char __fast_memory_size__[];
extern "C" char __small_data_start__[];
extern "C" char __small_data_size__[];

Gap::Core::igPsx2SystemMemory g_igPsx2SystemMemory;

namespace Gap {
namespace Core {

igPsx2SystemMemory::igPsx2SystemMemory() {}

igPsx2SystemMemory::~igPsx2SystemMemory() {}

void igSystemMemory::startUp() {
    if (igSystemMemoryManager == 0) {
        igSystemMemoryManager = &g_igPsx2SystemMemory;
    }
}

void igSystemMemory::shutDown() {
    if (igSystemMemoryManager != 0) {
        igSystemMemoryManager->systemMemoryClean();
    }
}

/* The bytes malloc takes for itself for a block; the base class says 0, for not known. Where the 6 comes from is not known, and
 * nothing in the game calls it. */
unsigned int igPsx2SystemMemory::getSystemMallocOverhead(void *mem) {
    return 6;
}

/* The program's sections from the linker's symbols; the stack from the address of a local. */
void igPsx2SystemMemory::getSystemMemoryStatistics(igSystemMemoryStatistics &statistics) {
    unsigned int top;
    unsigned int bottom;
    unsigned int heapTop;
    unsigned int stackSize;
    unsigned int end = (unsigned int)_end;
    unsigned int marker = end;
    stackSize = (unsigned int)_stack_size;
    top = (unsigned int)&marker;
    top -= top % stackSize;
    bottom = top - stackSize;
    heapTop = (unsigned int)getSystemTop();
    if (heapTop == -1) {
        heapTop = (unsigned int)_highestAddress;
    }
    igSystemMemory::getSystemMemoryStatistics(statistics);
    statistics.totalSystemMemorySize = top;
    statistics.freeFromTop = bottom - heapTop;
    statistics.heapTop = heapTop;
    statistics.codeStart = (unsigned int)__code_start__;
    statistics.codeSize = (unsigned int)__code_size__;
    statistics.dataStart = (unsigned int)__data_start__;
    statistics.dataSize = end - (unsigned int)__data_start__;
    statistics.initializedStart = (unsigned int)__data_start__;
    statistics.initializedSize = (unsigned int)__initialized_data_size__;
    statistics.uninitializedStart = (unsigned int)__uninitialized_data_start__;
    statistics.uninitializedSize = (unsigned int)__uninitialized_data_size__;
    statistics.stackStart = top;
    statistics.stackSize = stackSize;
    statistics.fastStart = (unsigned int)__fast_memory_start__;
    statistics.fastSize = (unsigned int)__fast_memory_size__;
    statistics.virtualSize = 0;
}

/* The 32 MB of main RAM and the 16 KB scratchpad at 0x70000000. */
void igPsx2SystemMemory::loadPlatformMemoryMap(igPointerList *memoryMap) {
    igMemoryMapItem *item;
    igSystemMemory::loadPlatformMemoryMap(memoryMap);
    newItem(item, 0, 0x02000000);
    addItem(memoryMap, item, "Memory Main", "Platform");
    newItem(item, (unsigned int)__fast_memory_start__, (unsigned int)__fast_memory_size__);
    addItem(memoryMap, item, "Memory Fast", "Platform");
}

/* The program sections the base class does not know: static constructors, vtables, small data. */
void igPsx2SystemMemory::loadSectionMemoryMap(igPointerList *memoryMap) {
    igSystemMemory::loadSectionMemoryMap(memoryMap);
    igMemoryMapItem *created = new igMemoryMapItem;
    igMemoryMapItem *item = created;
    created->_start = (unsigned int)__ctors_start__;
    char *vtables = (char *)__ctors_end__;
    item->_size = vtables - (char *)__ctors_start__;
    addItem(memoryMap, item, "Section Static Cons", "Program");
    newItem(item, (unsigned int)vtables, (char *)__exception_table_start__ - vtables);
    addItem(memoryMap, item, "Section VTables", "Program");
    newItem(item, (unsigned int)__small_data_start__, (unsigned int)__small_data_size__);
    addItem(memoryMap, item, "Section Small Data", "Program");
}

/* sbrk, its result raised to a page boundary. */
void *igPsx2SystemMemory::adjustHeap(int size) {
    int block = (int)sbrk(size);
    if (block != -1) {
        int low = block & (kIGSystemMemoryPageSize - 1);
        if (low != 0) {
            int pad = kIGSystemMemoryPageSize - low;
            if ((int)sbrk(pad) == -1) {
                return kIGSystemMemoryFailure;
            }
            block += pad;
        }
    }
    return (void *)block;
}
}
}
