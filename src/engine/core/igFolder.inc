namespace Gap {
namespace Core {

igMetaObject *igFolder::_Meta;
igMetaField *igFolder::k_folderName;

igFolder *igFolder::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFolder *)_Meta->createInstance(pool);
}

igMetaObject *igFolder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFolder::retrieveVTablePointer()
{
    igFolder temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFolder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFolder::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igFolder",
        sizeof(igFolder),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igFolder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_folderName" };
    static igMetaField **enumStorage[] = { &k_folderName };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2Folder::getClassMetaSafe;
}
}
}

