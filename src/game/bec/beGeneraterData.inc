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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beGeneraterData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVec3fList::arkRegister, igFloatList::arkRegister, beGeneraterPlayerDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beGeneraterData",
        sizeof(beGeneraterData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGeneraterData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pos", "_genePosIsGlobal", "_genePosList", "_geneRotYRadianList", "_geneEnemyId", "_geneEnemySeq", "_startModeStr", "_startData", "_fillModeStr", "_fillData", "_callLua", "_playerDataList" };
    static igMetaField **enumStorage[] = { &k_pos, &k_genePosIsGlobal, &k_genePosList, &k_geneRotYRadianList, &k_geneEnemyId, &k_geneEnemySeq, &k_startModeStr, &k_startData, &k_fillModeStr, &k_fillData, &k_callLua, &k_playerDataList };
    static int offsets[] = { 12, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beGeneraterPlayerDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

