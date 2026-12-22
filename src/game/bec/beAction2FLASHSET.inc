namespace Gap {
namespace Bec {

igMetaObject *beAction2FLASHSET::_Meta;

igMetaObject *beAction2FLASHSET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2FLASHSET::retrieveVTablePointer()
{
    beAction2FLASHSET temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2FLASHSET::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2FLASHSET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2FLASHSET",
        sizeof(beAction2FLASHSET),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

