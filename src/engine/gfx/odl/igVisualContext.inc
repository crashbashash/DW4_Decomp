namespace Gap {
namespace Gfx {

igMetaObject *igVisualContext::_Meta;
igMetaField *igVisualContext::k_contextIndex;
igMetaField *igVisualContext::k_timer;
igMetaField *igVisualContext::k_showFrameRate;
igMetaField *igVisualContext::k_commandLineFrameRate;
igMetaField *igVisualContext::k_primitiveCount;
igMetaField *igVisualContext::k_frameStartTime;
igMetaField *igVisualContext::k_blendMatricesCount;
igMetaField *igVisualContext::k_blendIndex;
igMetaField *igVisualContext::k_inverseTranspose;
igMetaField *igVisualContext::k_blendMatrices;
igMetaField *igVisualContext::k_inverseTransposeCount;
igMetaField *igVisualContext::k_renderingTime;
igMetaField *igVisualContext::k_scissorType;
igMetaField *igVisualContext::k_viewMatrixHint;
igMetaField *igVisualContext::k_viewMatrixInverse;
igMetaField *igVisualContext::k_viewMatrixDirty;
igMetaField *igVisualContext::k_vertexArray2;
igMetaField *igVisualContext::k_customStates;
igMetaField *igVisualContext::k_customFields;
igMetaField *igVisualContext::k_ditherState;
igMetaField *igVisualContext::k_driverDataMemoryPool;
igMetaField *igVisualContext::k_vertexMemoryPool;
igMetaField *igVisualContext::k_internalMemoryPool;
igMetaField *igVisualContext::k_temporaryMemoryPool;
igMetaField *igVisualContext::k_imageMemoryPool;
igMetaField *igVisualContext::k_textureMemoryPool;
igMetaField *igVisualContext::k_statisticsMemoryPool;
igMetaField *igVisualContext::k_listMemoryPool;

igVisualContext *igVisualContext::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVisualContext *)_Meta->createInstance(pool);
}

igMetaObject *igVisualContext::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVisualContext::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igVisualContext::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVisualContext::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTimer::arkRegister, igVertexArray2::arkRegister, igCustomStateCollectionList::arkRegister, igCustomStateFieldList::arkRegister, igMemoryPool::arkRegister, 0 };

    _libIGGfx_Init();
    return igArkRegister(
        true,
        &_Meta,
        igContext::arkRegisterInternal,
        igContext::getClassMeta,
        getClassMetaSafe,
        "igVisualContext",
        sizeof(igVisualContext),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVisualContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefArrayMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_contextIndex", "_timer", "_showFrameRate", "_commandLineFrameRate", "_primitiveCount", "_frameStartTime", "_blendMatricesCount", "_blendIndex", "_inverseTranspose", "_blendMatrices", "_inverseTransposeCount", "_renderingTime", "_scissorType", "_viewMatrixHint", "_viewMatrixInverse", "_viewMatrixDirty", "_vertexArray2", "_customStates", "_customFields", "_ditherState", "_driverDataMemoryPool", "_vertexMemoryPool", "_internalMemoryPool", "_temporaryMemoryPool", "_imageMemoryPool", "_textureMemoryPool", "_statisticsMemoryPool", "_listMemoryPool" };
    static igMetaField **enumStorage[] = { &k_contextIndex, &k_timer, &k_showFrameRate, &k_commandLineFrameRate, &k_primitiveCount, &k_frameStartTime, &k_blendMatricesCount, &k_blendIndex, &k_inverseTranspose, &k_blendMatrices, &k_inverseTransposeCount, &k_renderingTime, &k_scissorType, &k_viewMatrixHint, &k_viewMatrixInverse, &k_viewMatrixDirty, &k_vertexArray2, &k_customStates, &k_customFields, &k_ditherState, &k_driverDataMemoryPool, &k_vertexMemoryPool, &k_internalMemoryPool, &k_temporaryMemoryPool, &k_imageMemoryPool, &k_textureMemoryPool, &k_statisticsMemoryPool, &k_listMemoryPool };
    static int offsets[] = { 20, 56, 60, 61, 64, 68, 72, 76, 80, 84, 88, 96, 104, 108, 172, 236, 240, 304, 308, 312, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 28);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTimer::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_SCISSOR_TYPE_GetMetaEnum;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igObjectRefArrayMetaField *metaField = (igObjectRefArrayMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igVertexArray2::getClassTypeLazy();
        metaField->_num = 16;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igCustomStateCollectionList::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igCustomStateFieldList::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2VisualContext::getClassMetaSafe;
}

igMemoryPool *igVisualContext::_driverDataMemoryPoolDefault;
igMemoryPool *igVisualContext::_vertexMemoryPoolDefault;
igMemoryPool *igVisualContext::_internalMemoryPoolDefault;
igMemoryPool *igVisualContext::_temporaryMemoryPoolDefault;
igMemoryPool *igVisualContext::_imageMemoryPoolDefault;
igMemoryPool *igVisualContext::_textureMemoryPoolDefault;
igMemoryPool *igVisualContext::_statisticsMemoryPoolDefault;
igMemoryPool *igVisualContext::_listMemoryPoolDefault;
}
}
