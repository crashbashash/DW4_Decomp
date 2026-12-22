namespace Gap {
namespace Gui {

igMetaObject *igGuiSystemModel::_Meta;
igMetaField *igGuiSystemModel::k_windowSize;
igMetaField *igGuiSystemModel::k_mousePosition;
igMetaField *igGuiSystemModel::k_mousePressed;
igMetaField *igGuiSystemModel::k_viewMatrix;
igMetaField *igGuiSystemModel::k_projectionMatrix;
igMetaField *igGuiSystemModel::k_active;
igMetaField *igGuiSystemModel::k_rootComponent;
igMetaField *igGuiSystemModel::k_focusedComponent;
igMetaField *igGuiSystemModel::k_componentUnderMouse;
igMetaField *igGuiSystemModel::k_pushedComponent;
igMetaField *igGuiSystemModel::k_windowCloseRequested;

igMetaObject *igGuiSystemModel::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiSystemModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiSystemModel::retrieveVTablePointer()
{
    igGuiSystemModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiSystemModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiSystemModel::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igModel::arkRegisterInternal,
        igModel::getClassMeta,
        getClassMetaSafe,
        "igGuiSystemModel",
        sizeof(igGuiSystemModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiSystemModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_windowSize", "_mousePosition", "_mousePressed", "_viewMatrix", "_projectionMatrix", "_active", "_rootComponent", "_focusedComponent", "_componentUnderMouse", "_pushedComponent", "_windowCloseRequested" };
    static igMetaField **enumStorage[] = { &k_windowSize, &k_mousePosition, &k_mousePressed, &k_viewMatrix, &k_projectionMatrix, &k_active, &k_rootComponent, &k_focusedComponent, &k_componentUnderMouse, &k_pushedComponent, &k_windowCloseRequested };
    static int offsets[] = { 12, 20, 28, 32, 96, 160, 164, 168, 172, 176, 180 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
