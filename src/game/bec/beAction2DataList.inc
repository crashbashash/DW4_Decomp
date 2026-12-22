namespace Gap {
namespace Bec {

igMetaObject *beAction2DataList::_Meta;

igMetaObject *beAction2DataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beAction2DataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2DataList::retrieveVTablePointer()
{
    beAction2DataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2DataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2DataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beAction2Data::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beAction2DataList",
        sizeof(beAction2DataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

