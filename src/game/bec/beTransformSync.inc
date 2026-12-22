namespace Gap {
namespace Bec {

igMetaObject *beTransformSync::_Meta;
igMetaField *beTransformSync::k_syncTransformList;

igMetaObject *beTransformSync::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTransformSync::retrieveVTablePointer()
{
    beTransformSync temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTransformSync::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTransformSync::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransformList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransform::arkRegisterInternal,
        igTransform::getClassMeta,
        getClassMetaSafe,
        "beTransformSync",
        sizeof(beTransformSync),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTransformSync::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_syncTransformList" };
    static igMetaField **enumStorage[] = { &k_syncTransformList };
    static int offsets[] = { 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransformList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

