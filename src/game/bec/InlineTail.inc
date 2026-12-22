namespace Gap {
namespace Bec {

void ParticleInfo::resetFields(int flag) {
    igObject::resetFields(flag);
    if (flag != 0) {
        memset(_points, 0, sizeof(_points));
        memset(_numControls, 0, sizeof(_numControls));
    }
}

void beBinDataObject::userDestruct() {
    if (_dataBuffer != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_dataBuffer);
        _dataBuffer = 0;
    }
    igObject::userDestruct();
}

void beLuaDataObject::userDestruct() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    igObject::userDestruct();
}

void beNumVerData::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    if (!(flag & 0xFF)) {
        for (int i = 0; i < 6; i++) {
            igSmartPointer<beNumVerInsideData> item = beNumVerInsideData::_instantiateRefFromPool(userPool(this));
            _verDataList->append(item);
        }
    }
}

void beNumVerData::userDestruct() {
    beNumVerInsideDataList *list = _verDataList;
    if (list->getCount() > 0) {
        list->removeAll();
    }
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

void beSaveDataDeliver::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
}

void beSaveDataDeliver::userDestruct() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    _size = 0;
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

void beSvPlatDataGC::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
}

void beSvPlatDataGC::userDestruct() {
    if (_banTplData != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_banTplData);
    }
    if (_iconTplData != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_iconTplData);
    }
    _banTplData = 0;
    _iconTplData = 0;
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

void beSvPs2McImage128k::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    if (!(flag & 0xFF)) {
        _data = (char *)Gap::Core::igMemory::igMalloc(0x20000);
    }
}

void beSvPs2McImage128k::userDestruct() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

void beXboxImage24k::userConstruct(int flag) {
    igObject::userConstruct(flag);
    getMeta()->getInstanceCount(true);
    if (!(flag & 0xFF)) {
        _data = (char *)Gap::Core::igMemory::igMalloc(0x6000);
        _dataSize = 0x6000;
    }
}

void beXboxImage24k::userDestruct() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userDestruct();
}

/* Hands the matrix to every synchronized transform too. */
void beTransformSync::setMatrix(const igMatrix44f *matrix) {
    _m = *matrix;
    int count = _syncTransformList->getCount();
    for (int i = 0; i < count; i++) {
        _syncTransformList->get(i)->setMatrix(matrix);
    }
}
}
}

