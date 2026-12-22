namespace Gap {
namespace Viewer {

igMetaObject *igViewerLoadingFileMessage::_Meta;
igMetaField *igViewerLoadingFileMessage::k_current;
igMetaField *igViewerLoadingFileMessage::k_filename;

igViewerLoadingFileMessage *igViewerLoadingFileMessage::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igViewerLoadingFileMessage *)_Meta->createInstance(pool);
}

igMetaObject *igViewerLoadingFileMessage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerLoadingFileMessage::retrieveVTablePointer()
{
    igViewerLoadingFileMessage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerLoadingFileMessage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerLoadingFileMessage::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMessage::arkRegisterInternal,
        igMessage::getClassMeta,
        getClassMetaSafe,
        "igViewerLoadingFileMessage",
        sizeof(igViewerLoadingFileMessage),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igViewerLoadingFileMessage::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_current", "_filename" };
    static igMetaField **enumStorage[] = { &k_current, &k_filename };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault("");
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

