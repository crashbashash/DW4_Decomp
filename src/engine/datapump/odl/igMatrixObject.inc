namespace Gap {
namespace Utils {

igMetaObject *igMatrixObject::_Meta;
igMetaField *igMatrixObject::k_m;

igMatrixObject *igMatrixObject::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMatrixObject *)_Meta->createInstance(pool);
}

igMetaObject *igMatrixObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrixObject::retrieveVTablePointer()
{
    igMatrixObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrixObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrixObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMatrixObject",
        sizeof(igMatrixObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMatrixObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_m" };
    static igMetaField **enumStorage[] = { &k_m };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
