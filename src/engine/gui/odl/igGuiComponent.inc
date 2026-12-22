namespace Gap {
namespace Gui {

igMetaObject *igGuiComponent::_Meta;
igMetaField *igGuiComponent::k_controller;
igMetaField *igGuiComponent::k_model;
igMetaField *igGuiComponent::k_aspect;
igMetaField *igGuiComponent::k_parent;
igMetaField *igGuiComponent::k_guiSystem;
igMetaField *igGuiComponent::k_node;
igMetaField *igGuiComponent::k_linked;

igMetaObject *igGuiComponent::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiComponent::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiComponent::retrieveVTablePointer()
{
    igGuiComponent temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiComponent::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiComponent::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponentController::arkRegister, igGuiComponentModel::arkRegister, igGuiComponentAspect::arkRegister, igGuiSystem::arkRegister, igGuiComponentNode::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igGuiComponent",
        sizeof(igGuiComponent),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiComponent::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_controller", "_model", "_aspect", "_parent", "_guiSystem", "_node", "_linked" };
    static igMetaField **enumStorage[] = { &k_controller, &k_model, &k_aspect, &k_parent, &k_guiSystem, &k_node, &k_linked };
    static int offsets[] = { 12, 16, 20, 24, 8, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiComponentController::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGuiComponentModel::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igGuiComponentAspect::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igGuiSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igGuiComponentNode::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
