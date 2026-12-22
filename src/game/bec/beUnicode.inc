namespace Gap {
namespace Bec {

igMetaObject *beUnicode::_Meta;

igMetaObject *beUnicode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beUnicode::retrieveVTablePointer()
{
    beUnicode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beUnicode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beUnicode::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beUnicode",
        sizeof(beUnicode),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

