namespace Gap {
namespace Bec {

igMetaObject *beNumberCtrlInfoWork::_Meta;
igMetaField *beNumberCtrlInfoWork::k_dispNum;
igMetaField *beNumberCtrlInfoWork::k_realNum;
igMetaField *beNumberCtrlInfoWork::k_changeNum;

beNumberCtrlInfoWork *beNumberCtrlInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNumberCtrlInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNumberCtrlInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNumberCtrlInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumberCtrlInfoWork::retrieveVTablePointer()
{
    beNumberCtrlInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumberCtrlInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumberCtrlInfoWork::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNumberCtrlInfoWork",
        sizeof(beNumberCtrlInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNumberCtrlInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_dispNum", "_realNum", "_changeNum" };
    static igMetaField **enumStorage[] = { &k_dispNum, &k_realNum, &k_changeNum };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

