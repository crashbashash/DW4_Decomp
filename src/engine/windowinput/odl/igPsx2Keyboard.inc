#include "dw4/core/igCharMetaField.h"
#include "dw4/windowinput/igPsx2Keyboard.h"

namespace Gap {
namespace Display {

igMetaObject *igPsx2Keyboard::_Meta;
igMetaField *igPsx2Keyboard::k_connection;
igMetaField *igPsx2Keyboard::k_recvData;
igMetaField *igPsx2Keyboard::k_irxGood;

igPsx2Keyboard *igPsx2Keyboard::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2Keyboard *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2Keyboard::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Keyboard::retrieveVTablePointer()
{
    igPsx2Keyboard temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igPsx2Keyboard::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Keyboard::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2IopRpcConnection::arkRegister, 0 };

    _libIGDisplay_Init();
    return igArkRegister(
        false,
        &_Meta,
        igKeyboard::arkRegisterInternal,
        igKeyboard::getClassMeta,
        getClassMetaSafe,
        "igPsx2Keyboard",
        sizeof(igPsx2Keyboard),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Keyboard::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_connection", "_recvData", "_irxGood" };
    static igMetaField **enumStorage[] = { &k_connection, &k_recvData, &k_irxGood };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2IopRpcConnection::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
