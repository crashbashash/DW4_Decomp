namespace Gap {
namespace Gui {

igMetaObject *igDefaultAspect::_Meta;
igMetaField *igDefaultAspect::k_elementList;

igMetaObject *igDefaultAspect::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDefaultAspect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDefaultAspect::retrieveVTablePointer()
{
    igDefaultAspect temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igDefaultAspect::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDefaultAspect::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igDefaultAspectElementList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igGuiComponentAspect::arkRegisterInternal,
        Gap::Gui::igGuiComponentAspect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDefaultAspect",
        sizeof(igDefaultAspect),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDefaultAspect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_elementList" };
    static igMetaField **enumStorage[] = { &k_elementList };
    static int offsets[] = { 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igDefaultAspectElementList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
