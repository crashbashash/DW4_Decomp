namespace Gap {
namespace Gui {

igMetaObject *igGuiComponentNode::_Meta;
igMetaField *igGuiComponentNode::k_component;

igMetaObject *igGuiComponentNode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiComponentNode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiComponentNode::retrieveVTablePointer()
{
    igGuiComponentNode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiComponentNode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiComponentNode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponent::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igGuiComponentNode",
        sizeof(igGuiComponentNode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiComponentNode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_component" };
    static igMetaField **enumStorage[] = { &k_component };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
