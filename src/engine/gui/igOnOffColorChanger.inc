namespace Gap {
namespace Gui {

igMetaObject *igOnOffColorChanger::_Meta;

igMetaObject *igOnOffColorChanger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igOnOffColorChanger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOnOffColorChanger::retrieveVTablePointer()
{
    igOnOffColorChanger temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igOnOffColorChanger::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igOnOffColorChanger::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igBasicColorChanger::arkRegisterInternal,
        Gap::Gui::igBasicColorChanger::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igOnOffColorChanger",
        sizeof(igOnOffColorChanger),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

