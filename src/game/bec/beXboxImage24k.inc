namespace Gap {
namespace Bec {

igMetaObject *beXboxImage24k::_Meta;
igMetaField *beXboxImage24k::k_dataSize;
igMetaField *beXboxImage24k::k_data;

igMetaObject *beXboxImage24k::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beXboxImage24k::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beXboxImage24k::retrieveVTablePointer()
{
    beXboxImage24k temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beXboxImage24k::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beXboxImage24k::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beXboxImage24k",
        sizeof(beXboxImage24k),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beXboxImage24k::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataSize", "_data" };
    static igMetaField **enumStorage[] = { &k_dataSize, &k_data };
    static int offsets[] = { 12, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

