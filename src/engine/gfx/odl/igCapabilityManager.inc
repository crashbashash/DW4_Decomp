namespace Gap {
namespace Gfx {

igMetaObject *igCapabilityManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCapabilityManager::_Meta;

igMetaObject *igCapabilityManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igCapabilityManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCapabilityManager::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCapabilityManager",
        sizeof(igCapabilityManager),
        0,
        0,
        0,
        0
    );
}
}
}
