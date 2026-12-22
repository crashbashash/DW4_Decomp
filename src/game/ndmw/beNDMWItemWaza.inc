namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemWaza::_Meta;
igMetaField *beNDMWItemWaza::k_baseNo;

beNDMWItemWaza *beNDMWItemWaza::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemWaza *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWItemWaza::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemWaza::retrieveVTablePointer()
{
    beNDMWItemWaza temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemWaza::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemWaza::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemWaza",
        sizeof(beNDMWItemWaza),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemWaza::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_baseNo" };
    static igMetaField **enumStorage[] = { &k_baseNo };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

