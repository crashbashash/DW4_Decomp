/* One metaobject record of an .igb file's metaobject table: from version 4 on; before that only the first three words.
 * The names follow the records, each with its class's written fields behind it. slotCount counts all fields of the class
 * but the run-time ones, those of its parents included. */
struct MetaTableRecord {
    int nameSize; int majorVersion; int minorVersion; int writtenFieldCount; int parentIndex; int slotCount;
};

/* One persistent field of a metaobject in the file: the index of its type in the file's field
 * types, its slot among the fields of the class that wrote it, and its size. */
struct MetaTableField { short typeIndex; short slot; short size; };

/* One type of metafield in the file; the names follow the records. */
struct MetaFieldTypeRecord { int nameSize; int majorVersion; int minorVersion; };

/* The 48-byte .igb header: the table sizes and counts, the magic cookie, then the version word whose
 * top bits carry the file's flags. */
struct IgbFileHeader {
    int entryBufferSize; int entryCount; int metaObjectBufferSize; int metaObjectCount; int objectBufferSize; int objectCount;
    int memoryRefBufferSize; int memoryRefCount; int metaFieldBufferSize; int metaFieldCount; int magicCookie; int magicVersion;
};

/* The flags of a file in the top bits of its version word. */
enum IgbFileFlag {
    kIgbHasMemoryPoolNames = 0x10000000,
    kIgbSharedEntries = 0x20000000,
    kIgbHasExternal = 0x40000000
};
#define IGB_HAS_INFO 0x80000000
/* A section of names opens with its size in bytes and their number, most with a version word between. */
struct IgbSectionHeader { int size; int version; int count; };
struct NameHeader { int size; int count; };

/* Versions of the format that changed the file: from 3 on the types of its fields stand before the classes, with the
 * alignments, which older files lack; from 4 on every class lists its written fields; from 5 on the external directories
 * and the info list's entry stand before the objects. 7 is the newest this library reads. */
enum { kVersionTypesFirst = 3, kVersionFieldLists = 4, kVersionExternalsFirst = 5, kNewestVersion = 7 };

/* The buffers the parts of a file are put together in begin on a multiple of this. */
enum { kBufferAlignment = 16 };

/* A record's length in the integers it is made of, for swapping their bytes. */
#define WORDS_OF(type) (sizeof(type) / sizeof(int))
#define SHORTS_OF(type) (sizeof(type) / sizeof(short))

inline bool igResult::failed() const { return v == g_resultFailure.v; }

