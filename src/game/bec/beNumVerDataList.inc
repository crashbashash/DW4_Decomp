namespace Gap {
namespace Bec {

igMetaObject *beNumVerDataList::_Meta;

igMetaObject *beNumVerDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNumVerDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumVerDataList::retrieveVTablePointer()
{
    beNumVerDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumVerDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumVerDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNumVerData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNumVerDataList",
        sizeof(beNumVerDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

