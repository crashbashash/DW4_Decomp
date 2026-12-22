namespace Gap {
namespace Core {

igMetaObject *igMemoryFileEntry::_Meta;
igMetaField *igMemoryFileEntry::k_buffer;
igMetaField *igMemoryFileEntry::k_size;

igMemoryFileEntry *igMemoryFileEntry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryFileEntry *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryFileEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryFileEntry::retrieveVTablePointer()
{
    igMemoryFileEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryFileEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryFileEntry::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igMemoryFileEntry",
        sizeof(igMemoryFileEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMemoryFileEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_buffer", "_size" };
    static igMetaField **enumStorage[] = { &k_buffer, &k_size };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

