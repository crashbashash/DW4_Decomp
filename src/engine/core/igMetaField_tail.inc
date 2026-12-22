igResult igMetaField_AllocateArray(igMemoryRefMetaField *field, void *object, int count, igMemoryPoolView *allocator) {
    unsigned int bytes=(unsigned int)count*(unsigned short)((igMetaFieldView *)field->_memType)->GetSize();
    int alignment=(unsigned short)((igMetaFieldView *)field->_memType)->GetAlignment();
    void *data=allocator->AllocateAligned(bytes,alignment);
    if(!data){return g_resultFailure;}
    /* Reference-typed elements start zeroed; other element types keep the allocator's contents. */
    if(((Gap::Core::igObject *)field->_memType)->isOfType((igMetaObject *)((int)Gap::Core::igRefMetaField::getClassMeta())))memset(data,0,bytes);
    *(void **)((char *)object+field->_offset)=data;
    return g_resultSuccess;
}

