namespace Gap {
namespace Opt {

igMetaObject *igInterface::_Meta;

igMetaObject *igInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInterface::retrieveVTablePointer()
{
    igInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInterface::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterfaced::arkRegisterInternal,
        igInterfaced::getClassMeta,
        getClassMetaSafe,
        "igInterface",
        sizeof(igInterface),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
