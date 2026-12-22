namespace Gap {
namespace Bec {

igMetaObject *beSaveIntfComMdlData::_Meta;
igMetaField *beSaveIntfComMdlData::k_ramNo;
igMetaField *beSaveIntfComMdlData::k_openSQ;
igMetaField *beSaveIntfComMdlData::k_infoName;

igMetaObject *beSaveIntfComMdlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveIntfComMdlData::retrieveVTablePointer()
{
    beSaveIntfComMdlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSaveIntfComMdlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSaveIntfComMdlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSaveIntfComMdlData",
        sizeof(beSaveIntfComMdlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSaveIntfComMdlData::arkRegisterInitialize()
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

