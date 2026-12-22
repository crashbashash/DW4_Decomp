namespace Gap {
namespace Attrs {

igMetaObject *igTextureAttr::_Meta;
igMetaField *igTextureAttr::k_bColor;
igMetaField *igTextureAttr::k_magFilter;
igMetaField *igTextureAttr::k_minFilter;
igMetaField *igTextureAttr::k_wrapS;
igMetaField *igTextureAttr::k_wrapT;
igMetaField *igTextureAttr::k_texId;
igMetaField *igTextureAttr::k_mipmapMode;
igMetaField *igTextureAttr::k_source;
igMetaField *igTextureAttr::k_image;
igMetaField *igTextureAttr::k_paging;
igMetaField *igTextureAttr::k_tu;
igMetaField *igTextureAttr::k_imageCount;
igMetaField *igTextureAttr::k_imageMipMaps;
igMetaField *igTextureAttr::k_vc;
igMetaField *igTextureAttr::k_videoBuffer;

igTextureAttr *igTextureAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureAttr::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureAttr::retrieveVTablePointer()
{
    igTextureAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igTextureAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igImage::arkRegister, igTextureUnloadAttr::arkRegister, igImageMipMapList::arkRegister, igVisualContext::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureAttr",
        sizeof(igTextureAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Attrs {

void igTextureAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_bColor", "_magFilter", "_minFilter", "_wrapS", "_wrapT", "_texId", "_mipmapMode", "_source", "_image", "_paging", "_tu", "_imageCount", "_imageMipMaps", "_vc", "_videoBuffer" };
    static igMetaField **enumStorage[] = { &k_bColor, &k_magFilter, &k_minFilter, &k_wrapS, &k_wrapT, &k_texId, &k_mipmapMode, &k_source, &k_image, &k_paging, &k_tu, &k_imageCount, &k_imageMipMaps, &k_vc, &k_videoBuffer };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 12, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 15);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_FILTER_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_WRAP_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_WRAP_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_shallowCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_MODE_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_SOURCE_GetMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igImage::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igTextureUnloadAttr::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igImageMipMapList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
