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
    if (((igMetaObject_IsOfType(output->getMeta(), destType) != 0) ^ 1) != 0) {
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
    igSmartPointer< ::igObject> meta;
    meta = (::igObject *)igObjectSystem_FindMetaByNameDefault(_destMetaClassName.p);
    if (meta.get() != 0) {
        _destMeta = (igMetaField *)igMetaObject_FindFieldByName((igMetaObject *)(meta.get()), _destMetaFieldName.p);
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
    int i;
    int count;

    count = _dataPumpList->_count;
    for (i = 0; i < count; i++) {
        ((igDataPump **)_dataPumpList->_data)[i]->update(time);
    }
    return 1;
}

int igDataPumpManager::appendList(igDataPumpList *list) {
    int i;
    int count;

    count = list->_count;
    for (i = 0; i < count; i++) {
        _dataPumpList->append(((igDataPump **)list->_data)[i]);
    }
    return 1;
}

int igDataPumpManager::appendInfo(igDataPumpInfo *info) {
    appendList(info->getList());
    return 1;
}
}
}

typedef float igMatrixStackEntry[16];

static inline int matrixCount(const igMatrixStack *stack) { return stack->_count; }

namespace Gap {
namespace Utils {

int igMatrixStack::pushPreMultiply(const float *matrix) {
    int index;
    int count;
    igMatrixStackEntry *matrices;

    index = _count;
    if (index == 0) {
        if (index < _capacity) {
            _count = matrixCount((::igMatrixStack *)this) + 1;
        } else {
            ((Gap::Core::igDataList *)this)->resizeAndSetCount(index + 1, 0x40);
        }
        igMatrix44f_Copy(((igMatrixStackEntry *)_data)[index], matrix);
    } else {
        count = matrixCount((::igMatrixStack *)this);
        if (count == 0) {
            index = 0;
        } else {
            if (index < _capacity) {
                _count = count + 1;
            } else {
                ((Gap::Core::igDataList *)this)->resizeAndSetCount(index + 1, 0x40);
            }
            matrices = (igMatrixStackEntry *)_data;
            igMatrix44f_Copy(matrices[index], matrices[index - 1]);
        }
        igMatrix44f_PreMultiply(((igMatrixStackEntry *)_data)[_count - 1], matrix);
    }
    return index;
}

int igMatrixStack::pushPostMultiply(const float *matrix) {
    float *top;
    igMatrixStackEntry *matrices;
    int count;
    int index;

    index = matrixCount((::igMatrixStack *)this);
    if (index == 0) {
        if (index < _capacity) {
            _count = _count + 1;
        } else {
            ((Gap::Core::igDataList *)this)->resizeAndSetCount(index + 1, 0x40);
        }
        igMatrix44f_Copy(((igMatrixStackEntry *)_data)[index], matrix);
    } else {
        count = _count;
        if (count == 0) {
            index = 0;
        } else {
            if (index < _capacity) {
                _count = count + 1;
            } else {
                ((Gap::Core::igDataList *)this)->resizeAndSetCount(index + 1, 0x40);
            }
            matrices = (igMatrixStackEntry *)_data;
            igMatrix44f_Copy(matrices[index], matrices[index - 1]);
        }
        top = ((igMatrixStackEntry *)_data)[_count - 1];
        igMatrix44f_Multiply(top, top, matrix);
    }
    return index;
}

void igMatrixStack::preMultiply(const float *matrix) {
    igMatrix44f_PreMultiply(((igMatrixStackEntry *)_data)[_count - 1], matrix);
}

void igMatrixStack::postMultiply(const float *matrix) {
    float *top;
    top = ((igMatrixStackEntry *)_data)[_count - 1];
    igMatrix44f_Multiply(top, top, matrix);
}
}
}

