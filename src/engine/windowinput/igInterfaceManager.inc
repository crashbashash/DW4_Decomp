namespace Gap {
namespace Display {

igMetaObject *igInterfaceManager::_Meta;
igMetaField *igInterfaceManager::k_devices;

igMetaObject *igInterfaceManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInterfaceManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igInterfaceManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Display::igEventProducerList::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igInterfaceManager",
        sizeof(igInterfaceManager),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igInterfaceManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igObjectRefMetaField_Create };
    static const char *names[] = { "_devices" };
    static igMetaField **enumStorage[] = { &k_devices };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Display::igEventProducerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Display::igDefaultInterfaceManager::getClassMetaSafe;
}
}
}

