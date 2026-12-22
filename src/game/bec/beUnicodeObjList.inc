namespace Gap {
namespace Bec {

igMetaObject *beUnicodeObjList::_Meta;

igMetaObject *beUnicodeObjList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beUnicodeObjList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beUnicodeObjList::retrieveVTablePointer()
{
    beUnicodeObjList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beUnicodeObjList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beUnicodeObjList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beUnicodeObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beUnicodeObjList",
        sizeof(beUnicodeObjList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

