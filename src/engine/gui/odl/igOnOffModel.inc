namespace Gap {
namespace Gui {

igMetaObject *igOnOffModel::_Meta;
igMetaField *igOnOffModel::k_value;

igMetaObject *igOnOffModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOnOffModel::retrieveVTablePointer()
{
    igOnOffModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOnOffModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOnOffModel::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGuiComponentModel::arkRegisterInternal,
        igGuiComponentModel::getClassMeta,
        getClassMetaSafe,
        "igOnOffModel",
        sizeof(igOnOffModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igOnOffModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_value" };
    static igMetaField **enumStorage[] = { &k_value };
    static int offsets[] = { 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
