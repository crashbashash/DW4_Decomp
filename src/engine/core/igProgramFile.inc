namespace Gap {
namespace Core {

igMetaObject *igProgramFile::_Meta;
igMetaField *igProgramFile::k_fileName;
igMetaField *igProgramFile::k_file;

igMetaObject *igProgramFile::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProgramFile::retrieveVTablePointer()
{
    igProgramFile temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igProgramFile::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igProgramFile::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFile::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igProgramFile",
        sizeof(igProgramFile),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igProgramFile::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileName", "_file" };
    static igMetaField **enumStorage[] = { &k_fileName, &k_file };
    static int offsets[] = { 8, 12 };
    _Meta->_persistent = 0;
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igFile::getClassTypeLazy();
        metaField->_construct = 0;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igElfFile::getClassMetaSafe;
}
}
}

