namespace Gap {
namespace Bec {

igMetaObject *beSeDataList::_Meta;

igMetaObject *beSeDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSeDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSeDataList::retrieveVTablePointer()
{
    beSeDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSeDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSeDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSeData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beSeDataList",
        sizeof(beSeDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

