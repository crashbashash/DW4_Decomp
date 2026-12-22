namespace Gap {
namespace Bec {

void ParticleInfo::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    if (resetPersistent) {
        memset(_points, 0, sizeof(_points));
        memset(_numControls, 0, sizeof(_numControls));
    }
}

void beBinDataObject::userRelease() {
    if (_dataBuffer != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_dataBuffer);
        _dataBuffer = 0;
    }
    igObject::userRelease();
}

void beLuaDataObject::userRelease() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    igObject::userRelease();
}

void beNumVerData::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    if (fromPersistentObject == false) {
        for (int i = 0; i < 6; i++) {
            igSmartPointer<beNumVerInsideData> item = beNumVerInsideData::_instantiateRefFromPool(userPool(this));
            _verDataList->append(item);
        }
    }
}

void beNumVerData::userRelease() {
    beNumVerInsideDataList *list = _verDataList;
    if (list->getCount() > 0) {
        list->removeAll();
    }
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

void beSaveDataDeliver::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSaveDataDeliver::userRelease() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    _size = 0;
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

void beSvPlatDataGC::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvPlatDataGC::userRelease() {
    if (_banTplData != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_banTplData);
    }
    if (_iconTplData != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_iconTplData);
    }
    _banTplData = 0;
    _iconTplData = 0;
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

void beSvPs2McImage128k::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    if (fromPersistentObject == false) {
        _data = (char *)Gap::Core::igMemory::igMalloc(0x20000);
    }
}

void beSvPs2McImage128k::userRelease() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

void beXboxImage24k::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    if (fromPersistentObject == false) {
        _data = (char *)Gap::Core::igMemory::igMalloc(0x6000);
        _dataSize = 0x6000;
    }
}

void beXboxImage24k::userRelease() {
    if (_data != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_data);
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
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

