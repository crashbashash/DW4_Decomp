namespace Gap {
namespace Gfx {

igMetaObject *igPsx2VertexArray2::_Meta;

igMetaObject *igPsx2VertexArray2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2VertexArray2::retrieveVTablePointer()
{
    igPsx2VertexArray2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2VertexArray2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2VertexArray2::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVertexArray2::arkRegisterInternal,
        igVertexArray2::getClassMeta,
        getClassMetaSafe,
        "igPsx2VertexArray2",
        sizeof(igPsx2VertexArray2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2VertexArray2::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_writeProxy = igVertexArray2::getClassMetaSafe;
}
}
}
