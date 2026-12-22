namespace Gap {
namespace Gui {

igMetaObject *igWindowSizeObserver::_Meta;

igWindowSizeObserver *igWindowSizeObserver::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igWindowSizeObserver *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igWindowSizeObserver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igWindowSizeObserver::arkRegisterInternal()
{
    _libIGGui_Init();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igWindowSizeObserver",
        sizeof(igWindowSizeObserver),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
