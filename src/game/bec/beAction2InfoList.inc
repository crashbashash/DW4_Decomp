namespace Gap {
namespace Bec {

igMetaObject *beAction2InfoList::_Meta;

igMetaObject *beAction2InfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2InfoList::retrieveVTablePointer()
{
    beAction2InfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2InfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2InfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beAction2Info::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beAction2InfoList",
        sizeof(beAction2InfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

