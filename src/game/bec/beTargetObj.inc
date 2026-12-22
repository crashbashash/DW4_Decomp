namespace Gap {
namespace Bec {

igMetaObject *beTargetObj::_Meta;
igMetaField *beTargetObj::k_playerPosList;
igMetaField *beTargetObj::k_playerRamNoList;
igMetaField *beTargetObj::k_enemyPosList;

beTargetObj *beTargetObj::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beTargetObj *)_Meta->createInstance(pool);
}

igMetaObject *beTargetObj::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beTargetObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTargetObj::retrieveVTablePointer()
{
    beTargetObj temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTargetObj::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTargetObj::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVec3fList::arkRegister, igIntList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beTargetObj",
        sizeof(beTargetObj),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTargetObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_playerPosList", "_playerRamNoList", "_enemyPosList" };
    static igMetaField **enumStorage[] = { &k_playerPosList, &k_playerRamNoList, &k_enemyPosList };
    static int offsets[] = { 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

