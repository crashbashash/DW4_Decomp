namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemDisk::_Meta;
igMetaField *beNDMWItemDisk::k_kazu;

beNDMWItemDisk *beNDMWItemDisk::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemDisk *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWItemDisk::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWItemDisk::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemDisk::retrieveVTablePointer()
{
    beNDMWItemDisk temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemDisk::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemDisk::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemDisk",
        sizeof(beNDMWItemDisk),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWItemDisk::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_kazu" };
    static igMetaField **enumStorage[] = { &k_kazu };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

