namespace Gap {
namespace Bec {

igMetaObject *beShadow01InfoList::_Meta;

igMetaObject *beShadow01InfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beShadow01InfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beShadow01InfoList::retrieveVTablePointer()
{
    beShadow01InfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beShadow01InfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beShadow01InfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beShadow01Info::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beShadow01InfoList",
        sizeof(beShadow01InfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