namespace Gap {
namespace Core {
int igIGBFile::getReadSizeFromMemory(void *src) {
    int size = ((FieldRecordHead *)src)->size;
    if (_endianSwap) {
        igIntMetaField *intField = igIntMetaField::getMetaField();
        intField->endianSwapMemory(&size, 1);
    }
    return size;
}

/* Opens the named file in place of the one the object has; without a name, opens that one again. `e` is what it is opened
 * for, as in igFile::open. */
igResult igIGBFile::open(const char *fileName, igFile::OpenMode e) {
    if (fileName == 0 && _file == 0) {
        return g_resultFailure;
    }
    if (fileName == 0 && _file != 0) {
        return _file->open(e);
    }
    if (_file == 0 && fileName != 0) {
        _file = igSmartPointer<igFile>(igFile::_instantiateRefFromPool(_temporaryMemoryPool.p));
        if (_file == 0) {
            return g_resultFailure;
        }
        _file->setFileName(fileName);
        return _file->open(e);
    }
    _file->close();
    _file = igSmartPointer<igFile>(igFile::_instantiateRefFromPool(_temporaryMemoryPool.p));
    _file->setFileName(fileName);
    return _file->open(e);
}

void igIGBFile::close() {
    if (_file != 0) {
        _file->close();
        _file = 0;
    }
}

/* Names an unnamed directory after its file: the file name past the last path separator. */
void igIGBFile::setDirectoryNameBasedOnFileName() {
    if (_name.p == 0 || strcmp(_name.p, "") == 0) {
        const char *fileName = _file->_fileName.p;
        int start = strlen(fileName) - 1;
        while (start > 0 && fileName[start - 1] != '/' && fileName[start - 1] != '\\') {
            start--;
        }
        setName(fileName + start);
    }
}

igResult igIGBFile::writeOpen(const char *fileName) {
    if (_file == 0 && fileName == 0) {
        return g_resultFailure;
    }
    if (_file == 0) {
        if (open(fileName, igFile::kWriteBinary) == g_resultFailure) {
            if (fileName != 0) {
                _file = 0;
            }
            return g_resultFailure;
        }
        _autoOpened = 1;
    }
    if (_file == 0) {
        return g_resultFailure;
    }
    setDirectoryNameBasedOnFileName();
    _file->setOpenMode(igFile::kWriteBinary);
    return g_resultSuccess;
}

igResult igIGBFile::writeCreateMetaObjectList() {
    _metaObjectListInFile = igSmartPointer<igMetaObjectList>(igMetaObjectList::_instantiateRefFromPool(_temporaryMemoryPool.p));
    igMetaObject::appendUniqueMetaObjectToListWithParents(_metaObjectListInFile.p, igDirEntry::getClassMeta());
    igMetaObject *meta = igDirEntry::getClassMeta();
    unsigned int derivedCount = (unsigned int)meta->getDerivedTypeCount();
    for (unsigned int i = 0; i < derivedCount; i++) {
        _metaObjectListInFile->appendUnique(meta->getDerivedType((int)i));
    }
    return g_resultSuccess;
}

igResult igIGBFile::writeMakeProxies() {
    for (int i = 0; i < _count; i++) {
        getNonShared(i)->_index = i;
        getNonShared(i)->writeMakeProxy(this);
    }
    return g_resultSuccess;
}

/* The memory pool names, in pool order: the buffer's size and the name count, then the names. */
igResult igIGBFile::writeCreateMemoryPoolReferences() {
    _memoryPoolNameBufferSize = sizeof(NameHeader);
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        _memoryPoolNameBufferSize += strlen(igGetMemoryPoolName(i)) + 1;
    }
    _memoryPoolNameBuffer = (char *)_temporaryMemoryPool->malloc(_memoryPoolNameBufferSize);
    char *cursor = _memoryPoolNameBuffer;
    ((NameHeader *)cursor)->size = _memoryPoolNameBufferSize;
    ((NameHeader *)cursor)->count = kIGMemoryPoolHandleMaxID;
    cursor += sizeof(NameHeader);
    for (int j = 0; j < kIGMemoryPoolHandleMaxID; j++) {
        const char *name = igGetMemoryPoolName(j);
        int length = strlen(name) + 1;
        memcpy(cursor, name, length);
        cursor += length;
    }
    if (_endianSwap) imf->endianSwapMemory(_memoryPoolNameBuffer, WORDS_OF(NameHeader));
    return g_resultSuccess;
}

igResult igIGBFile::writeComputeBufferSizes() {
    _objectCount = 0;
    _memoryRefCount = 0;
    _objectBufferSize = 0;
    _memoryRefBufferSize = 0;
    for (int i = 0; i < _count; i++) {
        getNonShared(i)->writeComputeBufferSize(this);
    }
    return g_resultSuccess;
}

/* The classes of the file's objects: a MetaTableRecord for each, then for each its name, padded to an even length, and a
 * MetaTableField for every field that is written. The fields igObject itself has are in every class and are left out. */
igResult igIGBFile::writeCreateMetaObjectBuffer() {
    _metaObjectCount = _metaObjectListInFile->_count;
    _metaObjectBufferSize = _metaObjectCount * sizeof(MetaTableRecord);
    {
    igSmartPointer<igIntList> writtenFields = igIntList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    writtenFields->setCount(_metaObjectCount);
    writtenFields->setAll(0);
    {
    igSmartPointer<igIntList> storedFields = igIntList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    storedFields->setCount(_metaObjectCount);
    storedFields->setAll(0);
    int firstField = igObject::getClassMeta()->getMetaFieldCount();

    /* the size, and for each class how many fields an object has (storedFields) and how many are written */
    for (int i = 0; i < _metaObjectCount; i++) {
        int j;
        __internalObjectList *fields;
        igMetaObject *meta = _metaObjectListInFile->get(i);
        fields = meta->_metaFields;
        int fieldCount = fields->_count;
        for (j = firstField; j < fieldCount; j++) {
            igMetaField *field = (igMetaField *)fields->get(j);
            if (!field->_isRunTime) {
                if (field->_persistent) {
                    _metaObjectBufferSize += sizeof(MetaTableField);
                    writtenFields->get(i)++;
                }
                storedFields->get(i)++;
            }
        }
        _metaObjectBufferSize += strlen(meta->getName()) + 1;
        _metaObjectBufferSize = (_metaObjectBufferSize + 1) & ~1;
    }
    _metaObjectBuffer = (char *)_temporaryMemoryPool->mallocAligned(_metaObjectBufferSize, kBufferAlignment);
    {
        /* the records */
        int k;
        MetaTableRecord *record = (MetaTableRecord *)_metaObjectBuffer;
        for (k = 0; k < _metaObjectCount; k++) {
            igMetaObject *meta = _metaObjectListInFile->get(k);
            int nameSize = strlen(meta->getName()) + 1;
            record->nameSize = (nameSize + 1) & ~1;
            record->majorVersion = meta->_majorVersion;
            record->minorVersion = meta->_minorVersion;
            record->writtenFieldCount = writtenFields->get(k);
            record->parentIndex = _metaObjectListInFile->find(meta->_parent, 0);
            record->slotCount = firstField + storedFields->get(k);
            record++;
        }
    }
    {
        /* the names and the fields */
        char *cursor = (char *)((MetaTableRecord *)_metaObjectBuffer + _metaObjectCount);
        igShortMetaField *shortField;
        MetaTableField *fieldRecord;
        igMetaField *field;
        int k;
        shortField = igShortMetaField::getMetaField();
        for (k = 0; k < _metaObjectCount; k++) {
            igMetaObject *meta = _metaObjectListInFile->get(k);
            strcpy(cursor, meta->getName());
            __internalObjectList *fields = meta->_metaFields;
            int j = firstField;
            int fieldCount = fields->_count;
            cursor += ((MetaTableRecord *)_metaObjectBuffer)[k].nameSize;
            fieldRecord = (MetaTableField *)cursor;
            for (; j < fieldCount; j++) {
                field = (igMetaField *)fields->get(j);
                if (field->_persistent && !field->_isRunTime) {
                    fieldRecord->typeIndex = field->getTypeIndex();
                    fieldRecord->slot = field->_internalIndex;
                    fieldRecord->size = field->_size;
                    fieldRecord++;
                }
            }
            if (_endianSwap) {
                shortField->endianSwapMemory(cursor, writtenFields->get(k) * SHORTS_OF(MetaTableField));
            }
            cursor = (char *)fieldRecord;
        }
    }
    if (_endianSwap) { imf->endianSwapMemory(_metaObjectBuffer, _metaObjectCount * WORDS_OF(MetaTableRecord)); }
    return g_resultSuccess;
    }
    }
}

/* The registered metafield types: a record per type (its name's length and version), then the names. */
igResult igIGBFile::writeCreateMetaFieldBuffer() {
    int i;
    int j;
    _metaFieldCount = igMetaField::getMetaFieldTypes()->_count;
    _metaFieldBufferSize = _metaFieldCount * sizeof(MetaFieldTypeRecord);
    for (i = 0; i < _metaFieldCount; i++) {
        _metaFieldBufferSize += strlen(igMetaField::getMetaFieldTypes()->get(i)->getMeta()->getName()) + 1;
    }
    _mfBuf = (char *)_temporaryMemoryPool->mallocAligned(_metaFieldBufferSize, kBufferAlignment);
    int k = 0;
    int *words = (int *)_mfBuf; /* the records, word by word */
    for (i = 0; i < _metaFieldCount; i++) {
        igObject *type = igMetaField::getMetaFieldTypes()->get(i);
        words[k++] = strlen(type->getMeta()->getName()) + 1;
        words[k++] = type->getMeta()->_majorVersion;
        words[k++] = type->getMeta()->_minorVersion;
    }
    char *name = _mfBuf + _metaFieldCount * sizeof(MetaFieldTypeRecord);
    for (j = 0; j < _metaFieldCount; j++) {
        strcpy(name, igMetaField::getMetaFieldTypes()->get(j)->getMeta()->getName());
        name += ((MetaFieldTypeRecord *)_mfBuf)[j].nameSize;
    }
    if (_endianSwap) imf->endianSwapMemory(_mfBuf, _metaFieldCount * WORDS_OF(MetaFieldTypeRecord));
    return g_resultSuccess;
}

/* The alignment names the global resource knows: the buffer's size, a version word and the count, each name's
 * length, then the names. */
igResult igIGBFile::writeCreateMemoryAlignmentBuffer() {
    igSmartPointer<igStringObjList> names(igIGBResource->_alignmentStrings);
    int *lengths;
    _alignmentCount = names.p != 0 ? names->_count : 0;
    int i = 0;
    _alignmentBufferSize = _alignmentCount * sizeof(int) + sizeof(IgbSectionHeader);
    for (; i < _alignmentCount; i++) {
        _alignmentBufferSize += strlen(names->get(i)->getBuffer()) + 1;
    }
    _alignmentBuffer = (char *)_temporaryMemoryPool->mallocAligned(_alignmentBufferSize, kBufferAlignment);
    {
        IgbSectionHeader *header = (IgbSectionHeader *)_alignmentBuffer;
        lengths = (int *)&header[1];
        header->size = _alignmentBufferSize;
        header->version = 1;
        header->count = _alignmentCount;
    }
    for (i = 0; i < _alignmentCount; i++) {
        lengths[i] = strlen(names->get(i)->getBuffer()) + 1;
    }
    char *out = (char *)(lengths + _alignmentCount);
    for (i = 0; i < _alignmentCount; i++) {
        strcpy(out, names->get(i)->getBuffer());
        out += lengths[i];
    }
    if (_endianSwap) { imf->endianSwapMemory(_alignmentBuffer, _alignmentCount + WORDS_OF(IgbSectionHeader)); }
    return g_resultSuccess;
}

/* The external directories' names, laid out as the alignment names are.
 * A bug of the original: for the other byte order the last length is left out of the swap (count + 2 words, not
 * count + 3). */
igResult igIGBFile::writeCreateExternalDirectoryBuffer() {
    igDirectoryList *list = _externalDirectoryList;
    int count, i, k;
    if (list != 0 && (count = list->_count) > 0) {
        int *lengths;
        _hasExternal = 1;
        int headerSize = (count + WORDS_OF(IgbSectionHeader)) * sizeof(int);
        _externalDirectoryBufferSize = headerSize;
        for (i = 0; i < count; i++) {
            _externalDirectoryBufferSize += strlen(_externalDirectoryList->get(i)->_name.p) + 1;
        }
        _externalDirectoryBuffer = (char *)_temporaryMemoryPool->mallocAligned(_externalDirectoryBufferSize, kBufferAlignment);
        ((IgbSectionHeader *)_externalDirectoryBuffer)->size = _externalDirectoryBufferSize;
        ((IgbSectionHeader *)_externalDirectoryBuffer)->version = 1;
        ((IgbSectionHeader *)_externalDirectoryBuffer)->count = count;
        lengths = (int *)((IgbSectionHeader *)_externalDirectoryBuffer + 1);
        for (i = 0; i < count; i++) {
            lengths[i] = strlen(_externalDirectoryList->get(i)->_name.p) + 1;
        }
        char *name = _externalDirectoryBuffer + headerSize;
        for (k = 0; k < count; k++) {
            strcpy(name, _externalDirectoryList->get(k)->_name.p);
            name += strlen(name) + 1;
        }
        if (_endianSwap) {
            imf->endianSwapMemory(_externalDirectoryBuffer, count + 2);
        }
    } else {
        _hasExternal = 0;
    }
    return g_resultSuccess;
}

/* Lays the unique entries out in one buffer: sizes them, allocates, then writes each. */
igResult igIGBFile::writeCreateAndFillSharedEntryBuffer() {
    _entryBufferSize = 0;
    _entryCount = _uniqueEntryList->_count;
    for (int i = 0; i < _entryCount; i++) {
        _entryBufferSize += _uniqueEntryList->getShared(i)->getIoSize();
    }
    _dirBuf = (char *)_temporaryMemoryPool->mallocAligned(_entryBufferSize, kBufferAlignment);
    char *cursor = _dirBuf;
    for (int i = 0; i < _entryCount; i++) {
        cursor += _uniqueEntryList->getShared(i)->writeToMemory(cursor, 0, _metaObjectListInFile, _endianSwap);
    }
    return g_resultSuccess;
}

/* Builds the entry index table that readReadSharedIndexes reads: a NameHeader with the table's bytes and the number of
 * entries, then for each entry, in two bytes, the index of its shared entry among the unique ones. */
igResult igIGBFile::writeCreateAndFillEntryIndexBuffer() {
    int count = _count;
    _indexBufferSize = count * (int)sizeof(short) + (int)sizeof(NameHeader);
    _indexBuffer = (char *)_temporaryMemoryPool->mallocAligned(_indexBufferSize, kBufferAlignment);
    ((NameHeader *)_indexBuffer)->size = _indexBufferSize;
    ((NameHeader *)_indexBuffer)->count = count;
    for (int i = 0; i < count; i++) {
        ((short *)(_indexBuffer + sizeof(NameHeader)))[i] = _uniqueEntryList->sortedFind(getNonShared(i));
    }
    if (_endianSwap) {
        imf->endianSwapMemory(_indexBuffer, sizeof(NameHeader) / sizeof(int));
        smf->endianSwapMemory(_indexBuffer + sizeof(NameHeader), count);
    }
    return g_resultSuccess;
}

/* Makes equal entries one, so that the file holds each only once. share() finds the first entry with the same description
 * (type, pool and an object's name or a block's size), whatever it refers to; an entry that finds itself is the first of
 * its kind and goes into _uniqueEntryList. What each entry refers to moves to _refList under the entry's place, which then
 * holds the shared entry. */
igResult igIGBFile::writeShareEntries() {
    if (_sharedEntries) { return g_resultSuccess; }
    _refList = igPointerList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    _refList->setCount(_count);
    _entryPool = igObjectList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    _uniqueEntryList = igDirectory::_instantiateRefFromPool(_temporaryMemoryPool.p);
    int count = _count;
    for (int i = 0; i < count; i++) {
        igDirEntry *entry = getNonShared(i);
        if (entry == entry->share(this)) {
            _uniqueEntryList->sortedAdd(entry);
        }
        /* the reference stays counted: setRef(0) gives up the entry's own count, userDeallocateFields the one taken here */
        _refList->set(i, entry->getRef());
        entry->refEntry(entry->getRef());
        entry->setRef(0);
        entry->_index = i;
        set(i, entry->share(this));
    }
    _sharedEntries = 1;
    return g_resultSuccess;
}

/* Lays the file's own entries, which are not shared, out in one buffer: adds up their sizes, then writes each. */
igResult igIGBFile::writeCreateAndFillEntryBuffer() {
    _entryBufferSize = 0;
    _entryCount = _count;
    for (int i = 0; i < _entryCount; i++) {
        _entryBufferSize += getNonShared(i)->getIoSize();
    }
    _dirBuf = (char *)_temporaryMemoryPool->mallocAligned(_entryBufferSize, kBufferAlignment);
    char *cursor = _dirBuf;
    for (int i = 0; i < _entryCount; i++) {
        cursor += getNonShared(i)->writeToMemory(cursor, 0, _metaObjectListInFile, _endianSwap);
    }
    return g_resultSuccess;
}

/* Puts the object section together: every entry writes what it has for it, each behind the last (_objectBufferPlace). */
igResult igIGBFile::writeCreateAndFillObjectBuffer() {
    int i;
    _objBuf = (char *)_temporaryMemoryPool->mallocAligned(_objectBufferSize, kBufferAlignment);
    _objectBufferPlace = _objBuf;
    int count = _count;
    for (i = 0; i < count; i++) {
        get(i)->writeWrite(this);
    }
    return g_resultSuccess;
}

/* The 48-byte header: the table sizes and counts, then the magic cookie and the version word with the
 * file's flags in its top bits. */
igResult igIGBFile::writeCreateAndWriteHeader() {
    IgbFileHeader *header = (IgbFileHeader *)_temporaryMemoryPool->mallocAligned(sizeof(IgbFileHeader), kBufferAlignment);
    memset(header, 0, sizeof(IgbFileHeader));
    header->entryBufferSize = _entryBufferSize; header->entryCount = _entryCount;
    header->metaObjectBufferSize = _metaObjectBufferSize; header->metaObjectCount = _metaObjectCount;
    header->objectBufferSize = _objectBufferSize; header->objectCount = _objectCount;
    header->memoryRefBufferSize = _memoryRefBufferSize; header->memoryRefCount = _memoryRefCount;
    header->metaFieldBufferSize = _metaFieldBufferSize; header->metaFieldCount = _metaFieldCount;
    header->magicCookie = _magicCookie;
    int version = _magicVersion;
    if (_hasInfo) version |= IGB_HAS_INFO;
    if (_hasExternal) version |= kIgbHasExternal;
    if (_sharingState) version |= kIgbSharedEntries;
    if (_useMemoryPoolAssignmentsState) version |= kIgbHasMemoryPoolNames;
    header->magicVersion = version;
    if (_endianSwap) imf->endianSwapMemory(header, sizeof(IgbFileHeader) / sizeof(int));
    _file->fwrite(header, sizeof(int), sizeof(IgbFileHeader) / sizeof(int));
    _temporaryMemoryPool->free(header);
    return g_resultSuccess;
}

/* Writes the tables in file order, then the objects and the memory blocks; fails only when nothing was written. */
igResult igIGBFile::writeWriteAllBuffers() {
    int metaFields = _file->fwrite(_mfBuf, _metaFieldBufferSize, 1);
    int alignments = _file->fwrite(_alignmentBuffer, _alignmentBufferSize, 1);
    int metaObjects = _file->fwrite(_metaObjectBuffer, _metaObjectBufferSize, 1);
    if (_externalDirectoryBuffer != 0) {
        _file->fwrite(_externalDirectoryBuffer, _externalDirectoryBufferSize, 1);
        _temporaryMemoryPool->free(_externalDirectoryBuffer);
        _externalDirectoryBuffer = 0;
    }
    int poolNames = 1;
    if (_useMemoryPoolAssignmentsState) {
        poolNames = _file->fwrite(_memoryPoolNameBuffer, _memoryPoolNameBufferSize, 1);
    }
    int entries = _file->fwrite(_dirBuf, _entryBufferSize, 1);
    if (_endianSwap) {
        imf->endianSwapMemory(_indexBuffer, 2);
    }
    int indices = _file->fwrite(_indexBuffer, _indexBufferSize, 1);
    if (_infoListPlace > -1) {
        if (_endianSwap) {
            imf->endianSwapMemory((char *)this + k_infoListPlace->_offset, 1);
        }
        _file->fwrite((char *)this + k_infoListPlace->_offset, 4, 1);
    }
    int objects = _file->fwrite(_objBuf, _objectBufferSize, 1);
    int memory = writeMemoryRefBuffer();
    if (indices + (alignments + (metaFields + (memory + (objects + (entries + (metaObjects + poolNames)))))) == 0) {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igIGBFile::writeClose() {
    if (_autoOpened != 0) {
        close();
    }
    return g_resultSuccess;
}

igResult igIGBFile::writeReleaseAllBuffers() {
    _temporaryMemoryPool->free(_metaObjectBuffer); _metaObjectBuffer = 0;
    _temporaryMemoryPool->free(_dirBuf); _dirBuf = 0;
    _temporaryMemoryPool->free(_objBuf); _objBuf = 0;
    _temporaryMemoryPool->free(_mfBuf); _mfBuf = 0;
    _temporaryMemoryPool->free(_alignmentBuffer); _alignmentBuffer = 0;
    if (_indexBuffer) _temporaryMemoryPool->free(_indexBuffer);
    _memoryPoolNameBufferSize = 0;
    if (_memoryPoolNameBuffer) { _temporaryMemoryPool->free(_memoryPoolNameBuffer); _memoryPoolNameBuffer = 0; }
    _memoryPoolHandles = 0;
    return g_resultSuccess;
}

/* Adds the info list as an object entry, when the file has infos. */
igResult igIGBFile::writeProcessInfoList() {
    igInfoList *infoList = _infoList;
    if (infoList->_count > 0) {
        _infoListPlace = addObject(infoList, 0, igDirEntry::kLocal);
        _hasInfo = 1;
    }
    return g_resultSuccess;
}

/* Writes the directory to a file and returns the number of its entries, 0 when a step fails. The parts are put together in
 * buffers, in the order in which one needs the other's counts and sizes, and written in the file's order at the end. `imf`
 * and `smf` are the fields for whole and short numbers, which swap the bytes for the other byte order. */
int igIGBFile::writeFile(const char *fileName)
{
    ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, "forceWriteMemoryPoolInfoFromMetaState", _forceWriteMemoryPoolInfoFromMetaState, 0, 0);
    if (writeOpen(fileName).failed()) return 0;
    if (writeProcessInfoList().failed()) return 0;
    bubbleSort((igRefMetaField *)igDirEntry::k_ref);
    imf = igIntMetaField::getMetaField();
    smf = igShortMetaField::getMetaField();
    if (writeCreateMetaObjectList().failed()) return 0;
    if (writeMakeProxies().failed()) return 0;
    if (writeCreateMemoryPoolReferences().failed()) return 0;
    if (writeComputeBufferSizes().failed()) return 0;
    if (writeCreateMetaObjectBuffer().failed()) return 0;
    if (writeCreateMetaFieldBuffer().failed()) return 0;
    if (writeCreateMemoryAlignmentBuffer().failed()) return 0;
    if (writeCreateExternalDirectoryBuffer().failed()) return 0;
    if (!_sharingState) {
        if (writeCreateAndFillEntryBuffer().failed()) return 0;
    } else {
        if (writeShareEntries().failed()) return 0;
        if (writeCreateAndFillSharedEntryBuffer().failed()) return 0;
        if (writeCreateAndFillEntryIndexBuffer().failed()) return 0;
    }
    if (writeCreateAndFillObjectBuffer().failed()) return 0;
    if (writeCreateAndWriteHeader().failed()) return 0;
    if (writeWriteAllBuffers().failed()) return 0;
    if (writeClose().failed()) return 0;
    if (writeReleaseAllBuffers().failed()) return 0;
    if (_autoWriteFilePostProcessState == 1) {
        writeFilePostProcess();
    }
    return _count;
}

igResult igIGBFile::readOpen(const char *fileName) {
    if (_file == 0 && fileName == 0) {
        return g_resultFailure;
    }
    if (_file == 0) {
        if (open(fileName, igFile::kReadBinary).failed()) {
            if (fileName != 0) {
                _file = 0;
            }
            return g_resultFailure;
        }
        _autoOpened = 1;
    }
    if (_file == 0) {
        return g_resultFailure;
    }
    setDirectoryNameBasedOnFileName();
    _file->setOpenMode(igFile::kReadBinary);
    return g_resultSuccess;
}

/* Reads the header and takes over its sizes, counts and flags. A file written with the other byte order is known by its
 * magic cookie, which is right once the bytes are swapped. Fails for another kind of file and for a newer version. */
igResult igIGBFile::readHeader() {
    if (allocateReadChunkBuffer(4 * sizeof(IgbFileHeader)) == g_resultFailure) {
        return g_resultFailure;
    }
    IgbFileHeader *header = (IgbFileHeader *)_chunk;
    _file->fread(header, sizeof(int), WORDS_OF(IgbFileHeader));
    imf = igIntMetaField::getMetaField();
    smf = igShortMetaField::getMetaField();
    if (header->magicCookie != _magicCookie) {
        imf->endianSwapMemory(header, WORDS_OF(IgbFileHeader));
        if (header->magicCookie == _magicCookie) {
            _endianSwap = 1;
        }
    } else {
        _endianSwap = 0;
    }
    if (header->magicCookie != _magicCookie) {
        return g_resultFailure;
    }
    /* the version number is the version word's low half; its top bits are the file's flags */
    _magicVersion = *(unsigned short *)&header->magicVersion;
    if (_magicVersion > kNewestVersion) {
        return g_resultFailure;
    }
    _hasInfo = (header->magicVersion & IGB_HAS_INFO) != 0;
    _hasExternal = (header->magicVersion & kIgbHasExternal) > 0;
    _sharedEntries = (header->magicVersion & kIgbSharedEntries) > 0;
    _hasVersion1Cruft = header->magicVersion == 1;
    _hasMemoryPoolNames = (header->magicVersion & kIgbHasMemoryPoolNames) > 0;
    if (_hasVersion1Cruft) {
        _version1CruftMultiply = 1;
    } else {
        _version1CruftMultiply = 0;
    }
    _entryBufferSize = header->entryBufferSize;
    _entryCount = header->entryCount;
    _metaObjectBufferSize = header->metaObjectBufferSize;
    _metaObjectCount = header->metaObjectCount;
    _objectBufferSize = header->objectBufferSize;
    _objectCount = header->objectCount;
    _memoryRefBufferSize = header->memoryRefBufferSize;
    _memoryRefCount = header->memoryRefCount;
    _metaFieldBufferSize = header->metaFieldBufferSize;
    _metaFieldCount = header->metaFieldCount;
    return g_resultSuccess;
}

igResult igIGBFile::readMetaObjectBuffer() {
    if (allocateReadChunkBuffer(_metaObjectBufferSize) == g_resultFailure) {
        return g_resultFailure;
    }
    _metaObjectBuffer = _chunk;
    bool readOk = true;
    if (_metaObjectBufferSize != 0) {
        readOk = _file->fread(_metaObjectBuffer, _metaObjectBufferSize, 1) == 1;
    }
    int status = g_resultSuccess.v;
    if (!readOk) {
        status = g_resultFailure.v;
    }
    return igResult(status);
}
}
}

