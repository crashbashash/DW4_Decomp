namespace Gap {
namespace Bec {

igMetaObject *beNumberCtrlInfoList::_Meta;

igMetaObject *beNumberCtrlInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumberCtrlInfoList::retrieveVTablePointer()
{
    beNumberCtrlInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumberCtrlInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumberCtrlInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNumberCtrlInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNumberCtrlInfoList",
        sizeof(beNumberCtrlInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

