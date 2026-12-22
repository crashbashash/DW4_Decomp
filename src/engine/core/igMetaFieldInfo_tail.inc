namespace Gap {
namespace Core {

bool igMetaFieldInfo::attemptResolve(igDirectory *parentDir, void *ref)
{
    bool result = false;
    igSmartPointer<igMetaField> held((igMetaField *)ref, kRetainReference);
    igMetaField *field = cast0(held.get());
    igMemoryPoolView *allocator = (igMemoryPoolView *)Memory_GetDefaultAllocator();
    if (field != 0) {
        char *name = (char *)igMetaField_GetMangledName((::igMetaField *)field, (void **)allocator);
        if (g_objectSystem->metaRegistry->find((const igObject *)field->_parentMetaObject) != -1 || resolve(name) != 0) {
            result = igDirectory_AddExternalInfoRef(parentDir, this, name, (igObject *)ref);
        }
        allocator->Free(name);
    }
    return result;
}
}
}

