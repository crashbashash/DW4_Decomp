namespace Gap {
namespace Bec {

igMetaObject *beSvGetFreeSizeApi::_Meta;
igMetaField *beSvGetFreeSizeApi::k_memNeed;
igMetaField *beSvGetFreeSizeApi::k_memCapa;
igMetaField *beSvGetFreeSizeApi::k_fileCapa;

beSvGetFreeSizeApi *beSvGetFreeSizeApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvGetFreeSizeApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvGetFreeSizeApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvGetFreeSizeApi::retrieveVTablePointer()
{
    beSvGetFreeSizeApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvGetFreeSizeApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvGetFreeSizeApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvGetFreeSizeApi",
        sizeof(beSvGetFreeSizeApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvGetFreeSizeApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_memNeed", "_memCapa", "_fileCapa" };
    static igMetaField **enumStorage[] = { &k_memNeed, &k_memCapa, &k_fileCapa };
    static int offsets[] = { 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

