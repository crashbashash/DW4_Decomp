namespace Gap {
namespace Bec {

igMetaObject *beCriSfpData::_Meta;
igMetaField *beCriSfpData::k_portNo;
igMetaField *beCriSfpData::k_tblSize;
igMetaField *beCriSfpData::k_pcmSize;
igMetaField *beCriSfpData::k_isTransfer;

igMetaObject *beCriSfpData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriSfpData::retrieveVTablePointer()
{
    beCriSfpData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCriSfpData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCriSfpData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBinDataObject::arkRegisterInternal,
        Gap::Bec::beBinDataObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCriSfpData",
        sizeof(beCriSfpData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        beCriSfpData_StaticInitCallback,
        0
    );
}

void beCriSfpData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_portNo", "_tblSize", "_pcmSize", "_isTransfer" };
    static igMetaField **enumStorage[] = { &k_portNo, &k_tblSize, &k_pcmSize, &k_isTransfer };
    static int offsets[] = { 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

void beCriSfpData_StaticInitCallback(void)
{
    beCriSfpData_SetupBufferAlignment();
}

