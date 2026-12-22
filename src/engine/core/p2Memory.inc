igMemoryPool *Memory_GetAllocatorOrDefault(int selector) {
    igMemoryPool *pool = igGetMemoryPool(selector);
    if (pool != 0) return pool;
    return igMemoryPool::getCurrentMemoryPool();
}

void *Memory_AllocateAligned16(unsigned int size, int selector) {
    return Memory_GetAllocatorOrDefault(selector)->mallocAligned(size, 0x10);
}

void Memory_FreeToSelector(void *block, int selector) {
    Memory_GetAllocatorOrDefault(selector)->free(block);
}

void *Memory_ReallocateAligned16(void *block, unsigned int size, int selector) {
    return Memory_GetAllocatorOrDefault(selector)->reallocAligned(block, size, 0x10);
}
