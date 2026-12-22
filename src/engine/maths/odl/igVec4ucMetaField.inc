namespace Gap {
namespace Math {

igMetaObject *igVec4ucMetaField::_Meta;
igVec4ucMetaField *igVec4ucMetaField::_MetaField;

igMetaObject *igVec4ucMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec4ucMetaField::retrieveVTablePointer()
{
    igVec4ucMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec4ucMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec4ucMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igVec4ucMetaField",
        sizeof(igVec4ucMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igVec4ucMetaField::arkRegisterMetaValidate()
{
    igVec4ucMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVec4ucMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igVec4ucMetaField *igVec4ucMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
