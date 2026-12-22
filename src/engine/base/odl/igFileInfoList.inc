namespace Gap {
namespace Opt {

igMetaObject *igFileInfoList::_Meta;

igMetaObject *igFileInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFileInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFileInfoList::retrieveVTablePointer()
{
    igFileInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFileInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFileInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFileInfo::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igFileInfoList",
        sizeof(igFileInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
