namespace Gap {
namespace Sg {

igAttrStack *igAttrStack::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAttrStack *)_Meta->createInstance(pool);
}

igMetaObject *igAttrStack::_Meta;
igMetaField *igAttrStack::k_default;
igMetaField *igAttrStack::k_cachedOverride;
igMetaField *igAttrStack::k_popProc;
igMetaField *igAttrStack::k_hasChangedFromLastIncrementalFlush;
igMetaField *igAttrStack::k_lastIncrementalFlushedAttr;
igMetaField *igAttrStack::k_hasChangedFromRoot;
igMetaField *igAttrStack::k_lastFlushedAttr;
igMetaField *igAttrStack::k_cachedRenderPackage;

igMetaObject *igAttrStack::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrStack::retrieveVTablePointer()
{
    igAttrStack temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAttrStack::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrStack::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttr::arkRegister, igAttr::arkRegister, igRenderPackage::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectStack::arkRegisterInternal,
        igNonRefCountedObjectStack::getClassMeta,
        getClassMetaSafe,
        "igAttrStack",
        sizeof(igAttrStack),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAttrStack::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_default", "_cachedOverride", "_popProc", "_hasChangedFromLastIncrementalFlush", "_lastIncrementalFlushedAttr", "_hasChangedFromRoot", "_lastFlushedAttr", "_cachedRenderPackage" };
    static igMetaField **enumStorage[] = { &k_default, &k_cachedOverride, &k_popProc, &k_hasChangedFromLastIncrementalFlush, &k_lastIncrementalFlushedAttr, &k_hasChangedFromRoot, &k_lastFlushedAttr, &k_cachedRenderPackage };
    static int offsets[] = { 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttr::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igAttr::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igAttr::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igRenderPackage::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
