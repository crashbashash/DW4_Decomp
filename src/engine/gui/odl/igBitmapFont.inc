namespace Gap {
namespace Gui {

igMetaObject *igBitmapFont::_Meta;
igMetaField *igBitmapFont::k_charMetricsList;
igMetaField *igBitmapFont::k_textureBind;

igMetaObject *igBitmapFont::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBitmapFont::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBitmapFont::retrieveVTablePointer()
{
    igBitmapFont temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igBitmapFont::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igBitmapFont::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igCharMetricsList::arkRegister, Gap::Attrs::igTextureBindAttr::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igFont::arkRegisterInternal,
        Gap::Gui::igFont::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igBitmapFont",
        sizeof(igBitmapFont),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBitmapFont::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_charMetricsList", "_textureBind" };
    static igMetaField **enumStorage[] = { &k_charMetricsList, &k_textureBind };
    static int offsets[] = { 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igCharMetricsList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Attrs::igTextureBindAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
