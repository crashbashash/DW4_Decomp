namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelTraversal::_Meta;
igMetaField *beHitLandModelTraversal::k_order;

beHitLandModelTraversal *beHitLandModelTraversal::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beHitLandModelTraversal *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beHitLandModelTraversal::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandModelTraversal::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelTraversal::retrieveVTablePointer()
{
    beHitLandModelTraversal temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandModelTraversal::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandModelTraversal::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beHitLandModelOrder::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igIntersectTraversal::arkRegisterInternal,
        Gap::Sg::igIntersectTraversal::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandModelTraversal",
        sizeof(beHitLandModelTraversal),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModelTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_order" };
    static igMetaField **enumStorage[] = { &k_order };
    static int offsets[] = { 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beHitLandModelOrder::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

