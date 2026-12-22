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

beHitLandModelOrder *beHitLandModelOrder::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beHitLandModelOrder *)_Meta->createInstance(pool);
}

igMetaObject *beHitLandModelOrder::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandModelOrder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandModelOrder::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRayList::arkRegister, beHitLandResultDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beHitLandModelOrder",
        sizeof(beHitLandModelOrder),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModelOrder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoName", "_ramNo", "_kind", "_raymax", "_raymin", "_rayCount", "_rayList", "_hitdataCount", "_hitdataList" };
    static igMetaField **enumStorage[] = { &k_infoName, &k_ramNo, &k_kind, &k_raymax, &k_raymin, &k_rayCount, &k_rayList, &k_hitdataCount, &k_hitdataList };
    static int offsets[] = { 32, 36, 40, 8, 20, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("");
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igRayList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beHitLandResultDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

