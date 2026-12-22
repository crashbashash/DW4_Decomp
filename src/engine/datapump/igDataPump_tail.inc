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

igDataPumpList *igDataPumpInfo::getList()
{
    return _dataPumpList;
}

int igDataPumpInfo::append(igDataPump *pump) {
    _dataPumpList->append(pump);
    return 1;
}

int igDataPumpManager::update(long long time) {
    for (int i = 0, count = _dataPumpList->getCount(); i < count; i++) {
        _dataPumpList->get(i)->update(time);
    }
    return 1;
}

int igDataPumpManager::appendList(igDataPumpList *list) {
    for (int i = 0, count = list->getCount(); i < count; i++) {
        _dataPumpList->append(list->get(i));
    }
    return 1;
}

int igDataPumpManager::appendInfo(igDataPumpInfo *info) {
    appendList(info->getList());
    return 1;
}

int igMatrixStack::pushPreMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        igMatrix44f_PreMultiply(getTop().m, matrix.m);
    }
    return index;
}

int igMatrixStack::pushPostMultiply(const igMatrix44f &matrix) {
    int index = _count;
    if (index == 0) {
        push(matrix);
    } else {
        index = push();
        float *top = getTop().m;
        igMatrix44f_Multiply(top, top, matrix.m);
    }
    return index;
}

void igMatrixStack::preMultiply(const igMatrix44f &matrix) {
    igMatrix44f_PreMultiply(getTop().m, matrix.m);
}

void igMatrixStack::postMultiply(const igMatrix44f &matrix) {
    float *top = getTop().m;
    igMatrix44f_Multiply(top, top, matrix.m);
}
}
}
