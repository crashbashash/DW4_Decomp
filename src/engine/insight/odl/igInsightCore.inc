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

igInsightCore *igInsightCore::_instantiateFromPool(igMemoryPool *allocator) {
    arkRegister();
    return (igInsightCore *)_Meta->createInstance(allocator);
}

igMetaObject *igInsightCore::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInsightCore::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInsightCore::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInfoManagerOrderedList::arkRegister, igInsightScheduler::arkRegister, igInfoList::arkRegister, igWindow::arkRegister, igVisualContext::arkRegister, igRendererOrderedList::arkRegister, igEventDispatcher::arkRegister, igWindowResizeEventReceiver::arkRegister, igMessenger::arkRegister, igClearRenderer::arkRegister, igTimer::arkRegister, igInsightPluginList::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igInsightCore",
        sizeof(igInsightCore),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igInsightCore::arkRegisterUser,
        regFunctions
    );
}

void igInsightCore::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_managerList", "_scheduler", "_infoList", "_window", "_visualContext", "_rendererList", "_dispatcher", "_windowResizeReceiver", "_messenger", "_clearRenderer", "_timer", "_frames", "_currentTime", "_frameTime", "_currentToWorldTimeFactor", "_worldTime", "_traversalTime", "_outputTime", "_plugins" };
    static igMetaField **enumStorage[] = { &k_managerList, &k_scheduler, &k_infoList, &k_window, &k_visualContext, &k_rendererList, &k_dispatcher, &k_windowResizeReceiver, &k_messenger, &k_clearRenderer, &k_timer, &k_frames, &k_currentTime, &k_frameTime, &k_currentToWorldTimeFactor, &k_worldTime, &k_traversalTime, &k_outputTime, &k_plugins };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 19);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInfoManagerOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igInsightScheduler::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igWindow::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igRendererOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igEventDispatcher::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igWindowResizeEventReceiver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igMessenger::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igClearRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igTimer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igInsightPluginList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igInsightCore::arkRegisterUser() {
    userRegister();
}
}
}
