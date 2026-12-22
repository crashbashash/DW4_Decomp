namespace Gap {
namespace Bec {

igMetaObject *beSelectCtrl::_Meta;
igMetaField *beSelectCtrl::k_padManager;
igMetaField *beSelectCtrl::k_isEnableCtrl;

beSelectCtrl *beSelectCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSelectCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSelectCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSelectCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSelectCtrl::retrieveVTablePointer()
{
    beSelectCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSelectCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSelectCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::bePadManager::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSelectCtrl",
        sizeof(beSelectCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSelectCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_isEnableCtrl" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_isEnableCtrl };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

