namespace Gap {
namespace Sg {

igShaderInfo *igShaderInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igShaderInfo *)_Meta->createInstance(pool);
}

igMetaObject *igShaderInfo::_Meta;
igMetaField *igShaderInfo::k_factoryList;

igMetaObject *igShaderInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShaderInfo::retrieveVTablePointer()
{
    igShaderInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShaderInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShaderInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igShaderFactoryList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igShaderInfo",
        sizeof(igShaderInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igShaderInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_factoryList" };
    static igMetaField **enumStorage[] = { &k_factoryList };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igShaderFactoryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(igShaderInfo::_classDestructor);
}

void igShaderInfo::arkRegisterUser()
{
    userRegister();
}

void igShaderInfo::_classDestructor() {
    userUnregister();
}
}
}
