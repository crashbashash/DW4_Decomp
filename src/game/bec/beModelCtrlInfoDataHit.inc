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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlInfoDataHit::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoDataHit::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igAABoxList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoDataHit",
        sizeof(beModelCtrlInfoDataHit),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlInfoDataHit::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isHitPlayerBullet", "_isHitEnemyBullet", "_hitBulletAABoxList", "_isHitPlayerTalk" };
    static igMetaField **enumStorage[] = { &k_isHitPlayerBullet, &k_isHitEnemyBullet, &k_hitBulletAABoxList, &k_isHitPlayerTalk };
    static int offsets[] = { 16, 17, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("HIT");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Math::igAABoxList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

