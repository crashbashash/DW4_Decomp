namespace Gap {
namespace Bec {

igMetaObject *beDemoManagerWork::_Meta;
igMetaField *beDemoManagerWork::k_advancec;
igMetaField *beDemoManagerWork::k_keepMesList;

beDemoManagerWork *beDemoManagerWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDemoManagerWork *)_Meta->createInstance(pool);
}

igMetaObject *beDemoManagerWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDemoManagerWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDemoManagerWork::retrieveVTablePointer()
{
    beDemoManagerWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDemoManagerWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDemoManagerWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDemoKeepMesList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beDemoManagerWork",
        sizeof(beDemoManagerWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDemoManagerWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_advancec", "_keepMesList" };
    static igMetaField **enumStorage[] = { &k_advancec, &k_keepMesList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beDemoKeepMesList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

