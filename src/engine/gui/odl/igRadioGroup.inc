namespace Gap {
namespace Gui {

igMetaObject *igRadioGroup::_Meta;
igMetaField *igRadioGroup::k_model;
igMetaField *igRadioGroup::k_selectedObserver;
igMetaField *igRadioGroup::k_observerList;
igMetaField *igRadioGroup::k_alwaysSelected;
igMetaField *igRadioGroup::k_lastSelected;
igMetaField *igRadioGroup::k_defaultSelected;

igMetaObject *igRadioGroup::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRadioGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRadioGroup::retrieveVTablePointer()
{
    igRadioGroup temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRadioGroup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRadioGroup::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRadioGroupModel::arkRegister, igRadioGroupSelectedObserver::arkRegister, igOnOffValueObserverList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRadioGroup",
        sizeof(igRadioGroup),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRadioGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_model", "_selectedObserver", "_observerList", "_alwaysSelected", "_lastSelected", "_defaultSelected" };
    static igMetaField **enumStorage[] = { &k_model, &k_selectedObserver, &k_observerList, &k_alwaysSelected, &k_lastSelected, &k_defaultSelected };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRadioGroupModel::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igRadioGroupSelectedObserver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igOnOffValueObserverList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
