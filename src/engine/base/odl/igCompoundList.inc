namespace Gap {
namespace Opt {

igMetaObject *igCompoundList::_Meta;
igMetaField *igCompoundList::k_count;
igMetaField *igCompoundList::k_capacity;
igMetaField *igCompoundList::k_data;

igMetaObject *igCompoundList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompoundList::retrieveVTablePointer()
{
    igCompoundList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompoundList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompoundList::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCompoundList",
        sizeof(igCompoundList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCompoundList::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_count", "_capacity", "_data" };
    static igMetaField **enumStorage[] = { &k_count, &k_capacity, &k_data };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

