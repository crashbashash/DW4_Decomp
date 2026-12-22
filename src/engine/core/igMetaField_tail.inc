namespace Gap {
namespace Core {

igResult igMemoryRefMetaField::allocateFieldMemory(igObject *object, unsigned int number, igMemoryPool *pool) {
    unsigned int bytes = number * (unsigned short)_memType->computeSize();
    int alignment = (unsigned short)_memType->computeRequiredAlignment();
    void *data = pool->mallocAligned(bytes, alignment);
    if (!data) {
        return g_resultFailure;
    }
    /* Reference-typed elements start zeroed; other element types keep the allocator's contents. */
    if (_memType->isOfType(igRefMetaField::getClassMeta())) {
        memset(data, 0, bytes);
    }
    *(void **)((char *)object + _offset) = data;
    return g_resultSuccess;
}
}
}

