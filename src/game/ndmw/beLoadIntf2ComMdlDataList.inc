namespace Gap {
namespace Bec {

igMetaObject *beLoadIntf2ComMdlDataList::_Meta;

igMetaObject *beLoadIntf2ComMdlDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLoadIntf2ComMdlDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLoadIntf2ComMdlDataList::retrieveVTablePointer()
{
    beLoadIntf2ComMdlDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLoadIntf2ComMdlDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLoadIntf2ComMdlDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLoadIntf2ComMdlData::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beLoadIntf2ComMdlDataList",
        sizeof(beLoadIntf2ComMdlDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

