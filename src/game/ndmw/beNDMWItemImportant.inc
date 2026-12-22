namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemImportant::_Meta;

beNDMWItemImportant *beNDMWItemImportant::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemImportant *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWItemImportant::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemImportant::retrieveVTablePointer()
{
    beNDMWItemImportant temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemImportant::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemImportant::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemImportant",
        sizeof(beNDMWItemImportant),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

