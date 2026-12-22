namespace Gap {
namespace Display {

igMetaObject *igControllerManager::_Meta;
igMetaField *igControllerManager::k_controllers;

igMetaObject *igControllerManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igControllerManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igControllerManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igControllerManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Display::igControllerList::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Display::igEventProducer::arkRegisterInternal,
        Gap::Display::igEventProducer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igControllerManager",
        sizeof(igControllerManager),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igControllerManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_controllers" };
    static igMetaField **enumStorage[] = { &k_controllers };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Display::igControllerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Display::igPsx2ControllerManager::getClassMetaSafe;
}
}
}
