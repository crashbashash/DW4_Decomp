namespace Gap {
namespace Core {

igResult igPsx2Semaphore::setInitialResourceCount(unsigned int initCount)
{
    if (_semaID == -1) {
        _initCount = initCount;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

unsigned int igPsx2Semaphore::getInitialResourceCount() const
{
    return _initCount;
}

igResult igPsx2Semaphore::setMaxResourceCount(unsigned int maxCount)
{
    if (_semaID == -1) {
        _maxCount = maxCount;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

unsigned int igPsx2Semaphore::getMaxResourceCount() const
{
    return _maxCount;
}

unsigned int igPsx2Semaphore::getCurrentResourceCount() const
{
    if (_semaID < 0) {
        return _initCount;
    }
    SemaParam status;
    ReferSemaStatus(_semaID, &status);
    return status.currentCount;
}

igResult igPsx2Semaphore::activate()
{
    if (_semaID != -1) {
        return g_resultFailure;
    }
    SemaParam param;
    char *cursor = (char *)&param;
    unsigned int remaining = 0x18;
    if (cursor != 0) {
        do {
            *cursor = 0;
            remaining -= 1;
            cursor += 1;
        } while (remaining != 0);
    }
    param.maxCount = _maxCount;
    param.initCount = _initCount;
    _semaID = CreateSema(&param);
    if (_semaID < 0) {
        _semaID = -1;
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igPsx2Semaphore::deactivate()
{
    int status = _semaID;
    if (status == -1) {
        return g_resultFailure;
    }
    status = DeleteSema(status);
    _semaID = -1;
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}
}
}

/* The EE's interrupt-enable state: Status.IE (bit 0) masked by Status.EIE (bit 16, shifted down onto it).
 * Bit 0 of the result is set while interrupts are enabled, that is, outside an interrupt handler.
 *
 * The statement is `volatile`, as Sony's Status reads are, and names its registers. The compiler skips its
 * peephole pass for the block that holds a `volatile` asm statement, so in both callers the conversion to
 * `bool` keeps both of its `xori 1` and its `andi 0xff`, and the receiver is read through its saved copy
 * (docs/engine/understanding-shapes.md has the compiler's side). */
static inline int interruptEnableStatus(void) {
    int status;
    __asm__ volatile("mfc0 $5, $12\n\tsrl $6, $5, 16\n\tand $5, $5, $6\n\tmove %0, $5" : "=r"(status));
    return status;
}

namespace Gap {
namespace Core {

/* igPsx2Semaphore::signal. A thread signals through the kernel call; an interrupt handler uses the
 * interrupt-safe call, and only while the count is below the maximum. */
/* A thread signals through the kernel call; an interrupt handler uses the interrupt-safe call, and only while the
 * count is below the maximum. */
igResult igPsx2Semaphore::releaseResource()
{
    const igPsx2Semaphore *semaphore = this;  /* matching construct: the later reads go through a const view, which keeps its own register */
    int status = _semaID;
    bool interruptsEnabled = interruptEnableStatus() & 1;
    if (semaphore->_semaID == -1) {
        return g_resultFailure;
    }
    if (interruptsEnabled) {
        status = SignalSema(semaphore->_semaID);
    } else {
        SemaParam counts;
        iReferSemaStatus(semaphore->_semaID, &counts);
        if (counts.currentCount != counts.maxCount) {
            status = iSignalSema(semaphore->_semaID);
        }
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::releaseResourceFromInterrupt()
{
    int semaId = _semaID;
    if (semaId == -1) {
        return g_resultFailure;
    }
    return iSignalSema(semaId) >= 0 ? g_resultSuccess : g_resultFailure;
}

/* igPsx2Semaphore::wait. A thread waits (inside a stopping point, so the thread manager can suspend it)
 * or polls; an interrupt handler polls with the interrupt-safe call, whose result is not kept. */
/* A thread waits (inside a stopping point, so the thread manager can suspend it) or polls; an interrupt handler
 * polls with the interrupt-safe call, whose result is not kept. */
igResult igPsx2Semaphore::obtainResource(bool block)
{
    const igPsx2Semaphore *semaphore = this;  /* matching construct: the const view, as in releaseResource */
    int status = _semaID;
    bool interruptsEnabled = interruptEnableStatus() & 1;
    if (semaphore->_semaID == -1) {
        return g_resultFailure;
    }
    if (interruptsEnabled) {
        if (block) {
            igPsx2ThreadView *thread = g_threadManager->GetCurrentThread();
            igPsx2Thread_EnterStoppingPoint(thread);
            status = WaitSema(semaphore->_semaID);
            igPsx2Thread_LeaveStoppingPoint(thread);
        } else {
            status = PollSema(semaphore->_semaID);
        }
    } else {
        SemaParam counts;
        iReferSemaStatus(semaphore->_semaID, &counts);
        if (counts.currentCount != counts.maxCount) {
            iPollSema(semaphore->_semaID);
        }
    }
    return status >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::obtainResourcePseudoBlocking()
{
    int semaId = _semaID;
    if (semaId == -1) {
        return g_resultFailure;
    }
    return WaitSema(semaId) >= 0 ? g_resultSuccess : g_resultFailure;
}

igResult igPsx2Semaphore::obtainResourceFromInterrupt()
{
    if (_semaID == -1) {
        return g_resultFailure;
    }
    return iPollSema(_semaID) >= 0 ? g_resultSuccess : g_resultFailure;
}
}
}

SystemAllocator::SystemAllocator() {}

void SystemAllocator_Activate(void) {
    if (g_activeSystemAllocator == 0) {
        g_activeSystemAllocator = &g_systemAllocator;
    }
}

void SystemAllocator_Deactivate(void) {
    if (g_activeSystemAllocator != 0) {
        g_activeSystemAllocator->ReleasePageTables();
    }
}

int FUN_0032f370(void) {
    return 6;
}

void SystemAllocator_GetStatistics(SystemAllocator *self, SystemMemoryStatistics *stats) {
    unsigned top;
    unsigned marker;
    unsigned bottom;
    int heapTop;
    unsigned stackSize;
    unsigned end;
    end = (unsigned)_end;
    marker = end;
    stackSize = (unsigned)_stack_size;
    top = (unsigned)&marker;
    top -= top % stackSize;
    bottom = top - stackSize;
    heapTop = self->GetStackSize();
    if (heapTop == -1) {
        heapTop = g_rangeEnd;
    }
    SystemAllocatorBase_GetStatistics(self, (int *)stats);
    stats->totalSystemMemorySize = top;
    stats->freeFromTop = bottom - heapTop;
    stats->heapTop = heapTop;
    stats->codeStart = (int)__code_start__;
    stats->codeSize = (int)((char *)beFont_Prepare + 0x90);
    stats->dataStart = (int)__data_start__;
    stats->dataSize = end - (unsigned)__data_start__;
    stats->initializedStart = (int)__data_start__;
    stats->initializedSize = (int)__initialized_data_size__;
    stats->uninitializedStart = (int)__uninitialized_data_start__;
    stats->uninitializedSize = (int)__uninitialized_data_size__;
    stats->stackStart = top;
    stats->stackSize = stackSize;
    stats->fastStart = (int)__fast_memory_start__;
    stats->fastSize = (int)__fast_memory_size__;
    stats->virtualSize = 0;
}

/* Allocates a zeroed DumpRegion row for [start, start + size) into `row`. */
static inline void newRegion(DumpRegion *&row, unsigned start, unsigned size) {
    DumpRegion *e = DumpRegion_Allocate(sizeof(DumpRegion));
    if (e != 0) e = DumpRegion_Init(e);
    row = e;
    e->start = start;
    row->size = size;
}

/* Labels `row` and inserts it into `regions`, kept sorted by start address. */
static inline void insertRegion(igDataList *regions, DumpRegion *&row, const char *annotation, const char *poolName) {
    DumpRegion_SetAnnotation(row, annotation);
    DumpRegion_SetPoolName(row, poolName);
    List_InsertWords(regions, List_LowerBound(regions, &row, (Cmp)DumpRegion_CompareStart), 1, &row);
}

/* The PS2's fixed memories: the 32 MB of main RAM and the 16 KB scratchpad at 0x70000000. */
void SystemAllocator_CollectHardwareRegions(SystemAllocator *self, igDataList *regions) {
    DumpRegion *row;
    SystemAllocatorBase_CollectHardwareRegions((int)self);
    newRegion(row, 0, 0x02000000);
    insertRegion(regions, row, text_Memory_Main, text_Platform);
    newRegion(row, (unsigned)__fast_memory_start__, (unsigned)__fast_memory_size__);
    insertRegion(regions, row, text_Memory_Fast, text_Platform);
}

/* The program sections the base class does not know: static constructors, vtables, small data. */
void SystemAllocator_CollectProgramRegions(SystemAllocator *self, igDataList *regions) {
    DumpRegion *row;
    char *vtables;
    SystemAllocatorBase_CollectProgramRegions(self, (int)regions);
    DumpRegion *e = DumpRegion_Allocate(sizeof(DumpRegion));
    if (e != 0) e = DumpRegion_Init(e);
    row = e;
    e->start = (unsigned)__ctors_start__;
    vtables = (char *)__ctors_end__;
    row->size = vtables - (char *)__ctors_start__;
    insertRegion(regions, row, text_Section_Static_Cons,"Program");
    newRegion(row, (unsigned)vtables, (char *)__exception_table_start__ - vtables);
    insertRegion(regions, row, text_Section_VTables,"Program");
    newRegion(row, (unsigned)__small_data_start__, (unsigned)__small_data_size__);
    insertRegion(regions, row, text_Section_Small_Data,"Program");
}

int SystemAllocator_Sbrk(int self, int size) {
    int s1 = (int)sbrk(size);
    int low;
    int pad;
    if (s1 != -1) {
        low = s1 & 0xFFF;
        if (low != 0) {
            pad = 0x1000 - low;
            if ((int)sbrk(pad) == -1) {
                return -1;
            }
            s1 += pad;
        }
    }
    return s1;
}

