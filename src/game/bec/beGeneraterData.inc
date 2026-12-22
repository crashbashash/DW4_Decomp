namespace Gap {
namespace Bec {

igMetaObject *beGeneraterData::_Meta;
igMetaField *beGeneraterData::k_pos;
igMetaField *beGeneraterData::k_genePosIsGlobal;
igMetaField *beGeneraterData::k_genePosList;
igMetaField *beGeneraterData::k_geneRotYRadianList;
igMetaField *beGeneraterData::k_geneEnemyId;
igMetaField *beGeneraterData::k_geneEnemySeq;
igMetaField *beGeneraterData::k_startModeStr;
igMetaField *beGeneraterData::k_startData;
igMetaField *beGeneraterData::k_fillModeStr;
igMetaField *beGeneraterData::k_fillData;
igMetaField *beGeneraterData::k_callLua;
igMetaField *beGeneraterData::k_playerDataList;

igMetaObject *beGeneraterData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterData::retrieveVTablePointer()
{
    beGeneraterData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beGeneraterData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beGeneraterData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igVec3fList::arkRegister, Gap::Core::igFloatList::arkRegister, Gap::Bec::beGeneraterPlayerDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beGeneraterData",
        sizeof(beGeneraterData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGeneraterData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pos", "_genePosIsGlobal", "_genePosList", "_geneRotYRadianList", "_geneEnemyId", "_geneEnemySeq", "_startModeStr", "_startData", "_fillModeStr", "_fillData", "_callLua", "_playerDataList" };
    static igMetaField **enumStorage[] = { &k_pos, &k_genePosIsGlobal, &k_genePosList, &k_geneRotYRadianList, &k_geneEnemyId, &k_geneEnemySeq, &k_startModeStr, &k_startData, &k_fillModeStr, &k_fillData, &k_callLua, &k_playerDataList };
    static int offsets[] = { 12, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Math::igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beGeneraterPlayerDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

