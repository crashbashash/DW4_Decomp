namespace Gap {
namespace Gui {

igMetaObject *igGuiComponentAspect::_Meta;
igMetaField *igGuiComponentAspect::k_node;
igMetaField *igGuiComponentAspect::k_minSize;
igMetaField *igGuiComponentAspect::k_maxSize;

igMetaObject *igGuiComponentAspect::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiComponentAspect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igGuiComponentAspect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiComponentAspect::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiComponentNode::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igGuiComponentAspect",
        sizeof(igGuiComponentAspect),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiComponentAspect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_node", "_minSize", "_maxSize" };
    static igMetaField **enumStorage[] = { &k_node, &k_minSize, &k_maxSize };
    static int offsets[] = { 12, 16, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiComponentNode::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec3f(3.4028234663852886e+38f, 3.4028234663852886e+38f, 1.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
