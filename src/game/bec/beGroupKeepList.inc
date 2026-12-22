namespace Gap {
namespace Bec {

igMetaObject *beGroupKeepList::_Meta;

igMetaObject *beGroupKeepList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGroupKeepList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGroupKeepList::retrieveVTablePointer()
{
    beGroupKeepList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGroupKeepList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGroupKeepList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGroupKeep::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beGroupKeepList",
        sizeof(beGroupKeepList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

