namespace Gap {
namespace Gui {

igMetaObject *igAction::_Meta;

igMetaObject *igAction::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAction::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAction::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAction::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAction",
        sizeof(igAction),
        0,
        0,
        0,
        0
    );
}
}
}
