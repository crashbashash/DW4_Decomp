namespace Gap {
namespace Bec {

igMetaObject *bePlaySEList::_Meta;

igMetaObject *bePlaySEList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *bePlaySEList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePlaySEList::retrieveVTablePointer()
{
    bePlaySEList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void bePlaySEList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePlaySEList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePlaySE::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "bePlaySEList",
        sizeof(bePlaySEList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

