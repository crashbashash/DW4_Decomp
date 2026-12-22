namespace Gap {
namespace Insight {

igMetaObject *igInsightCore::_Meta;
igMetaField *igInsightCore::k_managerList;
igMetaField *igInsightCore::k_scheduler;
igMetaField *igInsightCore::k_infoList;
igMetaField *igInsightCore::k_window;
igMetaField *igInsightCore::k_visualContext;
igMetaField *igInsightCore::k_rendererList;
igMetaField *igInsightCore::k_dispatcher;
igMetaField *igInsightCore::k_windowResizeReceiver;
igMetaField *igInsightCore::k_messenger;
igMetaField *igInsightCore::k_clearRenderer;
igMetaField *igInsightCore::k_timer;
igMetaField *igInsightCore::k_frames;
igMetaField *igInsightCore::k_currentTime;
igMetaField *igInsightCore::k_frameTime;
igMetaField *igInsightCore::k_currentToWorldTimeFactor;
igMetaField *igInsightCore::k_worldTime;
igMetaField *igInsightCore::k_traversalTime;
igMetaField *igInsightCore::k_outputTime;
igMetaField *igInsightCore::k_plugins;

igInsightCore *igInsightCore::_instantiateFromPool(igMemoryPoolView *allocator) {
    arkRegister();
    return (igInsightCore *)igMetaObject_CreateInstance(_Meta, allocator);
}

igMetaObject *igInsightCore::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInsightCore::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInsightCore::retrieveVTablePointer()
{
    igInsightCore temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igInsightCore::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igInsightCore::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Insight::igInfoManagerOrderedList::arkRegister, Gap::Insight::igInsightScheduler::arkRegister, Gap::Core::igInfoList::arkRegister, Gap::Display::igWindow::arkRegister, Gap::Gfx::igVisualContext::arkRegister, Gap::Gui::igRendererOrderedList::arkRegister, Gap::Gui::igEventDispatcher::arkRegister, Gap::Insight::igWindowResizeEventReceiver::arkRegister, Gap::Insight::igMessenger::arkRegister, Gap::Gui::igClearRenderer::arkRegister, Gap::Core::igTimer::arkRegister, Gap::Insight::igInsightPluginList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igInsightCore",
        sizeof(igInsightCore),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Insight::igInsightCore::arkRegisterUser,
        regFunctions
    );
}

void igInsightCore::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_managerList", "_scheduler", "_infoList", "_window", "_visualContext", "_rendererList", "_dispatcher", "_windowResizeReceiver", "_messenger", "_clearRenderer", "_timer", "_frames", "_currentTime", "_frameTime", "_currentToWorldTimeFactor", "_worldTime", "_traversalTime", "_outputTime", "_plugins" };
    static igMetaField **enumStorage[] = { &k_managerList, &k_scheduler, &k_infoList, &k_window, &k_visualContext, &k_rendererList, &k_dispatcher, &k_windowResizeReceiver, &k_messenger, &k_clearRenderer, &k_timer, &k_frames, &k_currentTime, &k_frameTime, &k_currentToWorldTimeFactor, &k_worldTime, &k_traversalTime, &k_outputTime, &k_plugins };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 19);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Insight::igInfoManagerOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Insight::igInsightScheduler::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Display::igWindow::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Gfx::igVisualContext::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Gui::igRendererOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Gui::igEventDispatcher::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Insight::igWindowResizeEventReceiver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Insight::igMessenger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Gui::igClearRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Core::igTimer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_metaObject = (int)Gap::Insight::igInsightPluginList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igInsightCore::arkRegisterUser() {
    userRegister();
}
}
}
