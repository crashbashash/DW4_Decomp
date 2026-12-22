namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlMapCursor::_Meta;

beNDMWMdlMapCursor *beNDMWMdlMapCursor::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlMapCursor *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlMapCursor::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlMapCursor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlMapCursor::retrieveVTablePointer()
{
    beNDMWMdlMapCursor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlMapCursor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlMapCursor::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlMapCursor",
        sizeof(beNDMWMdlMapCursor),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

