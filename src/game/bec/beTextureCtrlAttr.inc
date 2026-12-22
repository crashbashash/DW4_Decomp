namespace Gap {
namespace Bec {

igMetaObject *beTextureCtrlAttr::_Meta;
igMetaField *beTextureCtrlAttr::k_attrSet;

igMetaObject *beTextureCtrlAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTextureCtrlAttr::retrieveVTablePointer()
{
    beTextureCtrlAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTextureCtrlAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTextureCtrlAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrSet::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beTextureCtrlAttr",
        sizeof(beTextureCtrlAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTextureCtrlAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrSet" };
    static igMetaField **enumStorage[] = { &k_attrSet };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrSet::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

