namespace Gap {
namespace Gui {

igMetaObject *igGuiSystemRenderer::_Meta;
igMetaField *igGuiSystemRenderer::k_root;
igMetaField *igGuiSystemRenderer::k_model;
igMetaField *igGuiSystemRenderer::k_commonTraversal;
igMetaField *igGuiSystemRenderer::k_displayListAttr;

igMetaObject *igGuiSystemRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiSystemRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiSystemRenderer::retrieveVTablePointer()
{
    igGuiSystemRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiSystemRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiSystemRenderer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, igGuiSystemModel::arkRegister, igCommonTraversal::arkRegister, igDisplayListAttr::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igGuiSystemRenderer",
        sizeof(igGuiSystemRenderer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiSystemRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_root", "_model", "_commonTraversal", "_displayListAttr" };
    static igMetaField **enumStorage[] = { &k_root, &k_model, &k_commonTraversal, &k_displayListAttr };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNode::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGuiSystemModel::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igCommonTraversal::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igDisplayListAttr::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
