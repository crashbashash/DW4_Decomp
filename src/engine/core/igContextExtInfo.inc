namespace Gap {
namespace Core {

igMetaObject *igContextExtInfo::_Meta;
igMetaField *igContextExtInfo::k_pMeta;
igMetaField *igContextExtInfo::k_pName;
igMetaField *igContextExtInfo::k_pVendorName;

igContextExtInfo *igContextExtInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContextExtInfo *)_Meta->createInstance(pool);
}

igMetaObject *igContextExtInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextExtInfo::retrieveVTablePointer()
{
    igContextExtInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContextExtInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContextExtInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igContextExtInfo",
        sizeof(igContextExtInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igContextExtInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pMeta", "_pName", "_pVendorName" };
    static igMetaField **enumStorage[] = { &k_pMeta, &k_pName, &k_pVendorName };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_destruct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

