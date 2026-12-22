namespace Gap {
namespace Gfx {

igMetaObject *igPrimLengthArray1_1::_Meta;

igMetaObject *igPrimLengthArray1_1::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPrimLengthArray1_1::retrieveVTablePointer()
{
    igPrimLengthArray1_1 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPrimLengthArray1_1::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPrimLengthArray1_1::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igPrimLengthArray::arkRegisterInternal,
        igPrimLengthArray::getClassMeta,
        getClassMetaSafe,
        "igPrimLengthArray1_1",
        sizeof(igPrimLengthArray1_1),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

igMetaField *igPrimLengthArray1_1::k_lengthData;

void igPrimLengthArray1_1::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_lengthData");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igUnsignedIntMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->setDefault(0);
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
        metaField->_externalEnumStorage = &k_lengthData;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
