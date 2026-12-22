namespace Gap {
namespace Core {

igMetaObject *igDependencyMetaField::_Meta;
igDependencyMetaField *igDependencyMetaField::_MetaField;

igMetaObject *igDependencyMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDependencyMetaField::retrieveVTablePointer()
{
    igDependencyMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDependencyMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDependencyMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCompoundMetaField::arkRegisterInternal,
        igCompoundMetaField::getClassMeta,
        getClassMetaSafe,
        "igDependencyMetaField",
        sizeof(igDependencyMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igDependencyMetaField::arkRegisterMetaValidate()
{
    igDependencyMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igDependencyMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igDependencyMetaField *igDependencyMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}

unsigned short igDependencyMetaField::computeSize()
{
    return sizeof(igDependency);
}

void igDependencyMetaField::initDefaults()
{
    arkRegisterCompoundFields(_fieldList);
}
}
}

Gap::Core::igInternalStringPool *Gap::Core::igInternalStringPool::_defaultStringPool;

namespace Gap {
namespace Core {

void igDependencyMetaField::arkRegisterCompoundFields(igMetaFieldList *fieldList)
{
    {
        igMetaField *field = igRawRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_before");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = offsetof(igDependency, _before);
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
    {
        igMetaField *field = igRawRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        {
            igStringRef name("_after");
            field->setFieldName((void **)&name.p);
        }
        field->_offset = offsetof(igDependency, _after);
        field->validate();
        ((igObjectList *)fieldList)->append(field);
        field->release();
    }
}
}
}

