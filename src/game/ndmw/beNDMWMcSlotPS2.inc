namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotPS2::_Meta;

beNDMWMcSlotPS2 *beNDMWMcSlotPS2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMcSlotPS2 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMcSlotPS2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotPS2::retrieveVTablePointer()
{
    beNDMWMcSlotPS2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMcSlotPS2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcSlotPS2::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMcSlot::arkRegisterInternal,
        beNDMWMcSlot::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcSlotPS2",
        sizeof(beNDMWMcSlotPS2),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