/* The slot a listed field of the class `record`, number `index` in the file, has in this program. A class's fields follow
 * those of its parent, so the field moved by as many slots as the parent of the class that declares it gained since: by
 * the shift of the nearest ancestor whose slots all come before the field's. `stride` is a record's length in words. */
static inline short slotInProgram(const MetaTableField *field, MetaTableRecord *records, int stride,
                                  MetaTableRecord *record, int index, const igSmartPointer<igShortList> &slotShifts) {
    int slotCount = record->slotCount;
    int before = index; /* the class whose slots come before the field's */
    short slot = field->slot;
    MetaTableRecord *ancestor = record;
    while (slot < slotCount) {
        before = ancestor->parentIndex;
        ancestor = (MetaTableRecord *)((int *)records + before * stride);
        slotCount = ancestor->slotCount;
    }
    slot += slotShifts->get(before);
    return slot;
}

static inline int fieldOffset(const igMetaField *field) { return field->_offset; }
static inline unsigned short fieldSize(const igMetaField *field) { return field->_size; }

/* Appends `field` to `meta` at the next offset that suits the field's own alignment. */
static inline void appendAlignedField(igMetaObject *meta, igMetaField *field) {
    int mask = field->computeRequiredAlignment() - 1;
    meta->_requiredAlignment = meta->_requiredAlignment < mask + 1 ? mask + 1 : meta->_requiredAlignment;
    field->_offset = ~mask & (mask + meta->_sizeofSize);
    meta->validateAndAppendMetaField(field);
}

