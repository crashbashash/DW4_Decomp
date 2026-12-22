namespace Gap {
namespace Opt {

igMetaObject *igOptInterface::_Meta;
igMetaField *igOptInterface::k_optimizationList;
igMetaField *igOptInterface::k_filePath;
igMetaField *igOptInterface::k_file;
igMetaField *igOptInterface::k_disabledInfos;

igMetaObject *igOptInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igOptInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOptInterface::retrieveVTablePointer()
{
    igOptInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOptInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOptInterface::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObjectList::arkRegister, igFileInfo::arkRegister, igInfoList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterface::arkRegisterInternal,
        igInterface::getClassMeta,
        getClassMetaSafe,
        "igOptInterface",
        sizeof(igOptInterface),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igOptInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_optimizationList", "_filePath", "_file", "_disabledInfos" };
    static igMetaField **enumStorage[] = { &k_optimizationList, &k_filePath, &k_file, &k_disabledInfos };
    static int offsets[] = { 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault("");
        metaField->_destruct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igFileInfo::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
