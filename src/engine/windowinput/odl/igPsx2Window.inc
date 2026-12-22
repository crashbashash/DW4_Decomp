namespace Gap {
namespace Display {

igMetaObject *igPsx2Window::_Meta;
igMetaField *igPsx2Window::k_width;
igMetaField *igPsx2Window::k_height;
igMetaField *igPsx2Window::k_originX;
igMetaField *igPsx2Window::k_originY;
igMetaField *igPsx2Window::k_vc;
igMetaField *igPsx2Window::k_controllerEnabled;
igMetaField *igPsx2Window::k_winName;
igMetaField *igPsx2Window::k_renderDestinationHandle;
igMetaField *igPsx2Window::k_open;
igMetaField *igPsx2Window::k_bpp;
igMetaField *igPsx2Window::k_alpha;
igMetaField *igPsx2Window::k_bppDepth;

igMetaObject *igPsx2Window::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Window::retrieveVTablePointer()
{
    igPsx2Window temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2Window::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Window::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igWindow::arkRegisterInternal,
        igWindow::getClassMeta,
        getClassMetaSafe,
        "igPsx2Window",
        sizeof(igPsx2Window),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Window::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_width", "_height", "_originX", "_originY", "_vc", "_controllerEnabled", "_winName", "_renderDestinationHandle", "_open", "_bpp", "_alpha", "_bppDepth" };
    static igMetaField **enumStorage[] = { &k_width, &k_height, &k_originX, &k_originY, &k_vc, &k_controllerEnabled, &k_winName, &k_renderDestinationHandle, &k_open, &k_bpp, &k_alpha, &k_bppDepth };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(640);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(448);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(24);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(8);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(32);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igWindow::getClassMetaSafe;
}
}
}
