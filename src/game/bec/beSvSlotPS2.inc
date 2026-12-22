namespace Gap {
namespace Bec {

igMetaObject *beSvSlotPS2::_Meta;

igMetaObject *beSvSlotPS2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvSlotPS2::retrieveVTablePointer()
{
    beSvSlotPS2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvSlotPS2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvSlotPS2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvSlotData::arkRegisterInternal,
        beSvSlotData::getClassMeta,
        getClassMetaSafe,
        "beSvSlotPS2",
        sizeof(beSvSlotPS2),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

