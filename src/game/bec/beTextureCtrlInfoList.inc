namespace Gap {
namespace Bec {

igMetaObject *beTextureCtrlInfoList::_Meta;

igMetaObject *beTextureCtrlInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTextureCtrlInfoList::retrieveVTablePointer()
{
    beTextureCtrlInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTextureCtrlInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTextureCtrlInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beTextureCtrlInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beTextureCtrlInfoList",
        sizeof(beTextureCtrlInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

