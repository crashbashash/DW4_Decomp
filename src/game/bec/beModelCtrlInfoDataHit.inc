namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoDataHit::_Meta;
igMetaField *beModelCtrlInfoDataHit::k_name;
igMetaField *beModelCtrlInfoDataHit::k_isHitPlayerBullet;
igMetaField *beModelCtrlInfoDataHit::k_isHitEnemyBullet;
igMetaField *beModelCtrlInfoDataHit::k_hitBulletAABoxList;
igMetaField *beModelCtrlInfoDataHit::k_isHitPlayerTalk;

igMetaObject *beModelCtrlInfoDataHit::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoDataHit::retrieveVTablePointer()
{
    beModelCtrlInfoDataHit temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoDataHit::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoDataHit::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAABoxList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoDataHit",
        sizeof(beModelCtrlInfoDataHit),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlInfoDataHit::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isHitPlayerBullet", "_isHitEnemyBullet", "_hitBulletAABoxList", "_isHitPlayerTalk" };
    static igMetaField **enumStorage[] = { &k_isHitPlayerBullet, &k_isHitEnemyBullet, &k_hitBulletAABoxList, &k_isHitPlayerTalk };
    static int offsets[] = { 16, 17, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("HIT");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAABoxList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

