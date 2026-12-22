namespace Gap {
namespace Gui {

igMetaObject *igRadioGroupSelectedObserver::_Meta;
igMetaField *igRadioGroupSelectedObserver::k_group;

igMetaObject *igRadioGroupSelectedObserver::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRadioGroupSelectedObserver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRadioGroupSelectedObserver::retrieveVTablePointer()
{
    igRadioGroupSelectedObserver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRadioGroupSelectedObserver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRadioGroupSelectedObserver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRadioGroup::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igRadioGroupSelectedObserver",
        sizeof(igRadioGroupSelectedObserver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRadioGroupSelectedObserver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_group" };
    static igMetaField **enumStorage[] = { &k_group };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRadioGroup::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
