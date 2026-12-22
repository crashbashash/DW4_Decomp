namespace Gap {
namespace Gfx {

igMetaObject *igDisableExt::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDisableExt::_Meta;

igMetaObject *igDisableExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igDisableExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDisableExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igDisableExt",
        sizeof(igDisableExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDisableExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2DisableExt::getClassMetaSafe;
}
}
}
