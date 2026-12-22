namespace Gap {
namespace Bec {

igMetaObject *beSaveMemoryObj::_Meta;
igMetaField *beSaveMemoryObj::k_mem;

beSaveMemoryObj *beSaveMemoryObj::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSaveMemoryObj *)_Meta->createInstance(pool);
}

igMetaObject *beSaveMemoryObj::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveMemoryObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveMemoryObj::retrieveVTablePointer()
{
    beSaveMemoryObj temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSaveMemoryObj::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveMemoryObj::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSaveMemoryObj",
        sizeof(beSaveMemoryObj),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSaveMemoryObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_mem" };
    static igMetaField **enumStorage[] = { &k_mem };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

