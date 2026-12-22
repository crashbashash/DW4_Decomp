namespace Gap {
namespace Gui {

igMetaObject *igTextElement::_Meta;
igMetaField *igTextElement::k_font;
igMetaField *igTextElement::k_geometryAttr;
igMetaField *igTextElement::k_text;

igMetaObject *igTextElement::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextElement::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextElement::retrieveVTablePointer()
{
    igTextElement temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igTextElement::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igTextElement::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igFont::arkRegister, Gap::Attrs::igGeometryAttr::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igGeometryElement::arkRegisterInternal,
        Gap::Gui::igGeometryElement::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igTextElement",
        sizeof(igTextElement),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTextElement::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_font", "_geometryAttr", "_text" };
    static igMetaField **enumStorage[] = { &k_font, &k_geometryAttr, &k_text };
    static int offsets[] = { 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igFont::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Attrs::igGeometryAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault("");
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
