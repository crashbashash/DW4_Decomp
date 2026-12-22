namespace Gap {
namespace Bec {

igMetaObject *beDataBaseList::_Meta;

igMetaObject *beDataBaseList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataBaseList::retrieveVTablePointer()
{
    beDataBaseList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataBaseList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataBaseList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDataBase::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beDataBaseList",
        sizeof(beDataBaseList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

