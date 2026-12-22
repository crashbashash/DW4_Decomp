namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateCollection::_Meta;
igMetaField *igCustomStateCollection::k_name;
igMetaField *igCustomStateCollection::k_flags;

igCustomStateCollection *igCustomStateCollection::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCustomStateCollection *)_Meta->createInstance(pool);
}

igMetaObject *igCustomStateCollection::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateCollection::retrieveVTablePointer()
{
    igCustomStateCollection temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCustomStateCollection::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCustomStateCollection::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCustomState::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCustomStateCollection",
        sizeof(igCustomStateCollection),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCustomStateCollection::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_name", "_flags" };
    static igMetaField **enumStorage[] = { &k_name, &k_flags };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("");
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
