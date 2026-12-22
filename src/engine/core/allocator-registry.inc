void igAllocator_EncodeIndexAlias(int extra0) {
    igAllocator_EncodeIndex((igMemoryPoolView *)extra0);
}

void igMemoryPool_SetPoolIndex(void) {

}

/* Encode an allocator as its registry index: usesRawMemory() == 0 allocators live in the
 * primary list (code = index << 1), the rest in the secondary one (code =
 * index << 1 | 1); 0 when the object system is inactive.  An absent allocator
 * is not rejected, it encodes the -1 from IndexOf. */
int igAllocator_EncodeIndex(igMemoryPoolView *allocator){
    if(g_objectSystem->active&&!allocator->usesRawMemory())return (unsigned)g_primaryAllocatorList->find(allocator)<<1;
    unsigned char result=0;
    if(g_objectSystem->active)return ((unsigned)g_secondaryAllocatorList->find(allocator)<<1)|1;
    return result;
}

/* Decode igAllocator_EncodeIndex: the low bit picks the registry, the rest is the index into it. */
igMemoryPoolView *igAllocator_ResolveEncodedIndex(int index) {
    if (index & 1) {
        return g_secondaryAllocatorList->get(index >> 1);
    }
    return g_primaryAllocatorList->get(index >> 1);
}

void igMemoryPool_CollectMemoryRegions(void) {

}

void igMemoryPool_CollectAllMemoryRegions(int regions, int unused) {
    int i;
    igMemoryPoolView *pool;

    for (i = g_secondaryAllocatorList->getCount() - 1; i >= 0; i--) {
        pool = g_secondaryAllocatorList->get(i);
        if (pool != 0 && pool->isActive() != 0) {
            pool->loadPoolMemoryMap(regions);
        }
    }
    for (i = g_primaryAllocatorList->getCount() - 1; i >= 0; i--) {
        pool = g_primaryAllocatorList->get(i);
        if (pool != 0 && pool->isActive() != 0) {
            pool->loadPoolMemoryMap(regions);
        }
    }
}

void igMemoryPool_SetPreSize(int *status) {
    *status = g_resultFailure.v;
}

int igMemoryPool_GetPreSize(void) {
    return 0;
}

igResult igMemoryPool_Configure(void **pool, void *object) {
    Gap::Core::igMemoryPoolInfo *info = (Gap::Core::igMemoryPoolInfo *)object;
    igResult discarded;
    int maxSize;

    maxSize = info->_maxSize;
    if (maxSize != 0) {
        discarded = ((igMemoryPoolView *)pool)->setMaxSize((long long)maxSize);
    }
    return g_resultSuccess;
}

