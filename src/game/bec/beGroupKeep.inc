namespace Gap {
namespace Bec {

igMetaObject *beGroupKeep::_Meta;

igMetaObject *beGroupKeep::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGroupKeep::retrieveVTablePointer()
{
    beGroupKeep temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGroupKeep::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGroupKeep::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "beGroupKeep",
        sizeof(beGroupKeep),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

