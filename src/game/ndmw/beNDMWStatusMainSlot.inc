namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusMainSlot::_Meta;

beNDMWStatusMainSlot *beNDMWStatusMainSlot::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusMainSlot *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusMainSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusMainSlot::retrieveVTablePointer()
{
    beNDMWStatusMainSlot temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusMainSlot::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusMainSlot::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        beNDMWStatusCtrlBaseEquip::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusMainSlot",
        sizeof(beNDMWStatusMainSlot),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

