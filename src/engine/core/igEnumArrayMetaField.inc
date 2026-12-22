namespace Gap {
namespace Core {

igMetaObject *igEnumArrayMetaField::_Meta;
igEnumArrayMetaField *igEnumArrayMetaField::_MetaField;
igMetaField *igEnumArrayMetaField::k_num;

igMetaEnum *igDriverDatabase::SECTION_OVERRIDE_MODE_Meta;
}
}

namespace Gap {
namespace Core {

igEnumArrayMetaField *igEnumArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igEnumArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igEnumArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnumArrayMetaField::retrieveVTablePointer()
{
    igEnumArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnumArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnumArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEnumMetaField::arkRegisterInternal,
        igEnumMetaField::getClassMeta,
        getClassMetaSafe,
        "igEnumArrayMetaField",
        sizeof(igEnumArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnumArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igEnumArrayMetaField::arkRegisterMetaValidate()
{
    igEnumArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igEnumArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

