namespace Gap {
namespace Bec {

igMetaObject *beKeyboardReceiver::_Meta;
igMetaField *beKeyboardReceiver::k_keyboard;

igMetaObject *beKeyboardReceiver::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beKeyboardReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beKeyboardReceiver::retrieveVTablePointer()
{
    beKeyboardReceiver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beKeyboardReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beKeyboardReceiver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBoolList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEventReceiver::arkRegisterInternal,
        igEventReceiver::getClassMeta,
        getClassMetaSafe,
        "beKeyboardReceiver",
        sizeof(beKeyboardReceiver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beKeyboardReceiver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_keyboard" };
    static igMetaField **enumStorage[] = { &k_keyboard };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

