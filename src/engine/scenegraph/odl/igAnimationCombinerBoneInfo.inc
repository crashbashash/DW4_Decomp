namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombinerBoneInfo::_Meta;
igMetaField *igAnimationCombinerBoneInfo::k_animationState;
igMetaField *igAnimationCombinerBoneInfo::k_transformSource;
igMetaField *igAnimationCombinerBoneInfo::k_constantQuaternion;
igMetaField *igAnimationCombinerBoneInfo::k_constantTranslation;
igMetaField *igAnimationCombinerBoneInfo::k_priority;
igMetaField *igAnimationCombinerBoneInfo::k_useAnimationTranslation;
igMetaField *igAnimationCombinerBoneInfo::k_lastKeyframe;
igMetaField *igAnimationCombinerBoneInfo::k_reflect;

igAnimationCombinerBoneInfo *igAnimationCombinerBoneInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimationCombinerBoneInfo *)_Meta->createInstance(pool);
}

igMetaObject *igAnimationCombinerBoneInfo::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombinerBoneInfo::retrieveVTablePointer()
{
    igAnimationCombinerBoneInfo temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igAnimationCombinerBoneInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombinerBoneInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationState::arkRegister, igTransformSource::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombinerBoneInfo",
        sizeof(igAnimationCombinerBoneInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationCombinerBoneInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_animationState", "_transformSource", "_constantQuaternion", "_constantTranslation", "_priority", "_useAnimationTranslation", "_lastKeyframe", "_reflect" };
    static igMetaField **enumStorage[] = { &k_animationState, &k_transformSource, &k_constantQuaternion, &k_constantTranslation, &k_priority, &k_useAnimationTranslation, &k_lastKeyframe, &k_reflect };
    static int offsets[] = { 12, 16, 20, 36, 48, 52, 8, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimationState::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByReference;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTransformSource::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByReference;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
