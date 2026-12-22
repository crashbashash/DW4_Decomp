igMetaEnum *g_igGeometrySetAttr_attrFlagsMetaEnum;

namespace Gap {
namespace Attrs {

igMetaObject *igGeometrySetAttr::_Meta;
igMetaField *igGeometrySetAttr::k_vc;
igMetaField *igGeometrySetAttr::k_renderListHandle;
igMetaField *igGeometrySetAttr::k_geometryAttrList;
igMetaField *igGeometrySetAttr::k_renderListState;
igMetaField *igGeometrySetAttr::k_drawState;
}
}

static const char *g_igGeometrySetAttr_attrFlagsNames[] = {
    "IMMEDIATE",
    "USE_RENDER_LIST",
    "USE_RENDER_LIST_DELETE_ORIGINAL",
};

static int g_igGeometrySetAttr_attrFlagsValues[] = {
    0,
    1,
    2,
};

namespace Gap {
namespace Attrs {

igMetaEnum *igGeometrySetAttr::getATTR_FLAGSMetaEnum() {
    if (g_igGeometrySetAttr_attrFlagsMetaEnum == 0) {
        g_igGeometrySetAttr_attrFlagsMetaEnum = igMetaEnum::createMetaEnum("ATTR_FLAGS", g_igGeometrySetAttr_attrFlagsNames, g_igGeometrySetAttr_attrFlagsValues, 3);
    }
    return g_igGeometrySetAttr_attrFlagsMetaEnum;
}

igMetaObject *igGeometrySetAttr::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometrySetAttr::retrieveVTablePointer()
{
    igGeometrySetAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igGeometrySetAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometrySetAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, igGeometryAttrList::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igGeometrySetAttr",
        sizeof(igGeometrySetAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometrySetAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_vc", "_renderListHandle", "_geometryAttrList", "_renderListState", "_drawState" };
    static igMetaField **enumStorage[] = { &k_vc, &k_renderListHandle, &k_geometryAttrList, &k_renderListState, &k_drawState };
    static int offsets[] = { 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_shallowCopyMethod = igMetaField::kCopyByNoCopy;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igGeometryAttrList::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_getMetaEnumFunction = getATTR_FLAGSMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
