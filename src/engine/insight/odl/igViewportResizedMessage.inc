namespace Gap {
namespace Insight {

igMetaObject *igViewportResizedMessage::_Meta;
igMetaField *igViewportResizedMessage::k_origin;
igMetaField *igViewportResizedMessage::k_size;

igViewportResizedMessage *igViewportResizedMessage::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igViewportResizedMessage *)_Meta->createInstance(pool);
}

igMetaObject *igViewportResizedMessage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewportResizedMessage::retrieveVTablePointer()
{
    igViewportResizedMessage temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewportResizedMessage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewportResizedMessage::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMessage::arkRegisterInternal,
        igMessage::getClassMeta,
        getClassMetaSafe,
        "igViewportResizedMessage",
        sizeof(igViewportResizedMessage),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igViewportResizedMessage::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool };
    static const char *names[] = { "_origin", "_size" };
    static igMetaField **enumStorage[] = { &k_origin, &k_size };
    static int offsets[] = { 8, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
