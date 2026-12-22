namespace Gap {
namespace Bec {

igMetaObject *beDemoKeepMesList::_Meta;

igMetaObject *beDemoKeepMesList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDemoKeepMesList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDemoKeepMesList::retrieveVTablePointer()
{
    beDemoKeepMesList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDemoKeepMesList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDemoKeepMesList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDemoKeepMes::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beDemoKeepMesList",
        sizeof(beDemoKeepMesList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

