namespace Gap {
namespace Bec {

igMetaObject *bePoint01::_Meta;
igMetaField *bePoint01::k_pointNo;

bePoint01 *bePoint01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (bePoint01 *)_Meta->createInstance(pool);
}

igMetaObject *bePoint01::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *bePoint01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePoint01::retrieveVTablePointer()
{
    bePoint01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void bePoint01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePoint01::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "bePoint01",
        sizeof(bePoint01),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void bePoint01::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_pointNo" };
    static igMetaField **enumStorage[] = { &k_pointNo };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

