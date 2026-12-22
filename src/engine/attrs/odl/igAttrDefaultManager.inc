namespace Gap {
namespace Attrs {

igMetaObject *igAttrDefaultManager::_Meta;

igMetaObject *igAttrDefaultManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrDefaultManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAttrDefaultManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrDefaultManager::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAttrDefaultManager",
        sizeof(igAttrDefaultManager),
        0,
        0,
        0,
        0
    );
}
}
}
