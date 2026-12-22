namespace Gap {
namespace Opt {

igMetaObject *igListenerBase::_Meta;

igMetaObject *igListenerBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igListenerBase::retrieveVTablePointer()
{
    igListenerBase temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igListenerBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igListenerBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBase::arkRegisterInternal,
        igBase::getClassMeta,
        getClassMetaSafe,
        "igListenerBase",
        sizeof(igListenerBase),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
