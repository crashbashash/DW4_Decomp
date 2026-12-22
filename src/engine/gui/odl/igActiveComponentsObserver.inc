namespace Gap {
namespace Gui {

igMetaObject *igActiveComponentsObserver::_Meta;
igMetaField *igActiveComponentsObserver::k_oldComponentUnderMouse;
igMetaField *igActiveComponentsObserver::k_oldFocusedComponent;
igMetaField *igActiveComponentsObserver::k_oldPushedComponent;

igActiveComponentsObserver *igActiveComponentsObserver::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igActiveComponentsObserver *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igActiveComponentsObserver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActiveComponentsObserver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igActiveComponentsObserver",
        sizeof(igActiveComponentsObserver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActiveComponentsObserver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_oldComponentUnderMouse", "_oldFocusedComponent", "_oldPushedComponent" };
    static igMetaField **enumStorage[] = { &k_oldComponentUnderMouse, &k_oldFocusedComponent, &k_oldPushedComponent };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
