namespace Gap {
namespace Gui {

igMetaObject *igDefaultAspectElementList::_Meta;

igMetaObject *igDefaultAspectElementList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDefaultAspectElementList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDefaultAspectElementList::retrieveVTablePointer()
{
    igDefaultAspectElementList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDefaultAspectElementList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDefaultAspectElementList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDefaultAspectElement::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igDefaultAspectElementList",
        sizeof(igDefaultAspectElementList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
