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
        _Meta = ((igMetaObject *)igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData)));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCommonTraversal::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCommonTraversal::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igAttrStackManager::arkRegister, Gap::Sg::igTransformStack::arkRegister, Gap::Gfx::igVisualContext::arkRegister, Gap::Gfx::igCapabilityManager::arkRegister, Gap::Attrs::igAttrDefaultManager::arkRegister, Gap::Attrs::igNonRefCountedAttrList::arkRegister, Gap::Sg::igSorter::arkRegister, Gap::Sg::igModelViewMatrixAttrPool::arkRegister, Gap::Sg::igTimeAttrPool::arkRegister, Gap::Sg::igVertexBlendMatrixAttrPool::arkRegister, Gap::Sg::igTextureMatrixAttrPool::arkRegister, Gap::Sg::igVertexBlendMatrixListAttrPool::arkRegister, Gap::Sg::igMatrixObjectPool::arkRegister, Gap::Sg::igProjectionMatrixAttrPool::arkRegister, Gap::Attrs::igMatrixOptStateAttr::arkRegister, Gap::Attrs::igNormalizeNormalsStateAttr::arkRegister, Gap::Utils::igLongStack::arkRegister, Gap::Utils::igNonRefCountedMatrixObjectList::arkRegister, Gap::Sg::igNonRefCountedTransformList::arkRegister, Gap::Core::igIntList::arkRegister, Gap::Core::igStringObjList::arkRegister, Gap::Sg::igNodeListList::arkRegister, Gap::Sg::igBlendMatricesAttrPool::arkRegister, Gap::Attrs::igTimeAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igTraversal::arkRegisterInternal,
        Gap::Sg::igTraversal::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCommonTraversal",
        sizeof(igCommonTraversal),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)arkRegisterUser,
        regFunctions
    );
}

void igCommonTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrStack", "_transformStack", "_vc", "_capabilityManager", "_defaultManager", "_flushedAttrs", "_sorter", "_matrixPool", "_timePool", "_blendMatrixPool", "_texMatPool", "_vertexBlendMatListPool", "_matrixObjectPool", "_projectionMatrixPool", "_viewMat", "_viewMatInv", "_modeMask", "_matrixOptimization", "_normalizeNormalsEnable", "_timeStack", "_matrixObjectList", "_timeLongBuf", "_timeBuffered", "_boneMatrixPaletteList", "_blendMatrixPaletteList", "_blendMatrixPaletteLengths", "_segmentOverrideNames", "_segmentOverrideStacks", "_blendMatricesAttrPool", "_projMat", "_defaultTimeAttr", "_jointChainCount", "_jointMvmBase", "_jointMvmInverseBase", "_jointGraphRootTraversed" };
    static igMetaField **enumStorage[] = { &k_attrStack, &k_transformStack, &k_vc, &k_capabilityManager, &k_defaultManager, &k_flushedAttrs, &k_sorter, &k_matrixPool, &k_timePool, &k_blendMatrixPool, &k_texMatPool, &k_vertexBlendMatListPool, &k_matrixObjectPool, &k_projectionMatrixPool, &k_viewMat, &k_viewMatInv, &k_modeMask, &k_matrixOptimization, &k_normalizeNormalsEnable, &k_timeStack, &k_matrixObjectList, &k_timeLongBuf, &k_timeBuffered, &k_boneMatrixPaletteList, &k_blendMatrixPaletteList, &k_blendMatrixPaletteLengths, &k_segmentOverrideNames, &k_segmentOverrideStacks, &k_blendMatricesAttrPool, &k_projMat, &k_defaultTimeAttr, &k_jointChainCount, &k_jointMvmBase, &k_jointMvmInverseBase, &k_jointGraphRootTraversed };
    static int offsets[] = { 52, 56, 60, 32, 36, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 164, 228, 232, 236, 240, 244, 40, 48, 248, 252, 256, 260, 264, 268, 272, 336, 340, 344, 408, 49 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 35);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igAttrStackManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Sg::igTransformStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)igVisualContext::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)igCapabilityManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)igAttrDefaultManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Sg::igSorter::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Sg::igModelViewMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Sg::igTimeAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Sg::igVertexBlendMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Sg::igTextureMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Sg::igVertexBlendMatrixListAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Sg::igMatrixObjectPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Sg::igProjectionMatrixAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)igMatrixOptStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_metaObject = (int)igNormalizeNormalsStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Utils::igLongStack::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->_metaObject = (int)Gap::Utils::igNonRefCountedMatrixObjectList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 22);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 23);
        metaField->_metaObject = (int)Gap::Sg::igNonRefCountedTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 24);
        metaField->_metaObject = (int)Gap::Sg::igNonRefCountedTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 25);
        metaField->_metaObject = (int)igIntList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 26);
        metaField->_metaObject = (int)Gap::Core::igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 27);
        metaField->_metaObject = (int)igNodeListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 28);
        metaField->_metaObject = (int)Gap::Sg::igBlendMatricesAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 29);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 30);
        metaField->_metaObject = (int)igTimeAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 31);
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 32);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 33);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                                  igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 34);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    igMetaObject_AddExitCallback((int)_classDestructor);
}

void igCommonTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject_AddRegistrationCallback((int)registerClass);
}

void igCommonTraversal::_classDestructor()
{
    userUnregister();
}
}
}

igSmartPointer<igObject> *igSmartPointer_igMetaObjectList_Construct(igSmartPointer<igObject> *self)
{
    self->p = 0;
    return self;
}
