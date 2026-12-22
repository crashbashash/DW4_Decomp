namespace Gap {
namespace Core {

igMetaObject *igNamedObjectInfo::_Meta;
igMetaField *igNamedObjectInfo::k_objects;

igMetaObject *igNamedObjectInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNamedObjectInfo::retrieveVTablePointer()
{
    igNamedObjectInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNamedObjectInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNamedObjectInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igNamedObjectInfo",
        sizeof(igNamedObjectInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igNamedObjectInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_objects" };
    static igMetaField **enumStorage[] = { &k_objects };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

