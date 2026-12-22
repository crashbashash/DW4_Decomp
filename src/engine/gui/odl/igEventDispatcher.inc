namespace Gap {
namespace Gui {

igMetaObject *igEventDispatcher::_Meta;
igMetaField *igEventDispatcher::k_receivers;
igMetaField *igEventDispatcher::k_controllerManager;

igMetaObject *igEventDispatcher::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEventDispatcher::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventDispatcher::retrieveVTablePointer()
{
    igEventDispatcher temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igEventDispatcher::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igEventDispatcher::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gui::igEventReceiverOrderedList::arkRegister, Gap::Display::igControllerManager::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Display::igInterfaceManager::arkRegisterInternal,
        Gap::Display::igInterfaceManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igEventDispatcher",
        sizeof(igEventDispatcher),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEventDispatcher::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_receivers", "_controllerManager" };
    static igMetaField **enumStorage[] = { &k_receivers, &k_controllerManager };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gui::igEventReceiverOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Display::igControllerManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
