namespace Gap {
namespace Attrs {

igMetaObject *igVisualAttribute::_Meta;

igMetaObject *igVisualAttribute::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVisualAttribute::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igVisualAttribute::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVisualAttribute::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igAttr::arkRegisterInternal,
        igAttr::getClassMeta,
        getClassMetaSafe,
        "igVisualAttribute",
        sizeof(igVisualAttribute),
        0,
        0,
        0,
        0
    );
}
}
}
