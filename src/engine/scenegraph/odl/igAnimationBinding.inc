namespace Gap {
namespace Sg {

igAnimationBinding *igAnimationBinding::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimationBinding *)_Meta->createInstance(pool);
}

igMetaObject *igAnimationBinding::_Meta;
igMetaField *igAnimationBinding::k_hierarchy;
igMetaField *igAnimationBinding::k_boneTrackIdxArray;
igMetaField *igAnimationBinding::k_bindCount;
igMetaField *igAnimationBinding::k_chainSwapList;
igMetaField *igAnimationBinding::k_reflectTrack;

igMetaObject *igAnimationBinding::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationBinding::retrieveVTablePointer()
{
    igAnimationBinding temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationBinding::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationBinding::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationHierarchy::arkRegister, igIntList::arkRegister, igBitMask::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationBinding",
        sizeof(igAnimationBinding),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationBinding::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_hierarchy", "_boneTrackIdxArray", "_bindCount", "_chainSwapList", "_reflectTrack" };
    static igMetaField **enumStorage[] = { &k_hierarchy, &k_boneTrackIdxArray, &k_bindCount, &k_chainSwapList, &k_reflectTrack };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimationHierarchy::getClassTypeLazy();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igIntMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igBitMask::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
