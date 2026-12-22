namespace Gap {
namespace Sg {

igMetaObject *igEnbayaContextPool::_Meta;
igMetaField *igEnbayaContextPool::k_poolList;
igMetaField *igEnbayaContextPool::k_boneCountList;
igMetaField *igEnbayaContextPool::k_freeIndexList;

igEnbayaContextPool *igEnbayaContextPool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igEnbayaContextPool *)_Meta->createInstance(pool);
}

igMetaObject *igEnbayaContextPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnbayaContextPool::retrieveVTablePointer()
{
    igEnbayaContextPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnbayaContextPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnbayaContextPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPointerListList::arkRegister, igUnsignedIntList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igEnbayaContextPool",
        sizeof(igEnbayaContextPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnbayaContextPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolList", "_boneCountList", "_freeIndexList" };
    static igMetaField **enumStorage[] = { &k_poolList, &k_boneCountList, &k_freeIndexList };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPointerListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igUnsignedIntList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igUnsignedIntList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
