namespace Gap {
namespace Bec {

igMetaEnum *beHitLandModel::Message_Meta;

igMetaEnum *beHitLandModel::getMessageMetaEnum()
{
    static const char *names[] = { "CHECKWALL", "CHECKWALLFULL", "CHECKLAND", "ONHIT", "OFFHIT" };
    static int values[] = { CHECKWALL, CHECKWALLFULL, CHECKLAND, ONHIT, OFFHIT };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 5);
    return Message_Meta;
}

igMetaObject *beHitLandModel::_Meta;
igMetaField *beHitLandModel::k_order;
igMetaField *beHitLandModel::k_hitTraversal;
igMetaField *beHitLandModel::k_probe;
igMetaField *beHitLandModel::k_isHitWall;
igMetaField *beHitLandModel::k_mat90;

beHitLandModel *beHitLandModel::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beHitLandModel *)_Meta->createInstance(pool);
}

igMetaObject *beHitLandModel::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModel::retrieveVTablePointer()
{
    beHitLandModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beHitLandModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandModel::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beHitLandModelOrder::arkRegister, beHitLandModelTraversal::arkRegister, igProbe::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beHitLandModel",
        sizeof(beHitLandModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_order", "_hitTraversal", "_probe", "_isHitWall", "_mat90" };
    static igMetaField **enumStorage[] = { &k_order, &k_hitTraversal, &k_probe, &k_isHitWall, &k_mat90 };
    static int offsets[] = { 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beHitLandModelOrder::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beHitLandModelTraversal::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igProbe::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

