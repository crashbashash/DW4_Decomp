namespace Gap {
namespace Bec {

igMetaObject *beCountry::_Meta;

igMetaObject *beCountry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCountry::retrieveVTablePointer()
{
    beCountry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCountry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCountry::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCountry",
        sizeof(beCountry),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

