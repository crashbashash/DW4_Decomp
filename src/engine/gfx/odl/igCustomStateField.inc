namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateField::_Meta;
igMetaField *igCustomStateField::k_stateCollectionHandle;
igMetaField *igCustomStateField::k_stateField;

igCustomStateField *igCustomStateField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCustomStateField *)_Meta->createInstance(pool);
}

igMetaObject *igCustomStateField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateField::retrieveVTablePointer()
{
    igCustomStateField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCustomStateField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCustomStateField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igCustomStateField",
        sizeof(igCustomStateField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCustomStateField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stateCollectionHandle", "_stateField" };
    static igMetaField **enumStorage[] = { &k_stateCollectionHandle, &k_stateField };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
