namespace Gap {
namespace Display {

igMetaObject *igController::_Meta;
igMetaField *igController::k_buttonMap;
igMetaField *igController::k_isMapped;

igMetaObject *igController::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igController::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igController::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Display::igEventProducer::arkRegisterInternal,
        Gap::Display::igEventProducer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igController",
        sizeof(igController),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igController::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igMemoryRefMetaField_Create, igBoolMetaField_Create };
    static const char *names[] = { "_buttonMap", "_isMapped" };
    static igMetaField **enumStorage[] = { &k_buttonMap, &k_isMapped };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Display::igPsx2Controller::getClassMetaSafe;
}
}
}

