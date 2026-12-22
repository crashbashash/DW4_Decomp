namespace Gap {
namespace Bec {

igMetaObject *beLayerGroupList::_Meta;

igMetaObject *beLayerGroupList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLayerGroupList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerGroupList::retrieveVTablePointer()
{
    beLayerGroupList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLayerGroupList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLayerGroupList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLayerGroup::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beLayerGroupList",
        sizeof(beLayerGroupList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

