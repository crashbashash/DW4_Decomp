namespace Gap {
namespace Gui {

igMetaObject *igActiveComponentsObserver::_Meta;
igMetaField *igActiveComponentsObserver::k_oldComponentUnderMouse;
igMetaField *igActiveComponentsObserver::k_oldFocusedComponent;
igMetaField *igActiveComponentsObserver::k_oldPushedComponent;

igActiveComponentsObserver *igActiveComponentsObserver::_instantiateFromPool(igMemoryPoolView *pool) {
    arkRegister();
    return (igActiveComponentsObserver *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igActiveComponentsObserver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActiveComponentsObserver::retrieveVTablePointer()
{
    igActiveComponentsObserver temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igActiveComponentsObserver::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igActiveComponentsObserver::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igView::arkRegisterInternal,
        Gap::Gui::igView::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igActiveComponentsObserver",
        sizeof(igActiveComponentsObserver),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActiveComponentsObserver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_oldComponentUnderMouse", "_oldFocusedComponent", "_oldPushedComponent" };
    static igMetaField **enumStorage[] = { &k_oldComponentUnderMouse, &k_oldFocusedComponent, &k_oldPushedComponent };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
