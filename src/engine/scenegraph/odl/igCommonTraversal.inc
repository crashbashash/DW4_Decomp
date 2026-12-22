namespace Gap {
namespace Sg {

igMetaObject *igCommonTraversal::_Meta;
igMetaField *igCommonTraversal::k_attrStack;
igMetaField *igCommonTraversal::k_transformStack;
igMetaField *igCommonTraversal::k_vc;
igMetaField *igCommonTraversal::k_capabilityManager;
igMetaField *igCommonTraversal::k_defaultManager;
igMetaField *igCommonTraversal::k_flushedAttrs;
igMetaField *igCommonTraversal::k_sorter;
igMetaField *igCommonTraversal::k_matrixPool;
igMetaField *igCommonTraversal::k_timePool;
igMetaField *igCommonTraversal::k_blendMatrixPool;
igMetaField *igCommonTraversal::k_texMatPool;
igMetaField *igCommonTraversal::k_vertexBlendMatListPool;
igMetaField *igCommonTraversal::k_matrixObjectPool;
igMetaField *igCommonTraversal::k_projectionMatrixPool;
igMetaField *igCommonTraversal::k_viewMat;
igMetaField *igCommonTraversal::k_viewMatInv;
igMetaField *igCommonTraversal::k_modeMask;
igMetaField *igCommonTraversal::k_matrixOptimization;
igMetaField *igCommonTraversal::k_normalizeNormalsEnable;
igMetaField *igCommonTraversal::k_timeStack;
igMetaField *igCommonTraversal::k_matrixObjectList;
igMetaField *igCommonTraversal::k_timeLongBuf;
igMetaField *igCommonTraversal::k_timeBuffered;
igMetaField *igCommonTraversal::k_boneMatrixPaletteList;
igMetaField *igCommonTraversal::k_blendMatrixPaletteList;
igMetaField *igCommonTraversal::k_blendMatrixPaletteLengths;
igMetaField *igCommonTraversal::k_segmentOverrideNames;
igMetaField *igCommonTraversal::k_segmentOverrideStacks;
igMetaField *igCommonTraversal::k_blendMatricesAttrPool;
igMetaField *igCommonTraversal::k_projMat;
igMetaField *igCommonTraversal::k_defaultTimeAttr;
igMetaField *igCommonTraversal::k_jointChainCount;
igMetaField *igCommonTraversal::k_jointMvmBase;
igMetaField *igCommonTraversal::k_jointMvmInverseBase;
igMetaField *igCommonTraversal::k_jointGraphRootTraversed;
igTraversalFunctionList *igCommonTraversal::travProcs;

igMetaObject *igCommonTraversal::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = (igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData)));
    }
    return _Meta;
}

igMetaObject *igCommonTraversal::getClassTypeSafe()
{
    igMetaObject *g = _Meta;
    if (!g || ((g->_validity & 4) != 0) == false)
        arkRegister();
    return _Meta;
}

void *igCommonTraversal::retrieveVTablePointer()
{
    igCommonTraversal temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCommonTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCommonTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrStackManager::arkRegister, igTransformStack::arkRegister, igVisualContext::arkRegister, igCapabilityManager::arkRegister, igAttrDefaultManager::arkRegister, igNonRefCountedAttrList::arkRegister, igSorter::arkRegister, igModelViewMatrixAttrPool::arkRegister, igTimeAttrPool::arkRegister, igVertexBlendMatrixAttrPool::arkRegister, igTextureMatrixAttrPool::arkRegister, igVertexBlendMatrixListAttrPool::arkRegister, igMatrixObjectPool::arkRegister, igProjectionMatrixAttrPool::arkRegister, igMatrixOptStateAttr::arkRegister, igNormalizeNormalsStateAttr::arkRegister, igLongStack::arkRegister, igNonRefCountedMatrixObjectList::arkRegister, igNonRefCountedTransformList::arkRegister, igIntList::arkRegister, igStringObjList::arkRegister, igNodeListList::arkRegister, igBlendMatricesAttrPool::arkRegister, igTimeAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTraversal::arkRegisterInternal,
        igTraversal::getClassMeta,
        getClassMetaSafe,
        "igCommonTraversal",
        sizeof(igCommonTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igCommonTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrStack", "_transformStack", "_vc", "_capabilityManager", "_defaultManager", "_flushedAttrs", "_sorter", "_matrixPool", "_timePool", "_blendMatrixPool", "_texMatPool", "_vertexBlendMatListPool", "_matrixObjectPool", "_projectionMatrixPool", "_viewMat", "_viewMatInv", "_modeMask", "_matrixOptimization", "_normalizeNormalsEnable", "_timeStack", "_matrixObjectList", "_timeLongBuf", "_timeBuffered", "_boneMatrixPaletteList", "_blendMatrixPaletteList", "_blendMatrixPaletteLengths", "_segmentOverrideNames", "_segmentOverrideStacks", "_blendMatricesAttrPool", "_projMat", "_defaultTimeAttr", "_jointChainCount", "_jointMvmBase", "_jointMvmInverseBase", "_jointGraphRootTraversed" };
    static igMetaField **enumStorage[] = { &k_attrStack, &k_transformStack, &k_vc, &k_capabilityManager, &k_defaultManager, &k_flushedAttrs, &k_sorter, &k_matrixPool, &k_timePool, &k_blendMatrixPool, &k_texMatPool, &k_vertexBlendMatListPool, &k_matrixObjectPool, &k_projectionMatrixPool, &k_viewMat, &k_viewMatInv, &k_modeMask, &k_matrixOptimization, &k_normalizeNormalsEnable, &k_timeStack, &k_matrixObjectList, &k_timeLongBuf, &k_timeBuffered, &k_boneMatrixPaletteList, &k_blendMatrixPaletteList, &k_blendMatrixPaletteLengths, &k_segmentOverrideNames, &k_segmentOverrideStacks, &k_blendMatricesAttrPool, &k_projMat, &k_defaultTimeAttr, &k_jointChainCount, &k_jointMvmBase, &k_jointMvmInverseBase, &k_jointGraphRootTraversed };
    static int offsets[] = { 52, 56, 60, 32, 36, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 164, 228, 232, 236, 240, 244, 40, 48, 248, 252, 256, 260, 264, 268, 272, 336, 340, 344, 408, 49 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 35);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrStackManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTransformStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igCapabilityManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igAttrDefaultManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igSorter::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igModelViewMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igTimeAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igVertexBlendMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igTextureMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igVertexBlendMatrixListAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igMatrixObjectPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igProjectionMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igMatrixOptStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igNormalizeNormalsStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igLongStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igNonRefCountedMatrixObjectList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_metaObject = igNonRefCountedTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_metaObject = igNonRefCountedTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = igNodeListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 28);
        metaField->_metaObject = igBlendMatricesAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 30);
        metaField->_metaObject = igTimeAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 33);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 34);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igCommonTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igCommonTraversal::_classDestructor()
{
    userUnregister();
}
}
}

