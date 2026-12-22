namespace Gap {
namespace Sg {

igCompileTraversal *igCompileTraversal::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCompileTraversal *)_Meta->createInstance(pool);
}

igMetaObject *igCompileTraversal::_Meta;
igMetaField *igCompileTraversal::k_mvmList;
igMetaField *igCompileTraversal::k_xformInfoList;
igMetaField *igCompileTraversal::k_moList;
igMetaField *igCompileTraversal::k_containsShader;
igMetaField *igCompileTraversal::k_bound;
igMetaField *igCompileTraversal::k_transformList;
igMetaField *igCompileTraversal::k_isSkin;
igMetaField *igCompileTraversal::k_environmentShader2List;
igMetaField *igCompileTraversal::k_bmpaList;
igMetaField *igCompileTraversal::k_jointChainCount;
igMetaField *igCompileTraversal::k_jointBaseMvmIndex;
igMetaField *igCompileTraversal::k_currentBoneIndex;

igMetaObject *igCompileTraversal::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompileTraversal::retrieveVTablePointer()
{
    igCompileTraversal temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompileTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompileTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixAttrList::arkRegister, igCompiledTransformList::arkRegister, igNonRefCountedMatrixObjectList::arkRegister, igAABox::arkRegister, igNonRefCountedTransformList::arkRegister, igEnvironmentMapShader2List::arkRegister, igBlendMatrixPaletteAttrList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCommonTraversal::arkRegisterInternal,
        igCommonTraversal::getClassMeta,
        getClassMetaSafe,
        "igCompileTraversal",
        sizeof(igCompileTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igCompileTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_mvmList", "_xformInfoList", "_moList", "_containsShader", "_bound", "_transformList", "_isSkin", "_environmentShader2List", "_bmpaList", "_jointChainCount", "_jointBaseMvmIndex", "_currentBoneIndex" };
    static igMetaField **enumStorage[] = { &k_mvmList, &k_xformInfoList, &k_moList, &k_containsShader, &k_bound, &k_transformList, &k_isSkin, &k_environmentShader2List, &k_bmpaList, &k_jointChainCount, &k_jointBaseMvmIndex, &k_currentBoneIndex };
    static int offsets[] = { 472, 476, 480, 484, 488, 492, 496, 500, 504, 508, 512, 516 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igModelViewMatrixAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCompiledTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igNonRefCountedMatrixObjectList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igAABox::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igNonRefCountedTransformList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igEnvironmentMapShader2List::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igBlendMatrixPaletteAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igCompileTraversal::arkRegisterUser() {
    userRegister();
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igCompileTraversal::_classDestructor()
{
    userUnregister();
}
}
}
