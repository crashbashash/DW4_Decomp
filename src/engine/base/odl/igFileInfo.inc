namespace Gap {
namespace Opt {

igMetaObject *igFileInfo::_Meta;
igMetaField *igFileInfo::k_externalEntryList;
igMetaField *igFileInfo::k_infoList;
igMetaField *igFileInfo::k_fileInfoList;
igMetaField *igFileInfo::k_cachedFile;

igMetaObject *igFileInfo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFileInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFileInfo::retrieveVTablePointer()
{
    igFileInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

/* Deleting destructor; the deletion flag is a signed short. */

void igFileInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFileInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDirectory::arkRegister, igInfoList::arkRegister, igFileInfoList::arkRegister, igIGBFile::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igFileInfo",
        sizeof(igFileInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFileInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_externalEntryList", "_infoList", "_fileInfoList", "_cachedFile" };
    static igMetaField **enumStorage[] = { &k_externalEntryList, &k_infoList, &k_fileInfoList, &k_cachedFile };
    static int offsets[] = { 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDirectory::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igFileInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIGBFile::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

