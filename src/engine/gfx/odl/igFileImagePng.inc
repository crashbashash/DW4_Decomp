namespace Gap {
namespace Gfx {

igMetaObject *igFileImagePng::_Meta;
igMetaField *igFileImagePng::k_file;

igFileImagePng *igFileImagePng::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFileImagePng *)_Meta->createInstance(pool);
}

igMetaObject *igFileImagePng::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFileImagePng::retrieveVTablePointer()
{
    igFileImagePng temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFileImagePng::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFileImagePng::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFile::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igFileImage::arkRegisterInternal,
        igFileImage::getClassMeta,
        getClassMetaSafe,
        "igFileImagePng",
        sizeof(igFileImagePng),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFileImagePng::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_file" };
    static igMetaField **enumStorage[] = { &k_file };
    static int offsets[] = { 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFile::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
