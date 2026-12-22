namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoWork::_Meta;
igMetaField *beModelCtrlInfoWork::k_mHp;
igMetaField *beModelCtrlInfoWork::k_hp;
igMetaField *beModelCtrlInfoWork::k_recNo;
igMetaField *beModelCtrlInfoWork::k_seqCodeName;
igMetaField *beModelCtrlInfoWork::k_comData;
igMetaField *beModelCtrlInfoWork::k_comIndex;
igMetaField *beModelCtrlInfoWork::k_comLabelCount;
igMetaField *beModelCtrlInfoWork::k_labelSeqList;
igMetaField *beModelCtrlInfoWork::k_labelNameList;
igMetaField *beModelCtrlInfoWork::k_labelOffsetList;
igMetaField *beModelCtrlInfoWork::k_luaBHit;
igMetaField *beModelCtrlInfoWork::k_luaWHit;
igMetaField *beModelCtrlInfoWork::k_luaFHit;
igMetaField *beModelCtrlInfoWork::k_ctrlSt0;
igMetaField *beModelCtrlInfoWork::k_ctrlSt1;
igMetaField *beModelCtrlInfoWork::k_isOnCtrl;
igMetaField *beModelCtrlInfoWork::k_isOnFreeze;
igMetaField *beModelCtrlInfoWork::k_pdMoveDataList;
igMetaField *beModelCtrlInfoWork::k_wCheckName;
igMetaField *beModelCtrlInfoWork::k_aI;
igMetaField *beModelCtrlInfoWork::k_aIHOffsetY;
igMetaField *beModelCtrlInfoWork::k_targetMode;
igMetaField *beModelCtrlInfoWork::k_targetKind;
igMetaField *beModelCtrlInfoWork::k_targetSpc1;
igMetaField *beModelCtrlInfoWork::k_targetPos;
igMetaField *beModelCtrlInfoWork::k_keyInput;
igMetaField *beModelCtrlInfoWork::k_keyEventName;
igMetaField *beModelCtrlInfoWork::k_isHitCheck;
igMetaField *beModelCtrlInfoWork::k_mutekiCount;
igMetaField *beModelCtrlInfoWork::k_targetDirection;
igMetaField *beModelCtrlInfoWork::k_directionLimiter;
igMetaField *beModelCtrlInfoWork::k_direction;
igMetaField *beModelCtrlInfoWork::k_svLODHighRange;
igMetaField *beModelCtrlInfoWork::k_isPosLock;
igMetaField *beModelCtrlInfoWork::k_posLockNode;
igMetaField *beModelCtrlInfoWork::k_posLockTrc;
igMetaField *beModelCtrlInfoWork::k_posLockModelName;
igMetaField *beModelCtrlInfoWork::k_posLockBoneName;
igMetaField *beModelCtrlInfoWork::k_posLockOffset;
igMetaField *beModelCtrlInfoWork::k_moveObjectList;
igMetaField *beModelCtrlInfoWork::k_rideOnData;
igMetaField *beModelCtrlInfoWork::k_debugHitBoxNode;
igMetaField *beModelCtrlInfoWork::k_hitBody;
igMetaField *beModelCtrlInfoWork::k_isWallCheck;
igMetaField *beModelCtrlInfoWork::k_isFloorCheck;
igMetaField *beModelCtrlInfoWork::k_isFallCheck;
igMetaField *beModelCtrlInfoWork::k_hitParentName;
igMetaField *beModelCtrlInfoWork::k_hitParentRamNo;
igMetaField *beModelCtrlInfoWork::k_subCommand;
igMetaField *beModelCtrlInfoWork::k_baseAABox;

