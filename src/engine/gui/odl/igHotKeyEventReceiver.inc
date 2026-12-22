namespace Gap {
namespace Gui {

igMetaObject *igHotKeyEventReceiver::_Meta;
igMetaField *igHotKeyEventReceiver::k_hotKeyList;

igMetaObject *igHotKeyEventReceiver::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igHotKeyEventReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igHotKeyEventReceiver::retrieveVTablePointer()
{
    igHotKeyEventReceiver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igHotKeyEventReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igHotKeyEventReceiver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igHotKeyBindingList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEventReceiver::arkRegisterInternal,
        igEventReceiver::getClassMeta,
        getClassMetaSafe,
        "igHotKeyEventReceiver",
        sizeof(igHotKeyEventReceiver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igHotKeyEventReceiver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_hotKeyList" };
    static igMetaField **enumStorage[] = { &k_hotKeyList };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igHotKeyBindingList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
