namespace Gap {
namespace Core {

igThread *igPsx2ThreadManager::getCallingThread() const
{
    int savedPriority;
    igThread *thread;
    int threadId = GetThreadId();
    savedPriority = ChangeThreadPriority(threadId, 1);
    thread = (igThread *)igObjectList_FindByIntField((::igTDataList<int> *)_threadList,
                                                               (::igMetaField *)igPsx2Thread::k_threadID,
                                                               GetThreadId());
    ChangeThreadPriority(threadId, savedPriority);
    return thread;
}

void igPsx2ThreadManager::finishThread(igPsx2Thread *thread)
{
    removeThread(thread);
    int *threadID = &thread->_threadID;
    ChangeThreadPriority(*threadID, 1);
    *threadID = -1;
    igResult signalled = thread->_threadDoneSema->releaseResource();
    thread->release();
    ExitDeleteThread();
}

void igPsx2ThreadManager::addThread(igThread *thread)
{
    int priority;
    igNonRefCountedThreadList *list;
    thread->ref();
    const int id = GetThreadId();
    priority = ChangeThreadPriority(id, 1);
    list = _threadList;
    list->append(thread);
    ChangeThreadPriority(id, priority);
}

void igPsx2ThreadManager::removeThread(igThread *thread)
{
    int index;
    int priority;
    int id = GetThreadId();
    priority = ChangeThreadPriority(id, 1);
    index = _threadList->find(thread);
    if (index >= 0) {
        _threadList->remove(index);
    }
    ChangeThreadPriority(id, priority);
}
}
}

int Memory_GetAllocatorOrDefault(int extra0) {
    int r = ((int)Memory_GetAllocatorBySelector(extra0));
    if (r != 0) return r;
    return ((int)Memory_GetDefaultAllocator());
}

void *Memory_AllocateAligned16(unsigned int size, int selector) {
    igMemoryPoolView *allocator;

    allocator = (igMemoryPoolView *)Memory_GetAllocatorOrDefault(selector);
    return allocator->mallocAligned(size, 0x10);
}

void Memory_FreeToSelector(void *block, int selector) {
    igMemoryPoolView *allocator;

    allocator = (igMemoryPoolView *)Memory_GetAllocatorOrDefault(selector);
    allocator->free(block);
}

void *Memory_ReallocateAligned16(void *block, unsigned int size, int selector) {
    igMemoryPoolView *allocator;

    allocator = (igMemoryPoolView *)Memory_GetAllocatorOrDefault(selector);
    return allocator->reallocAligned(block, size, 0x10);
}

