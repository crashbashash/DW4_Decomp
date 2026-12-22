namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemDisk::_Meta;
igMetaField *beNDMWItemDisk::k_kazu;

beNDMWItemDisk *beNDMWItemDisk::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemDisk *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemDisk::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWItemDisk::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemDisk::retrieveVTablePointer()
{
    beNDMWItemDisk temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemDisk::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemDisk::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemDisk",
        sizeof(beNDMWItemDisk),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemDisk::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_kazu" };
    static igMetaField **enumStorage[] = { &k_kazu };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

