namespace Gap {
namespace Attrs {

igMetaObject *igImageMipMapList::_Meta;

igMetaObject *igImageMipMapList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igImageMipMapList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igImageMipMapList::retrieveVTablePointer()
{
    igImageMipMapList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igImageMipMapList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igImageMipMapList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igImage::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igImageMipMapList",
        sizeof(igImageMipMapList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
