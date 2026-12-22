namespace Gap {
namespace Bec {

igMetaObject *beSystem::_Meta;
igMetaField *beSystem::k_isShutDown;
igMetaField *beSystem::k_svWorldTimeL;
igMetaField *beSystem::k_frameTimeL;
igMetaField *beSystem::k_frameTimeF;
igMetaField *beSystem::k_isActive;
igMetaField *beSystem::k_isFirstTime;
igMetaField *beSystem::k_isFrameSkip;
igMetaField *beSystem::k_random;
igMetaField *beSystem::k_readFileList;
igMetaField *beSystem::k_stageName;
igMetaField *beSystem::k_nextStage;
igMetaField *beSystem::k_isStageLoop;
igMetaField *beSystem::k_bootDirectory;
igMetaField *beSystem::k_globalStrObj;
igMetaField *beSystem::k_discErrInfos;
igMetaField *beSystem::k_viewerScene;
igMetaField *beSystem::k_dvdStat;
igMetaField *beSystem::k_execDvdErr;
igMetaField *beSystem::k_isDvdErr;
igMetaField *beSystem::k_isNowFreeze;
igMetaField *beSystem::k_isNowPadEnable;
igMetaField *beSystem::k_isResetEnable;
igMetaField *beSystem::k_isResetNow;
igMetaField *beSystem::k_isResetLast;
igMetaField *beSystem::k_isResetRelease;
igMetaField *beSystem::k_isSResetEnable;

beSystem *beSystem::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSystem *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSystem::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSystem::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSystem::retrieveVTablePointer()
{
    beSystem temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beSystem::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSystem::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Utils::igRandomNumber::arkRegister, Gap::Core::igStringRefList::arkRegister, Gap::Core::igDirectory::arkRegister, Gap::Core::igStringObj::arkRegister, Gap::Core::igInfoList::arkRegister, Gap::Sg::igGroup::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSystem",
        sizeof(beSystem),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSystem::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isShutDown", "_svWorldTimeL", "_frameTimeL", "_frameTimeF", "_isActive", "_isFirstTime", "_isFrameSkip", "_random", "_readFileList", "_stageName", "_nextStage", "_isStageLoop", "_bootDirectory", "_globalStrObj", "_discErrInfos", "_viewerScene", "_dvdStat", "_execDvdErr", "_isDvdErr", "_isNowFreeze", "_isNowPadEnable", "_isResetEnable", "_isResetNow", "_isResetLast", "_isResetRelease", "_isSResetEnable" };
    static igMetaField **enumStorage[] = { &k_isShutDown, &k_svWorldTimeL, &k_frameTimeL, &k_frameTimeF, &k_isActive, &k_isFirstTime, &k_isFrameSkip, &k_random, &k_readFileList, &k_stageName, &k_nextStage, &k_isStageLoop, &k_bootDirectory, &k_globalStrObj, &k_discErrInfos, &k_viewerScene, &k_dvdStat, &k_execDvdErr, &k_isDvdErr, &k_isNowFreeze, &k_isNowPadEnable, &k_isResetEnable, &k_isResetNow, &k_isResetLast, &k_isResetRelease, &k_isSResetEnable };
    static int offsets[] = { 16, 24, 32, 40, 44, 45, 46, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 93, 94, 95, 96, 97, 98, 99 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 26);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Utils::igRandomNumber::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Core::igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->setDefault(0);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Core::igDirectory::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Core::igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_metaObject = (int)Gap::Core::igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Sg::igGroup::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

