namespace Gap {
namespace Gui {

igMetaObject *igWindowSizeObserver::_Meta;

igWindowSizeObserver *igWindowSizeObserver::_instantiateFromPool(igMemoryPoolView *pool) {
    arkRegister();
    return (igWindowSizeObserver *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igWindowSizeObserver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igWindowSizeObserver::retrieveVTablePointer()
{
    igWindowSizeObserver temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igWindowSizeObserver::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igWindowSizeObserver::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gui::igView::arkRegisterInternal,
        Gap::Gui::igView::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igWindowSizeObserver",
        sizeof(igWindowSizeObserver),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

