namespace Gap {
namespace Bec {

igMetaObject *beCopyModelCtrl2::_Meta;
igMetaField *beCopyModelCtrl2::k_srcNode;

igMetaObject *beCopyModelCtrl2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCopyModelCtrl2::retrieveVTablePointer()
{
    beCopyModelCtrl2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCopyModelCtrl2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCopyModelCtrl2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlNode2::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransform::arkRegisterInternal,
        igTransform::getClassMeta,
        getClassMetaSafe,
        "beCopyModelCtrl2",
        sizeof(beCopyModelCtrl2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void beCopyModelCtrl2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_srcNode" };
    static igMetaField **enumStorage[] = { &k_srcNode };
    static int offsets[] = { 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beModelCtrlNode2::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beCopyModelCtrl2::arkRegisterUser()
{
    userRegister();
}
}
}