beModelCtrlInfoWork *beModelCtrlInfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlInfoWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoWork::retrieveVTablePointer()
{
    beModelCtrlInfoWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beModelCtrlInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beDataObjInt::arkRegister, Gap::Bec::beModelCtrlData::arkRegister, Gap::Core::igStringRefList::arkRegister, Gap::Core::igIntList::arkRegister, Gap::Core::igFloatList::arkRegister, Gap::Bec::beModelCtrlInfoAI::arkRegister, Gap::Bec::beModelCtrlNode2::arkRegister, Gap::Bec::beModelCtrlInfoDataTrc::arkRegister, Gap::Bec::beModelCtrlMoveObjectList::arkRegister, Gap::Bec::beModelCtrlInfoRideOn::arkRegister, Gap::Sg::igGroup::arkRegister, Gap::Bec::beModelCtrlInfoHitBody::arkRegister, Gap::Bec::beModelCtrlSubCom::arkRegister, Gap::Math::igAABox::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoWork",
        sizeof(beModelCtrlInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_mHp", "_hp", "_recNo", "_seqCodeName", "_comData", "_comIndex", "_comLabelCount", "_labelSeqList", "_labelNameList", "_labelOffsetList", "_luaBHit", "_luaWHit", "_luaFHit", "_ctrlSt0", "_ctrlSt1", "_isOnCtrl", "_isOnFreeze", "_pdMoveDataList", "_wCheckName", "_aI", "_aIHOffsetY", "_targetMode", "_targetKind", "_targetSpc1", "_targetPos", "_keyInput", "_keyEventName", "_isHitCheck", "_mutekiCount", "_targetDirection", "_directionLimiter", "_direction", "_svLODHighRange", "_isPosLock", "_posLockNode", "_posLockTrc", "_posLockModelName", "_posLockBoneName", "_posLockOffset", "_moveObjectList", "_rideOnData", "_debugHitBoxNode", "_hitBody", "_isWallCheck", "_isFloorCheck", "_isFallCheck", "_hitParentName", "_hitParentRamNo", "_subCommand", "_baseAABox" };
    static igMetaField **enumStorage[] = { &k_mHp, &k_hp, &k_recNo, &k_seqCodeName, &k_comData, &k_comIndex, &k_comLabelCount, &k_labelSeqList, &k_labelNameList, &k_labelOffsetList, &k_luaBHit, &k_luaWHit, &k_luaFHit, &k_ctrlSt0, &k_ctrlSt1, &k_isOnCtrl, &k_isOnFreeze, &k_pdMoveDataList, &k_wCheckName, &k_aI, &k_aIHOffsetY, &k_targetMode, &k_targetKind, &k_targetSpc1, &k_targetPos, &k_keyInput, &k_keyEventName, &k_isHitCheck, &k_mutekiCount, &k_targetDirection, &k_directionLimiter, &k_direction, &k_svLODHighRange, &k_isPosLock, &k_posLockNode, &k_posLockTrc, &k_posLockModelName, &k_posLockBoneName, &k_posLockOffset, &k_moveObjectList, &k_rideOnData, &k_debugHitBoxNode, &k_hitBody, &k_isWallCheck, &k_isFloorCheck, &k_isFallCheck, &k_hitParentName, &k_hitParentRamNo, &k_subCommand, &k_baseAABox };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 69, 72, 76, 80, 84, 88, 92, 96, 100, 112, 116, 120, 124, 128, 140, 152, 164, 168, 172, 176, 180, 184, 188, 200, 204, 208, 212, 216, 217, 218, 220, 224, 228, 232 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 50);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beDataObjInt::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beDataObjInt::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(0);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Core::igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlInfoAI::getClassTypeLazy();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 22);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 23);
        metaField->setDefault(0);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 28);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 32);
        metaField->setDefault(-1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 34);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlNode2::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 35);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlInfoDataTrc::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 39);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlMoveObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 40);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlInfoRideOn::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 41);
        metaField->_metaObject = (int)Gap::Sg::igGroup::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 42);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlInfoHitBody::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 43);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 44);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 45);
        metaField->setDefault(1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 46);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 47);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 48);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlSubCom::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 49);
        metaField->_metaObject = (int)Gap::Math::igAABox::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

