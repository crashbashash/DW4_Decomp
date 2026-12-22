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
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igActor::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igActor::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igAnimationSystem::arkRegister, Gap::Sg::igAppearance::arkRegister, Gap::Sg::igAnimationDatabase::arkRegister, Gap::Sg::igAnimationModifierList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igActor",
        sizeof(igActor),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActor::arkRegisterInitialize() {
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_animationSystem", "_boneMatrixCacheArray", "_blendMatrixCacheArray", "_appearance", "_animationDatabase", "_modifierList", "_transform", "_forceActorCacheUse", "_actorCacheUsed", "_mvmWhenTraversed", "_inverseViewWhenTraversed", "_update", "_render" };
    static igMetaField **enumStorage[] = { &k_animationSystem, &k_boneMatrixCacheArray, &k_blendMatrixCacheArray, &k_appearance, &k_animationDatabase, &k_modifierList, &k_transform, &k_forceActorCacheUse, &k_actorCacheUsed, &k_mvmWhenTraversed, &k_inverseViewWhenTraversed, &k_update, &k_render };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 120, 121, 124, 188, 252, 253 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 13);
    {
        ::igObjectRefMetaField *metaField = (::igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igAnimationSystem::getClassTypeLazy();
    }
    {
        ::igMemoryRefMetaField *metaField = (::igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_memType = (int)Gap::Math::igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        ::igMemoryRefMetaField *metaField = (::igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_memType = (int)Gap::Math::igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        ::igObjectRefMetaField *metaField = (::igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Sg::igAppearance::getClassTypeLazy();
    }
    {
        ::igObjectRefMetaField *metaField = (::igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Sg::igAnimationDatabase::getClassTypeLazy();
    }
    {
        ::igObjectRefMetaField *metaField = (::igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Sg::igAnimationModifierList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        Gap::Math::igMatrix44fMetaField *metaField = (Gap::Math::igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        ::igMetaField *metaField = (::igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_persistent = 0;
    }
    {
        ::igMetaField *metaField = (::igMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_persistent = 0;
    }
    {
        Gap::Math::igMatrix44fMetaField *metaField = (Gap::Math::igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        Gap::Math::igMatrix44fMetaField *metaField = (Gap::Math::igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                         igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        Gap::Core::igBoolMetaField *metaField = (Gap::Core::igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        Gap::Core::igBoolMetaField *metaField = (Gap::Core::igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
