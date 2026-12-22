namespace Gap {
namespace Core {

igMetaObject *igPsx2Semaphore::_Meta;
igMetaField *igPsx2Semaphore::k_semaID;
igMetaField *igPsx2Semaphore::k_initCount;
igMetaField *igPsx2Semaphore::k_maxCount;

igMetaObject *igPsx2Semaphore::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Semaphore::retrieveVTablePointer()
{
    igPsx2Semaphore temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2Semaphore::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Semaphore::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igSemaphore::arkRegisterInternal,
        igSemaphore::getClassMeta,
        getClassMetaSafe,
        "igPsx2Semaphore",
        sizeof(igPsx2Semaphore),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2Semaphore::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_semaID", "_initCount", "_maxCount" };
    static igMetaField **enumStorage[] = { &k_semaID, &k_initCount, &k_maxCount };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igSemaphore::getClassMetaSafe;
}
}
}