namespace Gap {
namespace Core {
bool igIGBFile::gBlindObjectEnabled;

/* Reads the file's metaobject table into _metaObjectListInFile. From version 4 each record also
 * lists the persistent fields its class had when the file was written, and the file's slot numbers
 * are mapped to this program's: _metaFieldPerObjectIndices gets one list of slots per metaobject,
 * each slot moved by the number of fields the parent of the class that declares it gained or lost since. A class
 * this program does not have fails the read, unless blind objects are on: then a stand-in class is
 * built from its parent and the listed fields, with one-byte fields filling the unlisted slots.
 * A record is `stride` words long and a listed field `fieldWords` shorts; before version 4 there are
 * none, and a record has only its first three words. */
igResult igIGBFile::processMetaObjectList() {
    int i;
    int fieldWords;
    bool hasFields;
    int stride;
    _metaObjectListInFile = igSmartPointer<igMetaObjectList>(igMetaObjectList::_instantiateRefFromPool(_temporaryMemoryPool.p));
    _metaObjectListInFile->setCapacity(_metaObjectCount);
    igSmartPointer<igShortList> slotShifts; /* for each class, how many fields it has more than in the file */
    if (_magicVersion < kVersionFieldLists) {
        stride = 3;
        fieldWords = 0;
        hasFields = false;
    } else {
        fieldWords = SHORTS_OF(MetaTableField);
        hasFields = true;
        stride = WORDS_OF(MetaTableRecord);
        _metaFieldPerObjectIndices = igSmartPointer<igShortListList>(igShortListList::_instantiateRefFromPool(_temporaryMemoryPool.p));
        _metaFieldPerObjectIndices->setCapacity(_metaObjectCount);
        slotShifts = igShortList::_instantiateRefFromPool(_temporaryMemoryPool.p);
        slotShifts->setCapacity(_metaObjectCount);
    }
    if (_endianSwap) {
        imf->endianSwapMemory(_metaObjectBuffer, stride * _metaObjectCount);
    }
    MetaTableRecord *records = (MetaTableRecord *)_metaObjectBuffer;
    MetaTableRecord *record = records;
    char *name = (char *)((int *)record + stride * _metaObjectCount);
    for (i = 0; i < _metaObjectCount; i++) {
        igMetaObject *meta = igMetaObject::findType(name);
        if (meta != 0) {
            /* a class of this program: its version has to be the file's, 0 standing for 1 */
            int majorVersion = record->majorVersion;
            if (majorVersion == 0) {
                majorVersion = 1;
            }
            if (majorVersion == meta->_majorVersion && record->minorVersion == meta->_minorVersion) {
                _metaObjectListInFile->append(meta);
                if (hasFields) {
                    igSmartPointer<igShortList> slots = igShortList::_instantiateRefFromPool(_temporaryMemoryPool.p);
                    slots->setCapacity(record->writtenFieldCount);
                    _metaFieldPerObjectIndices->append(slots);
                    MetaTableField *field = (MetaTableField *)(name + record->nameSize);
                    int j = 0;
                    if (_endianSwap) {
                        igShortMetaField::getMetaField()->endianSwapMemory(field, fieldWords * record->writtenFieldCount);
                    }
                    for (; j < record->writtenFieldCount; j++) {
                        slots->append(slotInProgram(field, records, stride, record, i, slotShifts));
                        field = (MetaTableField *)((short *)field + fieldWords);
                    }
                    short shift = meta->getMetaFieldCount() - record->slotCount;
                    slotShifts->append(shift);
                }
            } else {
                return g_resultFailure;
            }
        } else if (hasFields && gBlindObjectEnabled) {
            /* a class only the file knows: its stand-in */
            int parentIndex = record->parentIndex;
            MetaTableRecord *parentRecord = (MetaTableRecord *)((int *)records + parentIndex * stride);
            igMetaObject *parent = _metaObjectListInFile->get(parentIndex);
            int runTimeFields; /* of the parent: they have no slot in the file */
            int j;
            if (parent->_abstractState) {
                return g_resultFailure;
            }
            int slot = parent->getRegularFieldCount();
            runTimeFields = parent->getMetaFieldCount() - slot;
            igMetaObject *blind = igMetaObject::_instantiateFromPool(igMemoryPool::getCurrentMemoryPool());
            blind->setName(name);
            blind->initParentInfo(parent);
            _metaObjectListInFile->append(blind);
            MetaTableField *field = (MetaTableField *)(name + record->nameSize);
            if (_endianSwap) {
                igShortMetaField::getMetaField()->endianSwapMemory(field, fieldWords * record->writtenFieldCount);
            }
            for (j = 0; j < record->writtenFieldCount; j++) {
                igMetaField *created;
                if (field->slot < parentRecord->slotCount) {
                    field = (MetaTableField *)((short *)field + fieldWords);
                    continue;
                }
                /* the field's slot in the stand-in, and before it a byte for every slot the file does not list */
                int target = field->slot + slotShifts->get(parentIndex) - runTimeFields;
                while (slot < target) {
                    created = igCharMetaField::_instantiateFromPool(_temporaryMemoryPool.p);
                    created->_persistent = 0;
                    created->setBasicProperties("fakeField", 0, -1, blind);
                    created->_internalIndex = slot;
                    created->_size = 1;
                    appendAlignedField(blind, created);
                    slot++;
                    blind->_sizeofSize = fieldOffset(created) + fieldSize(created);
                }
                created = (igMetaField *)_metaFieldListInFile->get(field->typeIndex)->getMeta()->createInstance(igMemoryPool::getCurrentMemoryPool());
                created->setBasicProperties("Generated", 0, -1, blind);
                created->_internalIndex = target;
                created->_size = field->size;
                appendAlignedField(blind, created);
                slot++;
                field = (MetaTableField *)((short *)field + fieldWords);
                blind->_sizeofSize = fieldOffset(created) + fieldSize(created);
            }
            blind->_sizeofSize = (blind->_sizeofSize + blind->_requiredAlignment - 1) & ~(blind->_requiredAlignment - 1);
            blind->setValid();
            ArkCore->addObjectMeta(blind);
            ArkCore->callClassRegistrationFunctions(blind);
            /* the slots again, as for a known class */
            field = (MetaTableField *)(name + record->nameSize);
            {
                igSmartPointer<igShortList> slots = igShortList::_instantiateRefFromPool(_temporaryMemoryPool.p);
                _metaFieldPerObjectIndices->append(slots);
                for (j = 0; j < record->writtenFieldCount; j++) {
                    slots->append(slotInProgram(field, records, stride, record, i, slotShifts));
                    field = (MetaTableField *)((short *)field + fieldWords);
                }
                short shift = blind->getMetaFieldCount() - record->slotCount;
                slotShifts->append(shift);
            }
        } else if (hasFields) { /* both fail: a class this program does not have */
            return g_resultFailure;
        } else {
            return g_resultFailure;
        }
        name += record->nameSize;
        if (hasFields) {
            name += fieldWords * (record->writtenFieldCount * 2);
        }
        record = (MetaTableRecord *)((int *)record + stride);
    }
    _metaObjectBuffer = 0;
    return g_resultSuccess;
}

/* The directory the file is in: its name up to the last path separator, or empty. */
igResult igIGBFile::setupFilePaths() {
    _basePath = _temporaryMemoryPool->strdup(_file->_fileName.p);
    int position = strlen(_basePath);
    while (--position >= 0) {
        char *character = _basePath + position;
        if (*character == '/' || *character == '\\') {
            *character = 0;
            break;
        }
    }
    if (position < 0) {
        *_basePath = 0;
    }
    return g_resultSuccess;
}

void igIGBFile::userRegister() {
    ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, "blindObjects", gBlindObjectEnabled, 0, 0);
}

/* Moves the chunk's unread bytes to its start and fills the rest from the file, as far as the section goes. */
igResult igIGBFile::readNextObjectChunk() {
    int remaining = (_chunkSize - _chunkPlace) % _chunkSize;
    if (remaining > 0) {
        memcpy(_chunk, _chunk + _chunkPlace, remaining);
    }
    int size = _chunkSize - remaining;
    if (_bufferSize < remaining + (_bufferPlace + size)) {
        size = _bufferSize - _bufferPlace - remaining;
    }
    if (_file->fread(_chunk + remaining, size, 1) != 1) {
        return g_resultFailure;
    }
    _chunkPlace = 0;
    return g_resultSuccess;
}
}
}

