namespace Gap {
namespace Sg {

igMetaObject *igEnbayaTransformSource::_Meta;
igMetaField *igEnbayaTransformSource::k_trackId;
igMetaField *igEnbayaTransformSource::k_enbayaAnimationSource;

igMetaObject *igEnbayaTransformSource::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnbayaTransformSource::retrieveVTablePointer()
{
    igEnbayaTransformSource temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnbayaTransformSource::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnbayaTransformSource::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEnbayaAnimationSource::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransformSource::arkRegisterInternal,
        igTransformSource::getClassMeta,
        getClassMetaSafe,
        "igEnbayaTransformSource",
        sizeof(igEnbayaTransformSource),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnbayaTransformSource::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_trackId", "_enbayaAnimationSource" };
    static igMetaField **enumStorage[] = { &k_trackId, &k_enbayaAnimationSource };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igEnbayaAnimationSource::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
