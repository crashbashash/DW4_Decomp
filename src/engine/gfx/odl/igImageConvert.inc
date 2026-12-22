namespace Gap {
namespace Gfx {

igMetaObject *igImageConvert::_Meta;

igImageConvert *igImageConvert::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igImageConvert *)_Meta->createInstance(pool);
}

igMetaObject *igImageConvert::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igImageConvert::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igImageConvert::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igImageUtils::arkRegisterInternal,
        igImageUtils::getClassMeta,
        getClassMetaSafe,
        "igImageConvert",
        sizeof(igImageConvert),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igImageConvert::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2ImageConvert::getClassMetaSafe;
}
}
}
