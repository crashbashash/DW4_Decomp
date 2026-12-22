namespace Gap {
namespace Gui {

igMetaObject *igDefaultAspect::_Meta;
igMetaField *igDefaultAspect::k_elementList;

igMetaObject *igDefaultAspect::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDefaultAspect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDefaultAspect::retrieveVTablePointer()
{
    igDefaultAspect temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDefaultAspect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDefaultAspect::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDefaultAspectElementList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGuiComponentAspect::arkRegisterInternal,
        igGuiComponentAspect::getClassMeta,
        getClassMetaSafe,
        "igDefaultAspect",
        sizeof(igDefaultAspect),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDefaultAspect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_elementList" };
    static igMetaField **enumStorage[] = { &k_elementList };
    static int offsets[] = { 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDefaultAspectElementList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
