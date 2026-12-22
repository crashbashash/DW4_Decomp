namespace Gap {
namespace Bec {

igMetaObject *beFileListInfo::_Meta;
igMetaField *beFileListInfo::k_section;
igMetaField *beFileListInfo::k_fnames;

igMetaObject *beFileListInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFileListInfo::retrieveVTablePointer()
{
    beFileListInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFileListInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFileListInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "beFileListInfo",
        sizeof(beFileListInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFileListInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_section", "_fnames" };
    static igMetaField **enumStorage[] = { &k_section, &k_fnames };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

