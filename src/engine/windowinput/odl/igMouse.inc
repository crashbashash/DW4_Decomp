#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/windowinput/igMouse.h"

namespace Gap {
namespace Display {

igMetaObject *igMouse::_Meta;
igMetaField *igMouse::k_buttonDown;
igMetaField *igMouse::k_positionX;
igMetaField *igMouse::k_positionY;
igMetaField *igMouse::k_attachedWindow;
igMetaField *igMouse::k_isNormal;
igMetaField *igMouse::k_normalizedX;
igMetaField *igMouse::k_normalizedY;

igMetaObject *igMouse::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMouse::retrieveVTablePointer()
{
    igMouse temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igMouse::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMouse::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igWindow::arkRegister, 0 };

    _libIGDisplay_Init();
    return igArkRegister(
        false,
        &_Meta,
        igEventProducer::arkRegisterInternal,
        igEventProducer::getClassMeta,
        getClassMetaSafe,
        "igMouse",
        sizeof(igMouse),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMouse::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolArrayMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_buttonDown", "_positionX", "_positionY", "_attachedWindow", "_isNormal", "_normalizedX", "_normalizedY" };
    static igMetaField **enumStorage[] = { &k_buttonDown, &k_positionX, &k_positionY, &k_attachedWindow, &k_isNormal, &k_normalizedX, &k_normalizedY };
    static int offsets[] = { 8, 12, 14, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igBoolArrayMetaField *metaField = (igBoolArrayMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_num = 3;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igWindow::getClassTypeLazy();
        metaField->_resetMethod = 3;
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