static inline igDirEntry *castToKind(igObject *object) {
    if (object != 0 && object->isOfType(igDirEntry::getClassMeta()) != 0) {
        return (igDirEntry *)object;
    }
    return 0;
}

namespace Gap {
namespace Core {
/* A record of the object section starts with its class's index and its size in bytes, four bytes each. */
enum { kRecordHeadSize = 8 };

/* Creates the next entry of the object section and reads its fields. The section is read in chunks: when the rest of
 * the chunk in memory does not hold the whole record, the next chunk is read first, which keeps that rest. In files of
 * version 1 four more bytes follow each record (_version1CruftMultiply is 1 for them, else 0). */
igSmartPointer<igDirEntry> igIGBFile::readNextDirEntry() {
    char *end = _chunk + _chunkPlace;
    int position = _chunkPlace;
    int recordEnd;
    if (position > _chunkSize - (kRecordHeadSize + 1) ||
        (recordEnd = _version1CruftMultiply * 4 + (_chunkPlace + getReadSizeFromMemory(end)), _chunkSize < recordEnd)) {
        if (readNextObjectChunk() == g_resultFailure) {
            return 0;
        }
    }
    int *record = (int *)(_chunk + _chunkPlace);
    int metaIndex = *record;
    if (_endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(&metaIndex, 1);
    }
    igSmartPointer<igDirEntry> object(castToKind(_metaObjectListInFile->get(metaIndex)->createPersistentInstance(_temporaryMemoryPool)));
    object->release(); /* the new entry's first count: `object` holds its own */
    finishConstructDerivedFromFile(object, 0);
    int read;
    if (_magicVersion < kVersionFieldLists) {
        read = object->readFromMemoryVersion3(record, this, _metaObjectListInFile, _endianSwap);
    } else {
        read = object->readFromMemory(record, this, _metaObjectListInFile, _endianSwap);
    }
    _chunkPlace += read;
    _bufferPlace += read;
    _chunkPlace += _version1CruftMultiply * 4;
    _bufferPlace += _version1CruftMultiply * 4;
    return object;
}

/* Reads the shared entries into a new _uniqueEntryList. */
igResult igIGBFile::readReadSharedEntries() {
    _chunkPlace = _chunkSize;
    _bufferPlace = 0;
    _bufferSize = _entryBufferSize;
    _uniqueEntryList = igDirectory::_instantiateRefFromPool(_temporaryMemoryPool.p);
    _uniqueEntryList->setCount(_entryCount);
    if (readNextObjectChunk() == g_resultFailure) {
        return g_resultFailure;
    }
    for (int i = 0; i < _entryCount; i++) {
        igSmartPointer<igDirEntry> entry = readNextDirEntry();
        if (entry == 0) {
            return g_resultFailure;
        }
        if (_useMemoryPoolAssignmentsState && _memoryPoolHandles != 0 && !g_useOwnerAllocator) {
            int handle = entry->getMemoryPoolHandle();
            if (handle > 0) {
                entry->setMemoryPoolHandle(_memoryPoolHandles->get(handle));
            }
        } else {
            entry->setMemoryPoolHandle(-1);
        }
        _uniqueEntryList->set(i, entry);
    }
    if (_hasCriticalFailure) {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

/* The least that is read of the index table at a time. */
enum { kIndexChunkSize = 4096 };

/* Reads the entry index table: each entry is the shared entry its index names. The table is a NameHeader, whose size counts
 * the header too, and the indices, two bytes each; `pos` is the place in it. */
igResult igIGBFile::readReadSharedIndexes() {
    int count = 0;
    int pos;
    int chunk;
    _file->fread(&_indexBufferSize, sizeof(int), 1);
    _file->fread(&count, sizeof(int), 1);
    if (_endianSwap) {
        imf->endianSwapMemory(&_indexBufferSize, 1);
        imf->endianSwapMemory(&count, 1);
    }
    if (allocateReadChunkBuffer(kIndexChunkSize) == g_resultFailure) {
        return g_resultFailure;
    }
    pos = sizeof(NameHeader);
    setCount(count);
    for (; pos < _indexBufferSize; pos += chunk) {
        int rest = _indexBufferSize - pos;
        chunk = _chunkSize & ~1;
        if (chunk > rest) { chunk = rest; }
        int indices = chunk >> 1;
        _file->fread(_chunk, chunk, 1);
        if (_endianSwap) { smf->endianSwapMemory(_chunk, indices); }
        int base = (unsigned int)(pos - (int)sizeof(NameHeader)) >> 1;
        for (int i = 0; i < indices; i++) {
            set(i + base, _uniqueEntryList->getShared(((short *)_chunk)[i]));
        }
    }
    return g_resultSuccess;
}

igResult igIGBFile::readProcessSharedDirectory() {
    int count = _count;
    _refList = igPointerList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    _refList->setCount(count);
    for (int i = 0; i < count; i++) {
        get(i)->readSetup(this);
    }
    return g_resultSuccess;
}

/* Reads the entries in file order; a file with sharing on shares each with the ones before it as it goes. */
igResult igIGBFile::readProcessDirectory() {
    _chunkPlace = _chunkSize;
    _bufferPlace = 0;
    _bufferSize = _entryBufferSize;
    if (_sharingState) {
        _refList = igPointerList::_instantiateRefFromPool(_temporaryMemoryPool.p);
        _refList->setCount(_entryCount);
        _entryPool = igObjectList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    }
    if (readNextObjectChunk() == g_resultFailure) {
        return g_resultFailure;
    }
    setCount(_entryCount);
    for (int i = 0; i < _entryCount; i++) {
        igSmartPointer<igDirEntry> entry = readNextDirEntry();
        if (entry == 0) {
            return g_resultFailure;
        }
        entry->_index = i;
        set(i, entry);
        if (_useMemoryPoolAssignmentsState && _memoryPoolHandles != 0 && !g_useOwnerAllocator) {
            int handle = entry->getMemoryPoolHandle();
            if (handle > 0) {
                entry->setMemoryPoolHandle(_memoryPoolHandles->get(handle));
            }
        } else {
            entry->setMemoryPoolHandle(-1);
        }
        entry->readSetup(this);
        if (_sharingState) {
            _refList->set(i, entry->getRef());
            entry->refEntry(entry->getRef());
            entry->setRef(0);
            entry->_index = i;
            set(i, entry->share(this));
        }
    }
    if (_hasCriticalFailure) {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

const char *igIGBFile::getObjectBufferPlace() const
{
    if (_file->_openMode == igFile::kReadBinary) {
        return _chunk + _chunkPlace;
    }
    return _objectBufferPlace;
}

/* Moves the place in the object section, to behind the record just read or written. When reading, this also makes sure
 * that the next record is whole in memory, by reading the next chunk when its head or its end lies outside this one (see
 * readNextDirEntry). */
void igIGBFile::setObjectBufferPlace(char *objectBufferPlaceParam)
{
    if (_file->_openMode == igFile::kReadBinary) {
        char *previous = _chunk + _chunkPlace;
        _chunkPlace = objectBufferPlaceParam - _chunk;
        _bufferPlace += objectBufferPlaceParam - previous;
        if (_bufferPlace != _bufferSize) { /* there is a next record */
            if (_chunkPlace > _chunkSize - (kRecordHeadSize + 1)) {
                readNextObjectChunk();
                return;
            }
            if (_chunkPlace + (_version1CruftMultiply * 4 + getReadSizeFromMemory(objectBufferPlaceParam)) > _chunkSize) {
                readNextObjectChunk();
            }
        }
    } else {
        _objectBufferPlace = objectBufferPlaceParam;
    }
}

igResult igIGBFile::freeFilePaths() {
    _temporaryMemoryPool->free(_basePath);
    _basePath = 0;
    return g_resultSuccess;
}

/* Maps the file's metafield types, by name, to this program's registered ones (0 for a type it lacks). The buffer holds a
 * record for each type and then their names. */
igResult igIGBFile::readMetaFieldList() {
    if (allocateReadChunkBuffer(_metaFieldBufferSize) == g_resultFailure) {
        return g_resultFailure;
    }
    _mfBuf = _chunk;
    _file->fread(_mfBuf, _metaFieldBufferSize, 1);
    __internalObjectList *table = igMetaField::getMetaFieldTypes();
    int count = table->_count;
    MetaFieldTypeRecord *records = (MetaFieldTypeRecord *)_mfBuf;
    char *name = (char *)records + _metaFieldCount * sizeof(MetaFieldTypeRecord);
    if (_endianSwap) { imf->endianSwapMemory(records, _metaFieldCount * WORDS_OF(MetaFieldTypeRecord)); }
    _metaFieldListInFile = igMetaFieldList::_instantiateFromPool(_temporaryMemoryPool.p);
    _metaFieldListInFile->setCapacity(_metaFieldCount);
    for (int i = 0; i < _metaFieldCount; i++) {
        bool found = false;
        igObject *type = 0;
        for (int j = 0; j < count; j++) {
            type = table->get(j);
            if (strcmp(type->getMeta()->getName(), name) == 0) { found = true; break; }
        }
        if (!found) { type = 0; } else { type->getMeta(); }    /* the class is asked for and not used */
        _metaFieldListInFile->append((igMetaField *)type);
        name += records[i].nameSize;
    }
    _mfBuf = 0;
    return g_resultSuccess;
}

void igIGBFile::userResetFields(bool resetPersistent)
{
    setTemporaryMemoryPool(igMemoryPool::getCurrentMemoryPool());
    setDataMemoryPool(igMemoryPool::getCurrentMemoryPool());
    setObjectMemoryPool(igMemoryPool::getCurrentMemoryPool());
}
/* Maps the file's alignment names to the global resource's alignments (16 for a name it lacks). */
igResult igIGBFile::readAlignmentList() {
    IgbSectionHeader header;
    int *sizes;
    int value;
    if (_file->fread(&header, sizeof(header), 1) != 1) { return g_resultFailure; }
    if (_endianSwap) { imf->endianSwapMemory(&header, WORDS_OF(IgbSectionHeader)); }
    _alignmentBufferSize = header.size - sizeof(header);
    _alignmentCount = header.count;
    if (_alignmentCount <= 0) { return g_resultSuccess; }
    _alignmentBuffer = _chunk;
    if (_file->fread(_alignmentBuffer, _alignmentBufferSize, 1) != 1) { return g_resultFailure; }
    sizes = (int *)_alignmentBuffer;
    if (_endianSwap) { imf->endianSwapMemory(sizes, _alignmentCount); }
    char *name = (char *)sizes + _alignmentCount * 4;
    {
    igSmartPointer<igStringObjList> names(igIGBResource->_alignmentStrings);
    igSmartPointer<igIntList> values(igIGBResource->_alignmentValues);
    int nameCount = 0;
    if (names.p != 0) { nameCount = names->_count; }
    _alignmentListInFile = igSmartPointer<igIntList>(igIntList::_instantiateRefFromPool(_temporaryMemoryPool.p));
    _alignmentListInFile->setCapacity(_alignmentCount);
    for (int i = 0; i < _alignmentCount; i++) {
        bool found = false;
        value = 16;
        int j;
        for (j = 0; j < nameCount; j++) {
            const char *known = names->get(j)->getBuffer();
            if (strcmp(known, name) == 0) { found = true; break; }
        }
        if (found) { value = values->get(j); }
        _alignmentListInFile->append(value);
        name += sizes[i];
    }
    _alignmentBuffer = 0;
    return g_resultSuccess;
    }
}

/* Reads the object section: each object entry creates its object, then reads its fields. */
igResult igIGBFile::readProcessObjectEntries() {
    _objectBufferPlace = _objBuf;
    _chunkPlace = _chunkSize;
    _bufferPlace = 0;
    _bufferSize = _objectBufferSize;
    if (readNextObjectChunk() == g_resultFailure) {
        return g_resultFailure;
    }
    int count = _count;
    for (int i = 0; i < count; i++) {
        if (getNonShared(i)->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
            get(i)->readPreRead(this);
        }
    }
    if (_magicVersion < kVersionFieldLists) {
        for (int i = 0; i < count; i++) {
            if (getNonShared(i)->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
                get(i)->readReadVersion3(this);
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            if (getNonShared(i)->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
                igSmartPointer<igDirEntry> entry(get(i));
                entry->readRead(this);
            }
        }
    }
    return g_resultSuccess;
}

/* Whether an entry is for something else than an object: a block of memory or something in another file. */
static inline int isOtherEntry(igDirEntry *entry) {
    return (entry->isOfType(igObjectDirEntry::getClassMeta()) != 0) ^ 1;
}

/* The passes of readProcessObjectEntries over the entries that are not for objects; the memory blocks are read here. */
igResult igIGBFile::readProcessAllOtherEntries() {
    for (int i = 0; i < _count; i++) {
        if (isOtherEntry(getNonShared(i))) {
            get(i)->readPreRead(this);
        }
    }
    if (_magicVersion < kVersionFieldLists) {
        for (int i = 0; i < _count; i++) {
            if (isOtherEntry(getNonShared(i))) {
                get(i)->readReadVersion3(this);
            }
        }
    } else {
        for (int i = 0; i < _count; i++) {
            if (isOtherEntry(getNonShared(i))) {
                get(i)->readRead(this);
            }
        }
    }
    return g_resultSuccess;
}

void igIGBFile::readClose() {
    if (_autoOpened > 0) {
        close();
    }
}

void igIGBFile::releaseAllBuffers() {
    _metaFieldListInFile.release();
    _metaFieldListInFile = 0;
    _metaObjectListInFile = 0;
    _metaFieldPerObjectIndices = 0;
    _metaObjectBuffer = 0;
    _dirBuf = 0;
    _mfBuf = 0;
    _objBuf = 0;
    _entryPool = 0;
    _indexBuffer = 0;
    _uniqueEntryList = 0;
    _temporaryMemoryPool->free(_chunk);
    _chunk = 0;
    _memoryPoolNameBufferSize = 0;
    char *poolNames = _memoryPoolNameBuffer;
    if (poolNames != 0) {
        _temporaryMemoryPool->free(poolNames);
        _memoryPoolNameBuffer = 0;
    }
    _memoryPoolHandles = 0;
}

void igIGBFile::userDeallocateFields()
{
    if (_refList != 0) {
        for (int i = 0, count = _refList->getCount(); i < count; i++) {
            getNonShared(i)->releaseEntry(_refList->get(i));
        }
        _refList = 0;
    }
    _refList = 0;
    igObject::userDeallocateFields();
}

/* A file with infos holds the entry number of its info list here, as a word. Reads it into _infoListPlace, which is
 * reached through the field's own record, and takes the list from that entry. */
igResult igIGBFile::readInfoIndex() {
    if (_hasInfo) {
        if (_file->fread((char *)this + k_infoListPlace->_offset, 4, 1) != 1) {
            return g_resultFailure;
        }
        if (_endianSwap) {
            imf->endianSwapMemory((char *)this + k_infoListPlace->_offset, 1);
        }
        _infoList = (igInfoList *)get(_infoListPlace)->getRef();
    }
    return g_resultSuccess;
}

/* Loads each external directory through the managing resource, with the resource's relative path set to
 * this file's directory meanwhile. */
igResult igIGBFile::readAndResolveExternalDirectories() {
    if (_hasExternal) {
        IgbSectionHeader header;
        int count;
        int *sizes;
        if (_file->fread(&header, sizeof(header), 1) != 1) { return g_resultFailure; }
        if (_endianSwap) { imf->endianSwapMemory(&header, WORDS_OF(IgbSectionHeader)); }
        _externalDirectoryBufferSize = header.size - sizeof(header);
        count = header.count;
        _externalDirectoryBuffer = (char *)_temporaryMemoryPool->mallocAligned(_externalDirectoryBufferSize, kBufferAlignment);
        if (_file->fread(_externalDirectoryBuffer, _externalDirectoryBufferSize, 1) != 1) { return g_resultFailure; }
        sizes = (int *)_externalDirectoryBuffer;
        if (_endianSwap) { imf->endianSwapMemory(sizes, count); }
        char *name = (char *)sizes + count * 4;
        if (_managingResource == 0) { _managingResource = igResource::getGlobalResource(); }
        if (_managingResource != 0) {
            _previousResourceFilePath = _managingResource->_relativeFilePath.p;
            _managingResource->setRelativeFilePath(_basePath);
        }
        for (int i = 0; i < count; i++) {
            _externalDirectoryList->append(_managingResource->loadSynchronous(name));
            name += sizes[i];
        }
        _temporaryMemoryPool->free(_externalDirectoryBuffer);
        _externalDirectoryBuffer = 0;
        igResource *resource = _managingResource;
        if (resource != 0) {
            resource->setRelativeFilePath(_previousResourceFilePath.p);
            _previousResourceFilePath = (const char *)0;
        }
    }
    return g_resultSuccess;
}
/* Maps the file's memory pool names to this program's pools; the pools the file does not name keep the
 * default handle. */
igResult igIGBFile::readMemoryPoolNames() {
    NameHeader header;
    if (_file->fread(&header, 8, 1) != 1) { return g_resultFailure; }
    if (_endianSwap) { imf->endianSwapMemory(&header, 2); }
    char *buffer = (char *)_temporaryMemoryPool->malloc(header.size);
    if (buffer == 0) { return g_resultFailure; }
    if (_file->fread(buffer, header.size - 8, 1) != 1) { _temporaryMemoryPool->free(buffer); return g_resultFailure; }
    if (_memoryPoolHandles != 0) {
        _memoryPoolHandles->_count = 0;
    } else {
        _memoryPoolHandles = igIntList::_instantiateRefFromPool(_temporaryMemoryPool.p);
    }
    char *name = buffer;
    int i = 0;
    while (header.count-- > 0) {
        _memoryPoolHandles->append(igGetMemoryPoolHandle(name));
        { int length = strlen(name) + 1; i++; name += length; }
    }
    for (; i < kIGMemoryPoolHandleMaxID; i++) {
        _memoryPoolHandles->append(-1);
    }
    _temporaryMemoryPool->free(buffer);
    return g_resultSuccess;
}

int igIGBFile::readErrorCleanup() {
    releaseAllBuffers();
    _loadPendingState = 0;
    _validState = 0;
    readClose();
    return -1;
}

/* Registers the entries' objects, making them concrete the first time. */
igResult igIGBFile::readFinishConstruction() {
    int i = 0;
    int count = _count;
    bool makeConcrete = !_concreteState;
    while (i < count) {
        get(i)->readFinishConstruction(makeConcrete);
        i += 1;
    }
    if (makeConcrete) {
        _concreteState = 1;
    }
    return g_resultSuccess;
}

igResult igIGBFile::postReadEntryProcessing() {
    for (int i = 0; i < _count; i++) {
        get(i)->readPostRead(this);
    }
    return g_resultSuccess;
}
}
}

char g_igIGBFile_readFileLabel[256];

namespace Gap {
namespace Core {
/* Reads the file's sections in file order (the version decides which tables come first); a step that fails
 * ends the read through readErrorCleanup. */
int igIGBFile::readFile(const char *path) {
    sprintf(g_igIGBFile_readFileLabel, "readFile(%s)", path);
    double startTime = g_globalTimer->getTimeAsDouble();
    _validState = 0;
    _loadPendingState = 1;
    _concreteState = 0;
    if (readOpen(path).failed()) return readErrorCleanup();
    if (readHeader().failed()) return readErrorCleanup();
    if (_magicVersion < kVersionExternalsFirst && _hasExternal) {
        IG_REPORT_ALWAYS(ERROR, ("igIGBFile::readFile(%s) - unable to read this oldversion of igb file format with external references.Run igbUpdate %s on this file (or re-export) to fix.", _file->_fileName.p, _file->_fileName.p));
        return readErrorCleanup();
    }
    if (_magicVersion >= kVersionTypesFirst) {
        if (readMetaFieldList().failed()) return readErrorCleanup();
        if (readAlignmentList().failed()) return readErrorCleanup();
    }
    if (readMetaObjectBuffer().failed()) return readErrorCleanup();
    if (processMetaObjectList().failed()) return readErrorCleanup();
    if (setupFilePaths().failed()) return readErrorCleanup();
    if (_magicVersion >= kVersionExternalsFirst) {
        if (readAndResolveExternalDirectories().failed()) return readErrorCleanup();
    }
    if (_hasMemoryPoolNames) {
        if (readMemoryPoolNames().failed()) return readErrorCleanup();
    }
    if (_sharedEntries) {
        if (readReadSharedEntries().failed()) return readErrorCleanup();
        if (readReadSharedIndexes().failed()) return readErrorCleanup();
        if (readProcessSharedDirectory().failed()) return readErrorCleanup();
    } else {
        if (readProcessDirectory().failed()) return readErrorCleanup();
    }
    if (_magicVersion >= kVersionExternalsFirst) {
        if (readInfoIndex().failed()) return readErrorCleanup();
    }
    if (readProcessObjectEntries().failed()) return readErrorCleanup();
    if (readMemoryRefBuffer().failed()) return readErrorCleanup();
    if (_magicVersion < kVersionTypesFirst) {
        if (readMetaFieldList().failed()) return readErrorCleanup();
    }
    if (_magicVersion < kVersionExternalsFirst) {
        if (readInfoIndex().failed()) return readErrorCleanup();
    }
    if (_magicVersion < kVersionExternalsFirst) {
        if (readAndResolveExternalDirectories().failed()) return readErrorCleanup();
    }
    if (readProcessAllOtherEntries().failed()) return readErrorCleanup();
    if (freeFilePaths().failed()) return readErrorCleanup();
    readFinishConstruction();
    if (_autoReadFilePostProcessState == 1) {
        if (readFilePostProcess().failed()) return readErrorCleanup();
    }
    readClose();
    releaseAllBuffers();
    _validState = 1;
    _loadPendingState = 0;
    IG_REPORT_ALWAYS(DETAIL, ("Total Time to load %s - %f seconds", path, g_globalTimer->getTimeAsDouble() - startTime));
    return _count;
}

igResult igIGBFile::writeFilePostProcess()
{
    if (!_concreteState) {
        makeAllConcrete();
    }
    return g_resultSuccess;
}

igResult igIGBFile::readFilePostProcess()
{
    if (!_readFilePostProcessedState) {
        igResult postProcessed = postReadEntryProcessing();
        if (_managingResource != 0) {
            _managingResource->makeCompatible(_name.p);
        }
        _readFilePostProcessedState = 1;
        return postProcessed;
    }
    return g_resultSuccess;
}

/* The external directory as an IGB file, or 0. */
static inline igIGBFile *asIGBFile(igDirectory *directory)
{
    if (directory != 0 && directory->isOfType(igIGBFile::getClassMeta()) != 0) {
        return (igIGBFile *)directory;
    }
    return 0;
}

/* Checks each external file, then this file's own post-read step. */
igResult igIGBFile::readFilePostProcessRecursive()
{
    igResult result = g_resultSuccess;
    for (int i = 0; i < _externalDirectoryList->_count; i++) {
        igSmartPointer<igIGBFile> file(asIGBFile(_externalDirectoryList->get(i)));
        if (file != 0 && file->readFilePostProcessRecursive() == g_resultFailure) {
            result = g_resultFailure;
        }
    }
    if (readFilePostProcess() == g_resultFailure) {
        result = g_resultFailure;
    }
    return result;
}

int igIGBFile::writeMemoryRefBuffer()
{
    _chunkSize = _forceChunkSize;
    if (_chunkSize < 0) {
        _chunkSize = _file->_optimalWriteChunkSize;
    }
    if (_memoryRefBufferSize < _chunkSize) {
        _chunkSize = _memoryRefBufferSize;
    }
    _chunk = (char *)_temporaryMemoryPool->mallocAligned(_chunkSize, _file->_pageSize);
    _memoryBufferPlace = 0;
    _memoryBytesCopied = 0;
    _bytesRemainingInChunk = _chunkSize;
    for (int i = 0; i < _count; i++) {
        get(i)->writeMemorySpecial(this);
    }
    _temporaryMemoryPool->free(_chunk);
    _chunk = 0;
    return 1;
}

/* Makes the chunk buffer hold at least `minChunkBufferSize` bytes: the forced chunk size, else the file's
 * optimal read size, rounded up to a word. */
igResult igIGBFile::allocateReadChunkBuffer(int minChunkBufferSize) {
    if (_chunk != 0 && _chunkSize >= minChunkBufferSize) {
        return g_resultSuccess;
    }
    if (_chunk != 0) {
        _temporaryMemoryPool->free(_chunk);
    }
    _chunkSize = _forceChunkSize;
    if (_chunkSize < 0) {
        _chunkSize = _file->_optimalReadChunkSize;
    }
    if (_chunkSize < minChunkBufferSize) {
        _chunkSize = minChunkBufferSize;
    }
    _chunkSize = (_chunkSize + 3) & ~3;
    _chunk = (char *)_temporaryMemoryPool->mallocAligned(_chunkSize, _file->_pageSize);
    if (_chunk == 0) {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igIGBFile::readMemoryRefBuffer()
{
    _memoryBufferPlace = 0;
    _memoryBytesCopied = 0;
    _bytesRemainingInChunk = 0;
    int count = _count;
    for (int i = 0; i < count; i++) {
        get(i)->readMemorySpecial(this);
    }
    return g_resultSuccess;
}
}
}
