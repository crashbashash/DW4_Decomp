namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtl::_Meta;
igMetaField *beNDMWStageCtl::k_resetTrgTime;

beNDMWStageCtl *beNDMWStageCtl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStageCtl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStageCtl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWStageCtl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStageCtl::retrieveVTablePointer()
{
    beNDMWStageCtl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStageCtl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStageCtl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStageCtl",
        sizeof(beNDMWStageCtl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWStageCtl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_resetTrgTime" };
    static igMetaField **enumStorage[] = { &k_resetTrgTime };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

