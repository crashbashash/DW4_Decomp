namespace Gap {
namespace Sg {

igMetaObject *igActor::_Meta;
igMetaField *igActor::k_animationSystem;
igMetaField *igActor::k_boneMatrixCacheArray;
igMetaField *igActor::k_blendMatrixCacheArray;
igMetaField *igActor::k_appearance;
igMetaField *igActor::k_animationDatabase;
igMetaField *igActor::k_modifierList;
igMetaField *igActor::k_transform;
igMetaField *igActor::k_forceActorCacheUse;
igMetaField *igActor::k_actorCacheUsed;
igMetaField *igActor::k_mvmWhenTraversed;
igMetaField *igActor::k_inverseViewWhenTraversed;
igMetaField *igActor::k_update;
igMetaField *igActor::k_render;

igMetaObject *igActor::getClassTypeLazy()
{
    if (_Meta == 0) {
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igActor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActor::retrieveVTablePointer()
{
    igActor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igActor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActor::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationSystem::arkRegister, igAppearance::arkRegister, igAnimationDatabase::arkRegister, igAnimationModifierList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igActor",
        sizeof(igActor),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActor::arkRegisterInitialize() {
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_animationSystem", "_boneMatrixCacheArray", "_blendMatrixCacheArray", "_appearance", "_animationDatabase", "_modifierList", "_transform", "_forceActorCacheUse", "_actorCacheUsed", "_mvmWhenTraversed", "_inverseViewWhenTraversed", "_update", "_render" };
    static igMetaField **enumStorage[] = { &k_animationSystem, &k_boneMatrixCacheArray, &k_blendMatrixCacheArray, &k_appearance, &k_animationDatabase, &k_modifierList, &k_transform, &k_forceActorCacheUse, &k_actorCacheUsed, &k_mvmWhenTraversed, &k_inverseViewWhenTraversed, &k_update, &k_render };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 120, 121, 124, 188, 252, 253 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimationSystem::getClassTypeLazy();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAppearance::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igAnimationDatabase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igAnimationModifierList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMetaField *metaField = metaObject->getIndexedMetaField(start + 8);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
