namespace Gap {
namespace Gfx {

igMetaObject *igImage::_Meta;
igMetaField *igImage::k_px;
igMetaField *igImage::k_py;
igMetaField *igImage::k_pz;
igMetaField *igImage::k_ps;
igMetaField *igImage::k_order;
igMetaField *igImage::k_bitsRed;
igMetaField *igImage::k_bitsGrn;
igMetaField *igImage::k_bitsBlu;
igMetaField *igImage::k_bitsAlpha;
igMetaField *igImage::k_pfmt;
igMetaField *igImage::k_imageSize;
igMetaField *igImage::k_pImage;
igMetaField *igImage::k_pName;
igMetaField *igImage::k_localImage;
igMetaField *igImage::k_bitsInt;
igMetaField *igImage::k_pClut;
igMetaField *igImage::k_bitsIdx;
igMetaField *igImage::k_bytesPerRow;
igMetaField *igImage::k_compressed;
igMetaField *igImage::k_bitsDepth;
igMetaField *igImage::k_pNameString;

igImage *igImage::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igImage *)_Meta->createInstance(pool);
}

igMetaObject *igImage::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igImage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igImage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igImage::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igClut::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igImage",
        sizeof(igImage),
        0,
        &arkRegisterInitialize,
        igImage::arkRegisterUser,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Gfx {

void igImage::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_px", "_py", "_pz", "_ps", "_order", "_bitsRed", "_bitsGrn", "_bitsBlu", "_bitsAlpha", "_pfmt", "_imageSize", "_pImage", "_pName", "_localImage", "_bitsInt", "_pClut", "_bitsIdx", "_bytesPerRow", "_compressed", "_bitsDepth", "_pNameString" };
    static igMetaField **enumStorage[] = { &k_px, &k_py, &k_pz, &k_ps, &k_order, &k_bitsRed, &k_bitsGrn, &k_bitsBlu, &k_bitsAlpha, &k_pfmt, &k_imageSize, &k_pImage, &k_pName, &k_localImage, &k_bitsInt, &k_pClut, &k_bitsIdx, &k_bytesPerRow, &k_compressed, &k_bitsDepth, &k_pNameString };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 21);
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(100);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(7);
        metaField->_getMetaEnumFunction = IG_GFX_TEXTURE_FORMAT_GetMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(-2);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->setPool("Image");
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igClut::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2Image::getClassMetaSafe;
}

void igImage::arkRegisterUser()
{
    userRegister();
}
}
}
