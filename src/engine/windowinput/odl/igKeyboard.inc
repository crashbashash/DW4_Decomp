#include "dw4/windowinput/igKeyboard.h"

namespace Gap {
namespace Display {

igMetaObject *igKeyboard::_Meta;
igMetaField *igKeyboard::k_attachedWindow;

igMetaObject *igKeyboard::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igKeyboard::retrieveVTablePointer()
{
    igKeyboard temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igKeyboard::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igKeyboard::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igWindow::arkRegister, 0 };

    _libIGDisplay_Init();
    return igArkRegister(
        false,
        &_Meta,
        igEventProducer::arkRegisterInternal,
        igEventProducer::getClassMeta,
        getClassMetaSafe,
        "igKeyboard",
        sizeof(igKeyboard),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igKeyboard::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_attachedWindow" };
    static igMetaField **enumStorage[] = { &k_attachedWindow };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igWindow::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
