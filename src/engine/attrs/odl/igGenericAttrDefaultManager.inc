namespace Gap {
namespace Attrs {

igMetaObject *igGenericAttrDefaultManager::_Meta;

igGenericAttrDefaultManager *igGenericAttrDefaultManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGenericAttrDefaultManager *)_Meta->createInstance(pool);
}

igMetaObject *igGenericAttrDefaultManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGenericAttrDefaultManager::retrieveVTablePointer()
{
    igGenericAttrDefaultManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGenericAttrDefaultManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGenericAttrDefaultManager::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttrDefaultManager::arkRegisterInternal,
        igAttrDefaultManager::getClassMeta,
        getClassMetaSafe,
        "igGenericAttrDefaultManager",
        sizeof(igGenericAttrDefaultManager),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
