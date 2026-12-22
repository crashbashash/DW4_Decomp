namespace Gap {
namespace Bec {

igMetaObject *beFile::_Meta;

igMetaObject *beFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFile::retrieveVTablePointer()
{
    beFile temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFile::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beFile",
        sizeof(beFile),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

