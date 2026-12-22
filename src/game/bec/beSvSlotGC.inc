namespace Gap {
namespace Bec {

igMetaObject *beSvSlotGC::_Meta;

igMetaObject *beSvSlotGC::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvSlotGC::retrieveVTablePointer()
{
    beSvSlotGC temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvSlotGC::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvSlotGC::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvSlotData::arkRegisterInternal,
        beSvSlotData::getClassMeta,
        getClassMetaSafe,
        "beSvSlotGC",
        sizeof(beSvSlotGC),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

