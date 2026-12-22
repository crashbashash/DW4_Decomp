namespace Gap {
namespace Bec {

igMetaObject *beFileChkObj::_Meta;
igMetaField *beFileChkObj::k_fd;

beFileChkObj *beFileChkObj::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beFileChkObj *)_Meta->createInstance(pool);
}

igMetaObject *beFileChkObj::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFileChkObj::retrieveVTablePointer()
{
    beFileChkObj temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFileChkObj::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFileChkObj::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFile::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beFileChkObj",
        sizeof(beFileChkObj),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFileChkObj::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_fd" };
    static igMetaField **enumStorage[] = { &k_fd };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFile::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

