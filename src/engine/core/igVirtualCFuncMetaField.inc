namespace Gap {
namespace Core {

igMetaObject *igVirtualCFuncMetaField::_Meta;
igVirtualCFuncMetaField *igVirtualCFuncMetaField::_MetaField;

igMetaObject *igVirtualCFuncMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}
}
}

igArkCore *Gap::Core::ArkCore;

namespace Gap {
namespace Core {

void *igVirtualCFuncMetaField::retrieveVTablePointer()
{
    igVirtualCFuncMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVirtualCFuncMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVirtualCFuncMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igVirtualCFuncMetaField",
        sizeof(igVirtualCFuncMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igVirtualCFuncMetaField::arkRegisterMetaValidate()
{
    igVirtualCFuncMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVirtualCFuncMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

