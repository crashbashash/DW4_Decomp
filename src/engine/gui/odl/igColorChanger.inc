namespace Gap {
namespace Gui {

igMetaObject *igColorChanger::_Meta;

igMetaObject *igColorChanger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igColorChanger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igColorChanger::retrieveVTablePointer()
{
    igColorChanger temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igColorChanger::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igColorChanger::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igColorChanger",
        sizeof(igColorChanger),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
