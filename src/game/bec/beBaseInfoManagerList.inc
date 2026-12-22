namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoManagerList::_Meta;

igMetaObject *beBaseInfoManagerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoManagerList::retrieveVTablePointer()
{
    beBaseInfoManagerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoManagerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoManagerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoManager::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoManagerList",
        sizeof(beBaseInfoManagerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

