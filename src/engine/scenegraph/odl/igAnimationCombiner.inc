namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombiner::_Meta;
igMetaField *igAnimationCombiner::k_boneInfoListList;
igMetaField *igAnimationCombiner::k_boneInfoListBase;
igMetaField *igAnimationCombiner::k_animationStateList;
igMetaField *igAnimationCombiner::k_resultQuaternionArray;
igMetaField *igAnimationCombiner::k_animationCacheMatrixArray;
igMetaField *igAnimationCombiner::k_cacheTime;
igMetaField *igAnimationCombiner::k_cacheValid;
igMetaField *igAnimationCombiner::k_hierarchyUpdated;
igMetaField *igAnimationCombiner::k_boneMatrixArray;
igMetaField *igAnimationCombiner::k_blendMatrixArray;
igMetaField *igAnimationCombiner::k_animationStateTime;
igMetaField *igAnimationCombiner::k_lastCleanStatesTime;
igMetaField *igAnimationCombiner::k_cleanStatesTimeThreshold;
igMetaField *igAnimationCombiner::k_cleanStatesTransitionMargin;

igMetaObject *igAnimationCombiner::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombiner::retrieveVTablePointer()
{
    igAnimationCombiner temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationCombiner::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombiner::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationCombinerBoneInfoListList::arkRegister, igIntList::arkRegister, igAnimationStateList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAnimationSystem::arkRegisterInternal,
        igAnimationSystem::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombiner",
        sizeof(igAnimationCombiner),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igAnimationCombiner::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneInfoListList", "_boneInfoListBase", "_animationStateList", "_resultQuaternionArray", "_animationCacheMatrixArray", "_cacheTime", "_cacheValid", "_hierarchyUpdated", "_boneMatrixArray", "_blendMatrixArray", "_animationStateTime", "_lastCleanStatesTime", "_cleanStatesTimeThreshold", "_cleanStatesTransitionMargin" };
    static igMetaField **enumStorage[] = { &k_boneInfoListList, &k_boneInfoListBase, &k_animationStateList, &k_resultQuaternionArray, &k_animationCacheMatrixArray, &k_cacheTime, &k_cacheValid, &k_hierarchyUpdated, &k_boneMatrixArray, &k_blendMatrixArray, &k_animationStateTime, &k_lastCleanStatesTime, &k_cleanStatesTimeThreshold, &k_cleanStatesTransitionMargin };
    static int offsets[] = { 48, 52, 56, 60, 64, 72, 80, 81, 84, 88, 16, 24, 32, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimationCombinerBoneInfoListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAnimationStateList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_memType = igVec4fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(-1);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(100000000);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(16700000);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igAnimationCombiner::arkRegisterUser()
{
    userRegister();
}

void igAnimationCombiner::_classDestructor()
{
    userUnregister();
}
}
}
