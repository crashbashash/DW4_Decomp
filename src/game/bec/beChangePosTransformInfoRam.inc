namespace Gap {
namespace Bec {

igMetaObject *beChangePosTransformInfoRam::_Meta;
igMetaField *beChangePosTransformInfoRam::k_transform;

igMetaObject *beChangePosTransformInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beChangePosTransformInfoRam::retrieveVTablePointer()
{
    beChangePosTransformInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beChangePosTransformInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beChangePosTransformInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beChangePosTransformInfoRam",
        sizeof(beChangePosTransformInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beChangePosTransformInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_transform" };
    static igMetaField **enumStorage[] = { &k_transform };
    static int offsets[] = { 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransform::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

