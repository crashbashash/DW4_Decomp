namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotGC::_Meta;
igMetaField *beNDMWMcSlotGC::k_fileKaz;
igMetaField *beNDMWMcSlotGC::k_detail;

beNDMWMcSlotGC *beNDMWMcSlotGC::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMcSlotGC *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMcSlotGC::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotGC::retrieveVTablePointer()
{
    beNDMWMcSlotGC temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMcSlotGC::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcSlotGC::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMcSlot::arkRegisterInternal,
        beNDMWMcSlot::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcSlotGC",
        sizeof(beNDMWMcSlotGC),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWMcSlotGC::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileKaz", "_detail" };
    static igMetaField **enumStorage[] = { &k_fileKaz, &k_detail };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

