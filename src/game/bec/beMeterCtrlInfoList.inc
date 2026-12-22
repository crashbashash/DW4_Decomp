namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrlInfoList::_Meta;

igMetaObject *beMeterCtrlInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrlInfoList::retrieveVTablePointer()
{
    beMeterCtrlInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMeterCtrlInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMeterCtrlInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMeterCtrlInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMeterCtrlInfoList",
        sizeof(beMeterCtrlInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

