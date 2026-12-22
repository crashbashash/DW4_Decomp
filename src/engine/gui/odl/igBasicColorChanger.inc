namespace Gap {
namespace Gui {

igMetaObject *igBasicColorChanger::_Meta;
igMetaField *igBasicColorChanger::k_colors;
igMetaField *igBasicColorChanger::k_disabledColor;

igMetaObject *igBasicColorChanger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBasicColorChanger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBasicColorChanger::retrieveVTablePointer()
{
    igBasicColorChanger temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBasicColorChanger::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBasicColorChanger::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igColorChanger::arkRegisterInternal,
        igColorChanger::getClassMeta,
        getClassMetaSafe,
        "igBasicColorChanger",
        sizeof(igBasicColorChanger),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBasicColorChanger::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec4fArrayMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool };
    static const char *names[] = { "_colors", "_disabledColor" };
    static igMetaField **enumStorage[] = { &k_colors, &k_disabledColor };
    static int offsets[] = { 8, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igVec4fArrayMetaField *metaField = (igVec4fArrayMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_num = 4;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
