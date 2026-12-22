namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotXbox::_Meta;
igMetaField *beNDMWMcSlotXbox::k_mName;

beNDMWMcSlotXbox *beNDMWMcSlotXbox::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMcSlotXbox *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMcSlotXbox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotXbox::retrieveVTablePointer()
{
    beNDMWMcSlotXbox temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMcSlotXbox::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMcSlotXbox::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMcSlot::arkRegisterInternal,
        Gap::Bec::beNDMWMcSlot::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMcSlotXbox",
        sizeof(beNDMWMcSlotXbox),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMcSlotXbox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_mName" };
    static igMetaField **enumStorage[] = { &k_mName };
    static int offsets[] = { 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

