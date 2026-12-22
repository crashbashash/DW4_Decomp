namespace Gap {
namespace Display {

igMetaObject *igWindow::_Meta;

igWindow *igWindow::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igWindow *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igWindow::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igWindow::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igWindow::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igWindow::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Display::igEventProducer::arkRegisterInternal,
        Gap::Display::igEventProducer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igWindow",
        sizeof(igWindow),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igWindow::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Display::igPsx2Window::getClassMetaSafe;
}
}
}
