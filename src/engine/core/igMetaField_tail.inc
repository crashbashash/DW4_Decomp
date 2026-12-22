namespace Gap {
namespace Core {

igResult igMemoryRefMetaField::allocateFieldMemory(igObject *object, unsigned int number, igMemoryPoolView *pool) {
    unsigned int bytes = number * (unsigned short)((igMetaFieldView *)_memType)->GetSize();
    int alignment = (unsigned short)((igMetaFieldView *)_memType)->GetAlignment();
    void *data = pool->mallocAligned(bytes, alignment);
    if (!data) {
        return g_resultFailure;
    }
    /* Reference-typed elements start zeroed; other element types keep the allocator's contents. */
    if (((igObject *)_memType)->isOfType(igRefMetaField::getClassMeta())) {
        memset(data, 0, bytes);
    }
    *(void **)((char *)object + _offset) = data;
    return g_resultSuccess;
}
}
}

