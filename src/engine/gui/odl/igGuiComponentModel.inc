namespace Gap {
namespace Gui {

igMetaObject *igGuiComponentModel::_Meta;
igMetaField *igGuiComponentModel::k_component;
igMetaField *igGuiComponentModel::k_enabled;
igMetaField *igGuiComponentModel::k_hasFocus;
igMetaField *igGuiComponentModel::k_mouseOver;
igMetaField *igGuiComponentModel::k_pushed;
igMetaField *igGuiComponentModel::k_size;
igMetaField *igGuiComponentModel::k_childHasFocus;

igMetaObject *igGuiComponentModel::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiComponentModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiComponentModel::retrieveVTablePointer()
{
    igGuiComponentModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiComponentModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiComponentModel::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igModel::arkRegisterInternal,
        igModel::getClassMeta,
        getClassMetaSafe,
        "igGuiComponentModel",
        sizeof(igGuiComponentModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiComponentModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_component", "_enabled", "_hasFocus", "_mouseOver", "_pushed", "_size", "_childHasFocus" };
    static igMetaField **enumStorage[] = { &k_component, &k_enabled, &k_hasFocus, &k_mouseOver, &k_pushed, &k_size, &k_childHasFocus };
    static int offsets[] = { 32, 12, 13, 14, 15, 16, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
