namespace Gap {
namespace Opt {

igMetaObject *igLockInterface::_Meta;
igMetaField *igLockInterface::k_objectCacheNames;
igMetaField *igLockInterface::k_objectCacheValids;
igMetaField *igLockInterface::k_objectCacheLists;

igMetaObject *igLockInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLockInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLockInterface::retrieveVTablePointer()
{
    igLockInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Opt {

void igLockInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLockInterface::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, igBoolList::arkRegister, igObjectListList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterface::arkRegisterInternal,
        igInterface::getClassMeta,
        getClassMetaSafe,
        "igLockInterface",
        sizeof(igLockInterface),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLockInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_objectCacheNames", "_objectCacheValids", "_objectCacheLists" };
    static igMetaField **enumStorage[] = { &k_objectCacheNames, &k_objectCacheValids, &k_objectCacheLists };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igObjectListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
