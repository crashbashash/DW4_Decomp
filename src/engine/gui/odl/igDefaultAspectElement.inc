static const char *g_igDefaultAspectElement_fitModeNames[] = {
    "LEFT_ALIGN", "CENTER", "RIGHT_ALIGN", "FIT_TO_PARENT",
};

static int g_igDefaultAspectElement_fitModeValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Gui {

igMetaEnum *igDefaultAspectElement::FIT_MODE_Meta;
igMetaObject *igDefaultAspectElement::_Meta;
igMetaField *igDefaultAspectElement::k_geometryElement;
igMetaField *igDefaultAspectElement::k_colorChanger;
igMetaField *igDefaultAspectElement::k_transform;
igMetaField *igDefaultAspectElement::k_fitMode;
igMetaField *igDefaultAspectElement::k_hMargin;
igMetaField *igDefaultAspectElement::k_vMargin;

igMetaEnum *igDefaultAspectElement::getFIT_MODEMetaEnum() {
    if (FIT_MODE_Meta == 0) {
        FIT_MODE_Meta = igMetaEnum::createMetaEnum("FIT_MODE", g_igDefaultAspectElement_fitModeNames, g_igDefaultAspectElement_fitModeValues, 4);
    }
    return FIT_MODE_Meta;
}

igMetaObject *igDefaultAspectElement::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDefaultAspectElement::retrieveVTablePointer()
{
    igDefaultAspectElement temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDefaultAspectElement::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDefaultAspectElement::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometryElement::arkRegister, igColorChanger::arkRegister, igTransform::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDefaultAspectElement",
        sizeof(igDefaultAspectElement),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDefaultAspectElement::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometryElement", "_colorChanger", "_transform", "_fitMode", "_hMargin", "_vMargin" };
    static igMetaField **enumStorage[] = { &k_geometryElement, &k_colorChanger, &k_transform, &k_fitMode, &k_hMargin, &k_vMargin };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGeometryElement::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igColorChanger::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igTransform::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igDefaultAspectElement::getFIT_MODEMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
