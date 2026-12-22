namespace Gap {
namespace Bec {

igMetaObject *beSaveMemoryObj::_Meta;
igMetaField *beSaveMemoryObj::k_mem;

beSaveMemoryObj *beSaveMemoryObj::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSaveMemoryObj *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSaveMemoryObj::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveMemoryObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveMemoryObj::retrieveVTablePointer()
{
    beSaveMemoryObj temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSaveMemoryObj::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSaveMemoryObj::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSaveMemoryObj",
        sizeof(beSaveMemoryObj),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSaveMemoryObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_mem" };
    static igMetaField **enumStorage[] = { &k_mem };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_memType = (int)Gap::Core::igCharMetaField::getMetaField();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

