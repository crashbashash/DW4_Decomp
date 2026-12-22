namespace Gap {
namespace Core {

igMetaObject *igCompoundMetaField::_Meta;
igCompoundMetaField *igCompoundMetaField::_MetaField;
igMetaField *igCompoundMetaField::k_fieldList;

igMetaObject *igCompoundMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igCompoundMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompoundMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaFieldList::arkRegister, arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igCompoundMetaField",
        sizeof(igCompoundMetaField),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCompoundMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_fieldList" };
    static igMetaField **enumStorage[] = { &k_fieldList };
    static int offsets[] = { 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaFieldList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igCompoundMetaField::arkRegisterMetaValidate()
{
    igCompoundMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCompoundMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

unsigned short igCompoundMetaField::computeSize()
{
    return 1;
}

void igCompoundMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}

void igCompoundMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
}
}
}

