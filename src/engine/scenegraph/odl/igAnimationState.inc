namespace Gap {
namespace Sg {

igMetaObject *igAnimationState::_Meta;
igMetaField *igAnimationState::k_animation;
igMetaField *igAnimationState::k_combineMode;
igMetaField *igAnimationState::k_transitionMode;
igMetaField *igAnimationState::k_status;
igMetaField *igAnimationState::k_baseState;
igMetaField *igAnimationState::k_new;
igMetaField *igAnimationState::k_currentBlendRatio;
igMetaField *igAnimationState::k_localTime;
igMetaField *igAnimationState::k_baseTransitionTime;
igMetaField *igAnimationState::k_timeScale;
igMetaField *igAnimationState::k_timeBias;
igMetaField *igAnimationState::k_blendStartTime;
igMetaField *igAnimationState::k_blendStartRatio;
igMetaField *igAnimationState::k_blendRatioRange;
igMetaField *igAnimationState::k_blendDuration;
igMetaField *igAnimationState::k_animationStartTime;
igMetaField *igAnimationState::k_cachedCycleTime;
igMetaField *igAnimationState::k_cachedCycleNumber;
igMetaField *igAnimationState::k_cycleMatchTargetState;
igMetaField *igAnimationState::k_isCycleMatchTarget;
igMetaField *igAnimationState::k_cycleMatchDisable;
igMetaField *igAnimationState::k_manualCycleMatch;
igMetaField *igAnimationState::k_cycleMatchBaseDuration;
igMetaField *igAnimationState::k_cycleMatchDurationRange;
igMetaField *igAnimationState::k_cycleMatchTargetDuration;
igMetaField *igAnimationState::k_timeRequested;
}
}

static const char *g_igAnimationState_statusNames[] = {
    "kPlaying", "kPaused", "kAwaitingTransitionPoint", "kFinished",
};

static int g_igAnimationState_statusValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Sg {

igMetaEnum *igAnimationState::Status_Meta;

igMetaEnum *igAnimationState::getStatusMetaEnum() {
    if (Status_Meta == 0) {
        Status_Meta = igMetaEnum::createMetaEnum("Status", g_igAnimationState_statusNames, g_igAnimationState_statusValues, 4);
    }
    return Status_Meta;
}
}
}

static const char *g_igAnimationState_transitionModeNames[] = {
    "kEaseIn", "kEaseInReplace", "kEaseOut", "kManual",
    "kNone", "kEaseInReplaceAll",
};

static int g_igAnimationState_transitionModeValues[] = {
    0, 1, 2, 3, 4, 5,
};

namespace Gap {
namespace Sg {

igMetaEnum *igAnimationState::TransitionMode_Meta;

igMetaEnum *igAnimationState::getTransitionModeMetaEnum() {
    if (TransitionMode_Meta == 0) {
        TransitionMode_Meta = igMetaEnum::createMetaEnum("TransitionMode", g_igAnimationState_transitionModeNames, g_igAnimationState_transitionModeValues, 6);
    }
    return TransitionMode_Meta;
}
}
}

static const char *g_igAnimationState_combineModeNames[] = {
    "kOverride", "kBlend", "kTween",
};

static int g_igAnimationState_combineModeValues[] = {
    0, 1, 2,
};

namespace Gap {
namespace Sg {

igMetaEnum *igAnimationState::CombineMode_Meta;

igMetaEnum *igAnimationState::getCombineModeMetaEnum() {
    if (CombineMode_Meta == 0) {
        CombineMode_Meta = igMetaEnum::createMetaEnum("CombineMode", g_igAnimationState_combineModeNames, g_igAnimationState_combineModeValues, 3);
    }
    return CombineMode_Meta;
}

igAnimationState *igAnimationState::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimationState *)_Meta->createInstance(pool);
}

igMetaObject *igAnimationState::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationState::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationState::retrieveVTablePointer()
{
    igAnimationState temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igAnimationState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationState::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimation::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationState",
        sizeof(igAnimationState),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_animation", "_combineMode", "_transitionMode", "_status", "_baseState", "_new", "_currentBlendRatio", "_localTime", "_baseTransitionTime", "_timeScale", "_timeBias", "_blendStartTime", "_blendStartRatio", "_blendRatioRange", "_blendDuration", "_animationStartTime", "_cachedCycleTime", "_cachedCycleNumber", "_cycleMatchTargetState", "_isCycleMatchTarget", "_cycleMatchDisable", "_manualCycleMatch", "_cycleMatchBaseDuration", "_cycleMatchDurationRange", "_cycleMatchTargetDuration", "_timeRequested" };
    static igMetaField **enumStorage[] = { &k_animation, &k_combineMode, &k_transitionMode, &k_status, &k_baseState, &k_new, &k_currentBlendRatio, &k_localTime, &k_baseTransitionTime, &k_timeScale, &k_timeBias, &k_blendStartTime, &k_blendStartRatio, &k_blendRatioRange, &k_blendDuration, &k_animationStartTime, &k_cachedCycleTime, &k_cachedCycleNumber, &k_cycleMatchTargetState, &k_isCycleMatchTarget, &k_cycleMatchDisable, &k_manualCycleMatch, &k_cycleMatchBaseDuration, &k_cycleMatchDurationRange, &k_cycleMatchTargetDuration, &k_timeRequested };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 40, 48, 56, 64, 72, 80, 84, 88, 96, 104, 112, 120, 124, 125, 126, 128, 136, 144, 152 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 26);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimation::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByReference;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igAnimationState::getCombineModeMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igAnimationState::getTransitionModeMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igAnimationState::getStatusMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByReference;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(1.0f);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_persistent = 0;
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByReference;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
