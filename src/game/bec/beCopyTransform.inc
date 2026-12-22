namespace Gap {
namespace Bec {

igMetaObject *beCopyTransform::_Meta;
igMetaField *beCopyTransform::k_srcTransform;

igMetaObject *beCopyTransform::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCopyTransform::retrieveVTablePointer()
{
    beCopyTransform temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCopyTransform::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCopyTransform::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransform::arkRegisterInternal,
        igTransform::getClassMeta,
        getClassMetaSafe,
        "beCopyTransform",
        sizeof(beCopyTransform),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void beCopyTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_srcTransform" };
    static igMetaField **enumStorage[] = { &k_srcTransform };
    static int offsets[] = { 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransform::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beCopyTransform::arkRegisterUser()
{
    userRegister();
}
}
}

