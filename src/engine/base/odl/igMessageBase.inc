namespace Gap {
namespace Opt {

igMetaObject *igMessageBase::_Meta;

igMetaObject *igMessageBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageBase::retrieveVTablePointer()
{
    igMessageBase temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBase::arkRegisterInternal,
        igBase::getClassMeta,
        getClassMetaSafe,
        "igMessageBase",
        sizeof(igMessageBase),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
