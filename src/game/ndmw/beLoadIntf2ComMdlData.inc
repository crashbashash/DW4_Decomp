namespace Gap {
namespace Bec {

igMetaObject *beLoadIntf2ComMdlData::_Meta;
igMetaField *beLoadIntf2ComMdlData::k_ramNo;
igMetaField *beLoadIntf2ComMdlData::k_openSQ;
igMetaField *beLoadIntf2ComMdlData::k_infoName;

beLoadIntf2ComMdlData *beLoadIntf2ComMdlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beLoadIntf2ComMdlData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beLoadIntf2ComMdlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLoadIntf2ComMdlData::retrieveVTablePointer()
{
    beLoadIntf2ComMdlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beLoadIntf2ComMdlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beLoadIntf2ComMdlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beLoadIntf2ComMdlData",
        sizeof(beLoadIntf2ComMdlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beLoadIntf2ComMdlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_ramNo", "_openSQ", "_infoName" };
    static igMetaField **enumStorage[] = { &k_ramNo, &k_openSQ, &k_infoName };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

