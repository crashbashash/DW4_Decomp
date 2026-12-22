namespace Gap {
namespace Utils {

void igDataPump::setDestByFieldName(const igSmartPointer<igObject> &destObj, const char *destName) {
    _destObj = destObj;
    _destMeta = (igMetaField *)igMetaObject_FindFieldByName(destObj->getMeta(), destName);
    _destMetaClassName = (const char *)((::igMetaObject *)_destMeta->_parentMetaObject)->_name;
    _destMetaFieldName = _destMeta->_fieldName.p;
}

void igDataPump::setDataPumpInterface(const igSmartPointer<igDataPumpInterface> &dpi) {
    _dpi = dpi;
}

int igDataPump::update(long long time) {
    igSmartPointer<igMetaField> output(_dpi->getOutputField(), kRetainReference);
    igMetaObject *destType = _destMeta->getMeta();
    if (isNotOfType(output->getMeta(), destType)) {
        return 0;
    }
    _dpi->update(time);
    _destMeta->setFromMemory(_destObj, (char *)(igDataPumpInterface *)_dpi + output->_offset);
    static igMetaField *invarianceFunctionField;
    if (invarianceFunctionField == 0) {
        invarianceFunctionField = (igMetaField *)igMetaObject_FindFieldByName(Gap::Core::igMetaField::getClassMeta(), "_invarianceFunction");
    }
    Notify notify = *(Notify *)((char *)(igMetaField *)_destMeta + invarianceFunctionField->_offset);
    if (notify != 0) {
        notify((int)(::igObject *)(igObject *)_destObj);
    }
    return 1;
}

void igDataPump::userPostLoad() {
    igSmartPointer< ::igMetaObject> meta;
    meta = (::igMetaObject *)igObjectSystem_FindMetaByNameDefault(_destMetaClassName);
    if (meta != 0) {
        _destMeta = (igMetaField *)igMetaObject_FindFieldByName(meta, _destMetaFieldName);
    }
}

void igDataPump::userPreWrite()
{

}
}
}
