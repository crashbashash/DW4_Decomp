namespace Gap {
namespace Gfx {

igMetaObject *igScissorExt::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igScissorExt::_Meta;

igMetaObject *igScissorExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igScissorExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igScissorExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igScissorExt",
        sizeof(igScissorExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igScissorExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2ScissorExt::getClassMetaSafe;
}
}
}
