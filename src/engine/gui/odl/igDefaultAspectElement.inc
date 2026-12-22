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
        FIT_MODE_Meta = Gap::Core::igMetaEnum::createMetaEnum("FIT_MODE", g_igDefaultAspectElement_fitModeNames, g_igDefaultAspectElement_fitModeValues, 4);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDefaultAspectElement::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDefaultAspectElement::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igGeometryElement::arkRegister, Gap::Gui::igColorChanger::arkRegister, Gap::Sg::igTransform::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDefaultAspectElement",
        sizeof(igDefaultAspectElement),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDefaultAspectElement::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometryElement", "_colorChanger", "_transform", "_fitMode", "_hMargin", "_vMargin" };
    static igMetaField **enumStorage[] = { &k_geometryElement, &k_colorChanger, &k_transform, &k_fitMode, &k_hMargin, &k_vMargin };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igGeometryElement::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Gui::igColorChanger::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Sg::igTransform::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gui::igDefaultAspectElement::getFIT_MODEMetaEnum;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
