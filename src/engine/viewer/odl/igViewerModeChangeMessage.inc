namespace Gap {
namespace Viewer {

igMetaObject *igViewerModeChangeMessage::_Meta;
igMetaField *igViewerModeChangeMessage::k_state;
igMetaField *igViewerModeChangeMessage::k_mode;

igMetaObject *igViewerModeChangeMessage::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewerModeChangeMessage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerModeChangeMessage::retrieveVTablePointer()
{
    igViewerModeChangeMessage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerModeChangeMessage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerModeChangeMessage::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMessage::arkRegisterInternal,
        igMessage::getClassMeta,
        getClassMetaSafe,
        "igViewerModeChangeMessage",
        sizeof(igViewerModeChangeMessage),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igViewerModeChangeMessage::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_state", "_mode" };
    static igMetaField **enumStorage[] = { &k_state, &k_mode };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

