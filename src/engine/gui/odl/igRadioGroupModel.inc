namespace Gap {
namespace Gui {

igMetaObject *igRadioGroupModel::_Meta;
igMetaField *igRadioGroupModel::k_selected;

igMetaObject *igRadioGroupModel::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRadioGroupModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRadioGroupModel::retrieveVTablePointer()
{
    igRadioGroupModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRadioGroupModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRadioGroupModel::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igModel::arkRegisterInternal,
        igModel::getClassMeta,
        getClassMetaSafe,
        "igRadioGroupModel",
        sizeof(igRadioGroupModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igRadioGroupModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_selected" };
    static igMetaField **enumStorage[] = { &k_selected };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
