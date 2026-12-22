namespace Gap {
namespace Bec {

igMetaObject *beDemoManagerWorkList::_Meta;

igMetaObject *beDemoManagerWorkList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDemoManagerWorkList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDemoManagerWorkList::retrieveVTablePointer()
{
    beDemoManagerWorkList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDemoManagerWorkList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDemoManagerWorkList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDemoManagerWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beDemoManagerWorkList",
        sizeof(beDemoManagerWorkList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

