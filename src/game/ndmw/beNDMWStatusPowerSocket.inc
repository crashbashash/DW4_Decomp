namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusPowerSocket::_Meta;

beNDMWStatusPowerSocket *beNDMWStatusPowerSocket::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusPowerSocket *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusPowerSocket::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusPowerSocket::retrieveVTablePointer()
{
    beNDMWStatusPowerSocket temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusPowerSocket::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusPowerSocket::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        beNDMWStatusCtrlBaseEquip::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusPowerSocket",
        sizeof(beNDMWStatusPowerSocket),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

