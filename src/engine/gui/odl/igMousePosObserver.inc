namespace Gap {
namespace Gui {

igMetaObject *igMousePosObserver::_Meta;
igMetaField *igMousePosObserver::k_guiSystem;
igMetaField *igMousePosObserver::k_intersectTraversal;
igMetaField *igMousePosObserver::k_ray;
igMetaField *igMousePosObserver::k_impactLength;
igMetaField *igMousePosObserver::k_hit;
igMetaField *igMousePosObserver::k_hitPath;
igMetaField *igMousePosObserver::k_inverseProjectionMatrix;

igMousePosObserver *igMousePosObserver::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igMousePosObserver *)_Meta->createInstance(pool);
}

igMetaObject *igMousePosObserver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMousePosObserver::retrieveVTablePointer()
{
    igMousePosObserver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMousePosObserver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMousePosObserver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiSystem::arkRegister, igIntersectTraversal::arkRegister, igRay::arkRegister, igGraphPath::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igMousePosObserver",
        sizeof(igMousePosObserver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMousePosObserver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_guiSystem", "_intersectTraversal", "_ray", "_impactLength", "_hit", "_hitPath", "_inverseProjectionMatrix" };
    static igMetaField **enumStorage[] = { &k_guiSystem, &k_intersectTraversal, &k_ray, &k_impactLength, &k_hit, &k_hitPath, &k_inverseProjectionMatrix };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntersectTraversal::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igRay::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
