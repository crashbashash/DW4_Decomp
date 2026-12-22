/* Functions of nine classes that stand behind all others at the end of the library, away from the rest of their class. All
 * are short and take the place of an engine class's own: mostly userInstantiate, when an object is made, and userRelease,
 * when it goes. That fits functions written inside the class, in a header: the compiler collects those, inline as they are,
 * and writes them out last. Hence the name of this file; the original headers are not known.
 * Many ask for the number of instances and do nothing with it. */
namespace Gap {
namespace Bec {

enum { DIGIT_CORNERS = 6 };
/* The buffers of beSvPs2McImage128k and beXboxImage24k, in bytes. */
enum { PS2_IMAGE_SIZE = 128 * 1024, XBOX_IMAGE_SIZE = 24 * 1024 };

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

/* A digit gets its six corners, those of two triangles. */
void beNumVerData::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    if (fromPersistentObject == false) {
        for (int i = 0; i < DIGIT_CORNERS; i++) {
            igSmartPointer<beNumVerInsideData> item = beNumVerInsideData::_instantiateRefFromPool(userPool(this));
            _verDataList->append(item);
        }
    }
}

/* A digit goes: it lets go of its corners, then the base class takes it apart. The number of instances is asked for and not
 * used, as in most functions here. */
void beNumVerData::userRelease() {
    beNumVerInsideDataList *corners = _verDataList;
    if (corners->getCount() > 0) {
        corners->removeAll();
    }
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

/* Adds nothing to the base class, like beSvPlatDataGC's below: the number of instances it asks for is not used. */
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
        _data = (char *)Gap::Core::igMemory::igMalloc(PS2_IMAGE_SIZE);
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
        _data = (char *)Gap::Core::igMemory::igMalloc(XBOX_IMAGE_SIZE);
        _dataSize = XBOX_IMAGE_SIZE;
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

