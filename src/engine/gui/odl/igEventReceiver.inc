namespace Gap {
namespace Gui {

igMetaObject *igEventReceiver::_Meta;

igMetaObject *igEventReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventReceiver::retrieveVTablePointer()
{
    igEventReceiver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEventReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventReceiver::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igEventReceiver",
        sizeof(igEventReceiver),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
