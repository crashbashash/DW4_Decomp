namespace Gap {
namespace Bec {

igMetaObject *beGeneraterInfoWork::_Meta;
igMetaField *beGeneraterInfoWork::k_isSystemFreeze;
igMetaField *beGeneraterInfoWork::k_isFreeze;
igMetaField *beGeneraterInfoWork::k_playerCount;
igMetaField *beGeneraterInfoWork::k_nokoriKazu;
igMetaField *beGeneraterInfoWork::k_enemyRamList;
igMetaField *beGeneraterInfoWork::k_genePoint;
igMetaField *beGeneraterInfoWork::k_geneEnemyName;
igMetaField *beGeneraterInfoWork::k_geneEnemyRecNo;
igMetaField *beGeneraterInfoWork::k_geneEnemyMHp;

beGeneraterInfoWork *beGeneraterInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beGeneraterInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beGeneraterInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGeneraterInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterInfoWork::retrieveVTablePointer()
{
    beGeneraterInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoRamList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beGeneraterInfoWork",
        sizeof(beGeneraterInfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGeneraterInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isSystemFreeze", "_isFreeze", "_playerCount", "_nokoriKazu", "_enemyRamList", "_genePoint", "_geneEnemyName", "_geneEnemyRecNo", "_geneEnemyMHp" };
    static igMetaField **enumStorage[] = { &k_isSystemFreeze, &k_isFreeze, &k_playerCount, &k_nokoriKazu, &k_enemyRamList, &k_genePoint, &k_geneEnemyName, &k_geneEnemyRecNo, &k_geneEnemyMHp };
    static int offsets[] = { 8, 9, 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beBaseInfoRamList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

