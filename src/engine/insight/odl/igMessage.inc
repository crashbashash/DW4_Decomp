namespace Gap {
namespace Insight {

igMetaObject *igMessage::_Meta;

igMetaObject *igMessage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessage::retrieveVTablePointer()
{
    igMessage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessage::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMessage",
        sizeof(igMessage),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
