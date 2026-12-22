namespace Gap {
namespace Bec {

beNDMWStatusSubSlot *beNDMWStatusSubSlot::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSubSlot *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSubSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSubSlot::retrieveVTablePointer()
{
    beNDMWStatusSubSlot temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

igMetaObject *beNDMWStatusSubSlot::_Meta;

void beNDMWStatusSubSlot::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSubSlot::arkRegisterInternal()
{
    _libNdmw_Init();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        beNDMWStatusCtrlBaseEquip::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSubSlot",
        sizeof(beNDMWStatusSubSlot),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
