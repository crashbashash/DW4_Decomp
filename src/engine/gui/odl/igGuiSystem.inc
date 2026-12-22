namespace Gap {
namespace Gui {

igMetaObject *igGuiSystem::_Meta;
igMetaField *igGuiSystem::k_renderer;
igMetaField *igGuiSystem::k_model;
igMetaField *igGuiSystem::k_viewList;
igMetaField *igGuiSystem::k_root;
igMetaField *igGuiSystem::k_mouseCursor;
igMetaField *igGuiSystem::k_mouseCursorTransform;
igMetaField *igGuiSystem::k_mouseCursorVisible;

igMetaObject *igGuiSystem::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGuiSystem::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGuiSystem::retrieveVTablePointer()
{
    igGuiSystem temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGuiSystem::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGuiSystem::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGuiSystemRenderer::arkRegister, igGuiSystemModel::arkRegister, igViewList::arkRegister, igAttrSet::arkRegister, igMouseCursor::arkRegister, igTransform::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEventReceiver::arkRegisterInternal,
        igEventReceiver::getClassMeta,
        getClassMetaSafe,
        "igGuiSystem",
        sizeof(igGuiSystem),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGuiSystem::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_renderer", "_model", "_viewList", "_root", "_mouseCursor", "_mouseCursorTransform", "_mouseCursorVisible" };
    static igMetaField **enumStorage[] = { &k_renderer, &k_model, &k_viewList, &k_root, &k_mouseCursor, &k_mouseCursorTransform, &k_mouseCursorVisible };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGuiSystemRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGuiSystemModel::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igViewList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAttrSet::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igMouseCursor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igTransform::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
