namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelOrder::_Meta;
igMetaField *beHitLandModelOrder::k_infoName;
igMetaField *beHitLandModelOrder::k_ramNo;
igMetaField *beHitLandModelOrder::k_kind;
igMetaField *beHitLandModelOrder::k_raymax;
igMetaField *beHitLandModelOrder::k_raymin;
igMetaField *beHitLandModelOrder::k_rayCount;
igMetaField *beHitLandModelOrder::k_rayList;
igMetaField *beHitLandModelOrder::k_hitdataCount;
igMetaField *beHitLandModelOrder::k_hitdataList;

beHitLandModelOrder *beHitLandModelOrder::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beHitLandModelOrder *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beHitLandModelOrder::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandModelOrder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelOrder::retrieveVTablePointer()
{
    beHitLandModelOrder temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandModelOrder::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandModelOrder::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igRayList::arkRegister, Gap::Bec::beHitLandResultDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandModelOrder",
        sizeof(beHitLandModelOrder),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModelOrder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoName", "_ramNo", "_kind", "_raymax", "_raymin", "_rayCount", "_rayList", "_hitdataCount", "_hitdataList" };
    static igMetaField **enumStorage[] = { &k_infoName, &k_ramNo, &k_kind, &k_raymax, &k_raymin, &k_rayCount, &k_rayList, &k_hitdataCount, &k_hitdataList };
    static int offsets[] = { 32, 36, 40, 8, 20, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault("");
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Math::igRayList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beHitLandResultDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

