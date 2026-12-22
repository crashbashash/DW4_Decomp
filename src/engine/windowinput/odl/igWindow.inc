namespace Gap {
namespace Display {

igMetaObject *igWindow::_Meta;

igWindow *igWindow::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igWindow *)_Meta->createInstance(pool);
}

igMetaObject *igWindow::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igWindow::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igEventProducer::arkRegisterInternal,
        igEventProducer::getClassMeta,
        getClassMetaSafe,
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

    metaObject->_abstractProxy = igPsx2Window::getClassMetaSafe;
}
}
}
