namespace Gap {
namespace Bec {

igMetaObject *be::_Meta;
igMetaField *be::k_stringRefList;

be *be::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (be *)_Meta->createInstance(pool);
}

igMetaObject *be::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *be::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *be::retrieveVTablePointer()
{
    be temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void be::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *be::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "be",
        sizeof(be),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void be::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stringRefList" };
    static igMetaField **enumStorage[] = { &k_stringRefList };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

