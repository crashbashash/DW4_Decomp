namespace Gap {
namespace Gui {

igMetaObject *igCharMetricsList::_Meta;
igMetaField *igCharMetricsList::k_data;

igMetaObject *igCharMetricsList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCharMetricsList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharMetricsList::retrieveVTablePointer()
{
    igCharMetricsList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharMetricsList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharMetricsList::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igCharMetricsList",
        sizeof(igCharMetricsList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCharMetricsList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igCharMetricsMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
