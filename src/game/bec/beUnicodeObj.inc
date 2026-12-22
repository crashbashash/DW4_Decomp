namespace Gap {
namespace Bec {

igMetaObject *beUnicodeObj::_Meta;
igMetaField *beUnicodeObj::k_buffer;

beUnicodeObj *beUnicodeObj::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beUnicodeObj *)_Meta->createInstance(pool);
}

igMetaObject *beUnicodeObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beUnicodeObj::retrieveVTablePointer()
{
    beUnicodeObj temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beUnicodeObj::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beUnicodeObj::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beUnicodeObj",
        sizeof(beUnicodeObj),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beUnicodeObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_buffer" };
    static igMetaField **enumStorage[] = { &k_buffer };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igUnsignedShortMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

