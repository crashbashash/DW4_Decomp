namespace Gap {
namespace Gui {

igMetaObject *igOnOffValueObserver::_Meta;
igMetaField *igOnOffValueObserver::k_group;

igMetaObject *igOnOffValueObserver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOnOffValueObserver::retrieveVTablePointer()
{
    igOnOffValueObserver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOnOffValueObserver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOnOffValueObserver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRadioGroup::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igOnOffValueObserver",
        sizeof(igOnOffValueObserver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igOnOffValueObserver::arkRegisterInitialize()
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
