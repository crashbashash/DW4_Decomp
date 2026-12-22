namespace Gap {
namespace Viewer {

igMetaObject *igPickMode::_Meta;
igMetaField *igPickMode::k_parameters;
igMetaField *igPickMode::k_guiSystem;
igMetaField *igPickMode::k_cursor;
igMetaField *igPickMode::k_savedCursor;
igMetaField *igPickMode::k_savedCursorState;
igMetaField *igPickMode::k_intersectTraversal;
igMetaField *igPickMode::k_ray;
igMetaField *igPickMode::k_impactLength;
igMetaField *igPickMode::k_hit;
igMetaField *igPickMode::k_hitPath;
igMetaField *igPickMode::k_inverseProjectionMatrix;
igMetaField *igPickMode::k_joystickT;

igPickMode *igPickMode::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPickMode *)_Meta->createInstance(pool);
}

igMetaObject *igPickMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPickMode::retrieveVTablePointer()
{
    igPickMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPickMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPickMode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerParameters::arkRegister, igGuiSystem::arkRegister, igMouseCursor::arkRegister, igIntersectTraversal::arkRegister, igRay::arkRegister, igGraphPath::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igViewMode::arkRegisterInternal,
        igViewMode::getClassMeta,
        getClassMetaSafe,
        "igPickMode",
        sizeof(igPickMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPickMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool };
    static const char *names[] = { "_parameters", "_guiSystem", "_cursor", "_savedCursor", "_savedCursorState", "_intersectTraversal", "_ray", "_impactLength", "_hit", "_hitPath", "_inverseProjectionMatrix", "_joystickT" };
    static igMetaField **enumStorage[] = { &k_parameters, &k_guiSystem, &k_cursor, &k_savedCursor, &k_savedCursorState, &k_intersectTraversal, &k_ray, &k_impactLength, &k_hit, &k_hitPath, &k_inverseProjectionMatrix, &k_joystickT };
    static int offsets[] = { 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 180 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerParameters::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGuiSystem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igMouseCursor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igMouseCursor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igIntersectTraversal::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igRay::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

