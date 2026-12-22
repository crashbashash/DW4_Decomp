namespace Gap {
namespace Display {

igMetaObject *igEventProducerList::_Meta;

igMetaObject *igEventProducerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEventProducerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventProducerList::retrieveVTablePointer()
{
    igEventProducerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEventProducerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventProducerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventProducer::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igEventProducerList",
        sizeof(igEventProducerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
