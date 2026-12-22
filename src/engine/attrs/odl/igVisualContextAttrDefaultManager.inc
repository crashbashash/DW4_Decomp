namespace Gap {
namespace Attrs {

igMetaObject *igVisualContextAttrDefaultManager::_Meta;
igMetaField *igVisualContextAttrDefaultManager::k_visualContext;

igVisualContextAttrDefaultManager *igVisualContextAttrDefaultManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVisualContextAttrDefaultManager *)_Meta->createInstance(pool);
}

igMetaObject *igVisualContextAttrDefaultManager::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVisualContextAttrDefaultManager::retrieveVTablePointer()
{
    igVisualContextAttrDefaultManager temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igVisualContextAttrDefaultManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVisualContextAttrDefaultManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igAttrDefaultManager::arkRegisterInternal,
        igAttrDefaultManager::getClassMeta,
        getClassMetaSafe,
        "igVisualContextAttrDefaultManager",
        sizeof(igVisualContextAttrDefaultManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVisualContextAttrDefaultManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_visualContext" };
    static igMetaField **enumStorage[] = { &k_visualContext };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
