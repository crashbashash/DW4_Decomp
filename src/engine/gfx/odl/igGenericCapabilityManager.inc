namespace Gap {
namespace Gfx {

igMetaObject *igGenericCapabilityManager::_Meta;

igGenericCapabilityManager *igGenericCapabilityManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGenericCapabilityManager *)_Meta->createInstance(pool);
}

igMetaObject *igGenericCapabilityManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGenericCapabilityManager::retrieveVTablePointer()
{
    igGenericCapabilityManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGenericCapabilityManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGenericCapabilityManager::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCapabilityManager::arkRegisterInternal,
        igCapabilityManager::getClassMeta,
        getClassMetaSafe,
        "igGenericCapabilityManager",
        sizeof(igGenericCapabilityManager),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
