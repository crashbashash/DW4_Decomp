namespace Gap {
namespace Attrs {

igMetaEnum *igCopyRenderDestinationAttr::CopyType_Meta;
igMetaObject *igCopyRenderDestinationAttr::_Meta;
igMetaField *igCopyRenderDestinationAttr::k_copyType;
igMetaField *igCopyRenderDestinationAttr::k_pRDAttr;
igMetaField *igCopyRenderDestinationAttr::k_pImage;
igMetaField *igCopyRenderDestinationAttr::k_pTextureAttr;
igMetaField *igCopyRenderDestinationAttr::k_sourceX;
igMetaField *igCopyRenderDestinationAttr::k_sourceY;
igMetaField *igCopyRenderDestinationAttr::k_destinationX;
igMetaField *igCopyRenderDestinationAttr::k_destinationY;
igMetaField *igCopyRenderDestinationAttr::k_sizeW;
igMetaField *igCopyRenderDestinationAttr::k_sizeH;
}
}

static const char *g_igCopyRenderDestinationAttr_copyTypeNames[] = {
    "NOT_SET",
    "FROM_RENDERDESTINATION_TO_TEXTURE",
    "FROM_RENDERDESTINATION_TO_MEMORY",
    "FROM_RENDERDESTINATION_DEPTH_TO_TEXTURE",
    "FROM_RENDERDESTINATION_DEPTH_TO_MEMORY",
};

static int g_igCopyRenderDestinationAttr_copyTypeValues[] = {
    0,
    1,
    2,
    3,
    4,
};

namespace Gap {
namespace Attrs {

igMetaEnum *igCopyRenderDestinationAttr::getCopyTypeMetaEnum() {
    if (CopyType_Meta == 0) {
        CopyType_Meta = igMetaEnum::createMetaEnum("CopyType", g_igCopyRenderDestinationAttr_copyTypeNames, g_igCopyRenderDestinationAttr_copyTypeValues, 5);
    }
    return CopyType_Meta;
}

igMetaObject *igCopyRenderDestinationAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCopyRenderDestinationAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCopyRenderDestinationAttr::retrieveVTablePointer()
{
    igCopyRenderDestinationAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCopyRenderDestinationAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCopyRenderDestinationAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderDestinationAttr::arkRegister, igImage::arkRegister, igTextureAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igCopyRenderDestinationAttr",
        sizeof(igCopyRenderDestinationAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCopyRenderDestinationAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_copyType", "_pRDAttr", "_pImage", "_pTextureAttr", "_sourceX", "_sourceY", "_destinationX", "_destinationY", "_sizeW", "_sizeH" };
    static igMetaField **enumStorage[] = { &k_copyType, &k_pRDAttr, &k_pImage, &k_pTextureAttr, &k_sourceX, &k_sourceY, &k_destinationX, &k_destinationY, &k_sizeW, &k_sizeH };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igCopyRenderDestinationAttr::getCopyTypeMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igRenderDestinationAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igImage::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
