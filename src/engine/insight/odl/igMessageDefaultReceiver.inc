namespace Gap {
namespace Insight {

igMetaObject *igMessageDefaultReceiver::_Meta;
igMetaField *igMessageDefaultReceiver::k_msgHandler;
igMetaField *igMessageDefaultReceiver::k_msgHandlerFunc;

igMessageDefaultReceiver *igMessageDefaultReceiver::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMessageDefaultReceiver *)_Meta->createInstance(pool);
}

igMetaObject *igMessageDefaultReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageDefaultReceiver::retrieveVTablePointer()
{
    igMessageDefaultReceiver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageDefaultReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageDefaultReceiver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObject::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMessageReceiver::arkRegisterInternal,
        igMessageReceiver::getClassMeta,
        getClassMetaSafe,
        "igMessageDefaultReceiver",
        sizeof(igMessageDefaultReceiver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMessageDefaultReceiver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool };
    static const char *names[] = { "_msgHandler", "_msgHandlerFunc" };
    static igMetaField **enumStorage[] = { &k_msgHandler, &k_msgHandlerFunc };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igObject::getClassMeta();
    }
    {
        igStructMetaField *metaField = (igStructMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_size = 12;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
