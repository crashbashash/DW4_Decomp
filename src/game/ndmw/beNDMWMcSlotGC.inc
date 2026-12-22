namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotGC::_Meta;
igMetaField *beNDMWMcSlotGC::k_fileKaz;
igMetaField *beNDMWMcSlotGC::k_detail;

beNDMWMcSlotGC *beNDMWMcSlotGC::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMcSlotGC *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMcSlotGC::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMcSlotGC::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMcSlot::arkRegisterInternal,
        Gap::Bec::beNDMWMcSlot::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMcSlotGC",
        sizeof(beNDMWMcSlotGC),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWMcSlotGC::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileKaz", "_detail" };
    static igMetaField **enumStorage[] = { &k_fileKaz, &k_detail };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

