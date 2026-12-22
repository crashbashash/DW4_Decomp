namespace Gap {
namespace Gui {

igMetaObject *igHotKeyBinding::_Meta;
igMetaField *igHotKeyBinding::k_key;
igMetaField *igHotKeyBinding::k_button;
igMetaField *igHotKeyBinding::k_action;

igHotKeyBinding *igHotKeyBinding::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igHotKeyBinding *)_Meta->createInstance(pool);
}

igMetaObject *igHotKeyBinding::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igHotKeyBinding::retrieveVTablePointer()
{
    igHotKeyBinding temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igHotKeyBinding::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igHotKeyBinding::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAction::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igHotKeyBinding",
        sizeof(igHotKeyBinding),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igHotKeyBinding::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_key", "_button", "_action" };
    static igMetaField **enumStorage[] = { &k_key, &k_button, &k_action };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igInterfaceManager::getKEY_VALUESMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(32);
        metaField->_getMetaEnumFunction = igController::getBUTTONSMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAction::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
