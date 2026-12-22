namespace Gap {
namespace Gui {

igMetaObject *igOnOffColorChanger::_Meta;

igMetaObject *igOnOffColorChanger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igOnOffColorChanger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOnOffColorChanger::retrieveVTablePointer()
{
    igOnOffColorChanger temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOnOffColorChanger::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOnOffColorChanger::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBasicColorChanger::arkRegisterInternal,
        igBasicColorChanger::getClassMeta,
        getClassMetaSafe,
        "igOnOffColorChanger",
        sizeof(igOnOffColorChanger),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
