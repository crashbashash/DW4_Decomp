namespace Gap {
namespace Core {

igMetaObject *igStructMetaField::_Meta;
igStructMetaField *igStructMetaField::_MetaField;
igUnsignedShortMetaField *igStructMetaField::k_size;
igMetaField *igStructMetaField::k_alignment;
igMetaField *igStructMetaField::k_cppConstructor;
igMetaField *igStructMetaField::k_cppDestructor;

igStructMetaField *igStructMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStructMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igStructMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStructMetaField::retrieveVTablePointer()
{
    igStructMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStructMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStructMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igStructMetaField",
        sizeof(igStructMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

static inline void releaseField(igMetaField *f) {
    f->release();
}

namespace Gap {
namespace Core {

void igStructMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_alignment", "_cppConstructor", "_cppDestructor" };
    static igMetaField **enumStorage[] = { &k_alignment, &k_cppConstructor, &k_cppDestructor };
    static int offsets[] = { 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getMetaField("_size");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igUnsignedShortMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(1);
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = (igMetaField **)&k_size;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igStructMetaField::arkRegisterMetaValidate()
{
    igStructMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igStructMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField = _MetaField;
        if (metaField != 0) {
            getMetaFieldTypes()->append(metaField);
            {
                igObject *held = _MetaField;
                held->release();
            }
            _MetaField->_internalIndex = (short)(getMetaFieldTypes()->_count - 1);
            _MetaField->validate();
        }
    }
}
}
}

