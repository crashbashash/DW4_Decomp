namespace Gap {
namespace Bec {

igMetaObject *beLuaDataList::_Meta;

igMetaObject *beLuaDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLuaDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLuaDataList::retrieveVTablePointer()
{
    beLuaDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLuaDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLuaDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLuaData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beLuaDataList",
        sizeof(beLuaDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

