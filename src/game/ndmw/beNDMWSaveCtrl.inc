namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveCtrl::_Meta;
igMetaField *beNDMWSaveCtrl::k_padManager;

beNDMWSaveCtrl *beNDMWSaveCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWSaveCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWSaveCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWSaveCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveCtrl::retrieveVTablePointer()
{
    beNDMWSaveCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWSaveCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWSaveCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::bePadManager::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWSaveCtrl",
        sizeof(beNDMWSaveCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWSaveCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager" };
    static igMetaField **enumStorage[] = { &k_padManager };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

