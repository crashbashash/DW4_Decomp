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

igMousePosObserver *igMousePosObserver::_instantiateFromPool(igMemoryPoolView *pool) {
    arkRegister();
    return (igMousePosObserver *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMousePosObserver::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMousePosObserver::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igGuiSystem::arkRegister, Gap::Sg::igIntersectTraversal::arkRegister, Gap::Math::igRay::arkRegister, Gap::Sg::igGraphPath::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igView::arkRegisterInternal,
        Gap::Gui::igView::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMousePosObserver",
        sizeof(igMousePosObserver),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMousePosObserver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_guiSystem", "_intersectTraversal", "_ray", "_impactLength", "_hit", "_hitPath", "_inverseProjectionMatrix" };
    static igMetaField **enumStorage[] = { &k_guiSystem, &k_intersectTraversal, &k_ray, &k_impactLength, &k_hit, &k_hitPath, &k_inverseProjectionMatrix };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igGuiSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Sg::igIntersectTraversal::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Math::igRay::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Sg::igGraphPath::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
