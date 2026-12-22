namespace Gap {
namespace Gui {

igMetaObject *igBoxComponent::_Meta;

igMetaObject *igBoxComponent::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBoxComponent::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoxComponent::retrieveVTablePointer()
{
    igBoxComponent temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igBoxComponent::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoxComponent::arkRegisterInternal()
{
    _libIGGui_Init();
    return igArkRegister(
        false,
        &_Meta,
        igGuiComponent::arkRegisterInternal,
        igGuiComponent::getClassMeta,
        getClassMetaSafe,
        "igBoxComponent",
        sizeof(igBoxComponent),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}

igMetaField *igBoxModel::k_children;
}
}
