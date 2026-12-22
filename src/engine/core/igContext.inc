namespace Gap {
namespace Core {

igMetaObject *igContext::_Meta;
igMetaField *igContext::k_pExtList;
igMetaField *igContext::k_iNumExts;
igMetaField *igContext::k_pExtInstances;

igMetaObject *igContext::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igContext::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContext::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igContextExtInfoList::arkRegister, igContextExtList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igContext",
        sizeof(igContext),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igContext::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pExtList", "_iNumExts", "_pExtInstances" };
    static igMetaField **enumStorage[] = { &k_pExtList, &k_iNumExts, &k_pExtInstances };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igContextExtInfoList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igContextExtList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

