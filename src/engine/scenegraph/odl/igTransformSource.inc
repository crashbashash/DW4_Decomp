namespace Gap {
namespace Sg {

igMetaObject *igTransformSource::_Meta;

igMetaObject *igTransformSource::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTransformSource::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igTransformSource::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformSource::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igTransformSource",
        sizeof(igTransformSource),
        0,
        0,
        0,
        0
    );
}
}
}
