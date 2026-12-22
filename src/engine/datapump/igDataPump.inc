namespace Gap {
namespace Utils {

void igDataPump::setDestByFieldName(const igSmartPointer<igObject> &destObj, const char *destName) {
    _destObj = destObj;
    _destMeta = destObj->getMeta()->getMetaField(destName);
    _destMetaClassName = _destMeta->_parentMetaObject->getName();
    _destMetaFieldName = _destMeta->_fieldName.p;
}

void igDataPump::setDataPumpInterface(const igSmartPointer<igDataPumpInterface> &dpi) {
    _dpi = dpi;
}

bool igDataPump::update(long long time) {
    igSmartPointer<igMetaField> output(_dpi->getMetaField());
    igMetaObject *destType = _destMeta->getMeta();
    if (output->getMeta()->isNotOfType(destType)) {
        return 0;
    }
    _dpi->update(time);
    _destMeta->setFromMemory(_destObj, (char *)_dpi.get() + output->_offset);
    static igMetaField *invarianceFunctionField;
    if (invarianceFunctionField == 0) {
        invarianceFunctionField = igMetaField::getClassMeta()->getMetaField("_invarianceFunction");
    }
    igFieldInvarianceFunction *invarianceFunction = *(igFieldInvarianceFunction **)((char *)_destMeta.get() + invarianceFunctionField->_offset);
    if (invarianceFunction != 0) {
        invarianceFunction(_destObj);
    }
    return 1;
}

void igDataPump::postFileRead() {
    igSmartPointer<igMetaObject> meta;
    meta = igMetaObject::findType(_destMetaClassName);
    if (meta != 0) {
        _destMeta = meta->getMetaField(_destMetaFieldName);
    }
}

void igDataPump::preWrite()
{

}
}
}
